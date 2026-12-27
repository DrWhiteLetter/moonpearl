"""zeichne.py: zeichnet Kholdstares Eispanzer und den Lichtkegel der Lampe neu und setzt sie in tiles/rooms/shapes.bin ein.
Braucht DUMP = Ordner mit raeume.bin und formen.pickle (build/hd-batches/innenraeume/dump) und HD_BUILD = build/hd-batches.
Aufruf: zeichne.py ZIEL/shapes.bin [QUELLE/shapes.bin]"""
import os, sys, pathlib
from multiprocessing import Pool
H = pathlib.Path(__file__).resolve().parent; R = H.parents[2]; BAU = pathlib.Path(os.environ.get('HD_BUILD', R / 'build/hd-batches'))
os.environ.setdefault('DUMP', str(BAU / 'innenraeume/dump'))
sys.path[:0] = [str(H), str(BAU / 'innenraeume/werkzeug'), str(H.parent / 'restgrafik'), str(R / 'scripts')]
from raeume import lade
from formen import kanon, fnv
import panzer, kegel, mische
def kachel(R_, w, zeichner, ox, oy):
    "Schirmbild einer Kachel -> (Schluessel, 4096 Byte) in der Lage der Bibliothek"
    k = R_.kachel(w & 1023); c, f = kanon(k); f ^= w >> 14 & 3; out = bytearray(4096)
    for y in range(32):
        for x in range(32):
            q = zeichner(ox + (x + .5) / 4, oy + (y + .5) / 4)
            if q is None: continue
            a, b, m, s = q; o = ((31 - y if f & 2 else y) * 32 + (31 - x if f & 1 else x)) * 4
            out[o:o + 4] = bytes((a | b << 4, m, s, 255))
    return fnv(c), bytes(out)
RAEUME = lade(); kegel.liste(RAEUME[0x41])
def auftrag(a):
    raum, w, name, ox, oy = a; return kachel(RAEUME[raum], w, dict(panzer=panzer.bild, **kegel.BILDER)[name], ox, oy)
def liste():
    L = {}; r = RAEUME[0xde]
    for ty in range(8):
        for tx in range(10):
            w = r.bg1[(8 + ty) * 64 + 43 + tx]
            if any(r.kachel(w & 1023)): L.setdefault(w & 1023, (0xde, w, 'panzer', tx * 8, ty * 8))
    return list(L.values()) + kegel.liste(RAEUME[0x41])
if __name__ == '__main__':
    ziel = pathlib.Path(sys.argv[1]); quelle = pathlib.Path(sys.argv[2]) if len(sys.argv) > 2 else ziel
    D = mische.lies(quelle.read_bytes()); n = len(D)
    with Pool(2) as p: neu = dict(p.map(auftrag, liste(), 4))
    assert all(k in D for k in neu); D.update(neu); d = mische.p.pack(D); assert mische.lies(d) == D
    ziel.write_bytes(d); print(len(neu), 'Kacheln neu,', n, 'Formen,', len(d), 'Byte')
