"""Lichtkegel der Lampe (BG1 dunkler Raeume, Objekt 0x2A): 0 = dunkel, 1 = schwaches, 3 = volles Licht. Die Treppen der
beiden Raender werden geglaettet (Gauss ueber die ganze Karte, Mittel ueber alle Stellen, an denen eine Kachel vorkommt).
Das Spiel zieht den Kegel ab; ausserhalb gilt die feste Farbe. Deckung 0 heisst also Dunkelheit."""
from math import exp
from formen import kanon
ECKEN = (0x28a, 0x2aa, 0xa8a, 0xaaa); SIGMA = 1.35; FELD = {}
KERN = []
for i in range(4):  # Texel i eines Pixels: Gewichte der Pixel -4..4
    g = [exp(-((i + .5) / 4 - .5 - d) ** 2 / (2 * SIGMA * SIGMA)) for d in range(-4, 5)]; s = sum(g); KERN.append([x / s for x in g])
def bild(k):
    def q(x, y):
        i = int(y * 4) * 32 + int(x * 4); aus, inn = FELD[k][0][i], FELD[k][1][i]
        if aus < .5: return None
        # innen weicher Uebergang, am aeusseren Rand faellt das Licht etwas ab (bleibt heller als bei einer brennenden Fackel)
        m = min(1, max(0, (inn - .3) / .4)); return 1, 3, int(255 * m * m * (3 - 2 * m)), int(128 + 34 * max(0, 1 - (aus - .5) / .38) * (1 - m))
    return q
BILDER = {f'kegel{k:x}': bild(k) for k in (0x12a, 0x12b, 0x12e, 0x12f, 0x13a, 0x13b, 0x13e, 0x13f, 0x1e7, 0x1e8)}
def liste(r):
    "Felder rechnen und Auftraege liefern; w ohne Spiegelung, weil die Felder schon in VRAM-Lage liegen"
    if not FELD:
        px = {}
        def pix(x, y):
            if (x, y) not in px:
                w = r.bg1[(y >> 3) * 64 + (x >> 3)]; px[x, y] = r.kachel(w & 1023)[(7 - (y & 7) if w & 0x8000 else y & 7) * 8 + (7 - (x & 7) if w & 0x4000 else x & 7)]
            return px[x, y]
        summe = {}
        for a in ECKEN:
            for t in range(144):
                tx, ty = (a & 63) + t % 12, (a >> 6) + t // 12; w = r.bg1[ty * 64 + tx]; k = w & 1023
                if f'kegel{k:x}' not in BILDER: continue
                S = summe.setdefault(k, [0, [0] * 1024, [0] * 1024]); S[0] += 1
                for z, war in ((1, lambda c: c != 0), (2, lambda c: c == 3)):
                    wa = [[sum(KERN[X & 3][d] * war(pix(tx * 8 + (X >> 2) + d - 4, Y)) for d in range(9)) for X in range(32)] for Y in range(ty * 8 - 4, ty * 8 + 12)]
                    for Y in range(32):
                        for X in range(32):
                            v = sum(KERN[Y & 3][d] * wa[(Y >> 2) + d][X] for d in range(9))
                            S[z][(31 - Y if w & 0x8000 else Y) * 32 + (31 - X if w & 0x4000 else X)] += v
        for k, S in summe.items(): FELD[k] = [[v / S[0] for v in S[1]], [v / S[0] for v in S[2]]]
    return [(0x41, k, f'kegel{k:x}', 0, 0) for k in FELD]
