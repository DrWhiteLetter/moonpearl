"""kontakt.py BOGEN... : kontakt_<bogen>.png, oben Original, Mitte Grundfassung, unten Paket. Nach zeichne.py."""
import sys
from zeichne import *
def fern(D):
    def h(e):
        v=D[e['key']]; return [(v[i]&15,v[i]>>4,v[i+1],v[i+2],v[i+3]) for i in range(0,4096,4)]
    return h
def _tafel(e): return palette(e)
vorschau.tafel=_tafel
def karte(n,datei,holen,z0=0,z1=4,x0=0,x1=16,mal=2,grundauch=True):
    w,h,T=BOEGEN[n]; T=[T[y*16+x] for y in range(z0,z1) for x in range(x0,x1)]; w=x1-x0;h=z1-z0; R=[vorschau.zeichne(T,w,h,None,None,True)]
    if grundauch:R.append(vorschau.zeichne(T,w,h,grund.hd))
    R.append(vorschau.zeichne(T,w,h,holen)); W,H=R[0][:2]; B=bytearray()
    for r in R:
        for y in range(H):
            z=r[2][y*W*3:y*W*3+W*3]; z=b''.join(bytes(z[i:i+3])*mal for i in range(0,len(z),3)); B+=z*mal
    vorschau.png(datei,W*mal,H*mal*len(R),B)
if __name__=='__main__':
    D={**lies(str(HIER/'hd.bin')),**lies(str(HIER/'geteilt.bin'))}
    for n in sys.argv[1:] or MEINE[:-1]: karte(n,str(HIER/('kontakt_%s.png'%n)),fern(D),mal=1)
