"""Kholdstares Eispanzer (Raum 0xDE, BG1) als Vektorzeichnung: bild(x, y) -> (A, B, mix, shade) oder None.
Koordinaten in Spielpixeln, 80 x 64, links oben ist Kachel (43, 8) des Raums. Aussen sind die Kacheln gespiegelt
(x -> 80 - x), nur die mittleren Spalten sind eigen: deshalb wird links gezeichnet und rechts gespiegelt, ausser
den schraegen Reflexen der drei mittleren Flaechen. Das Spiel ADDIERT den Panzer auf Boden und Figuren: dunkel =
durchsichtig. Farbrollen wie im Original: 2 Violett, 3 Flieder, 4 heller Grat, 5 Weiss."""
from math import hypot
def weich(a, b, x):
    t = (x - a) / (b - a); t = 0 if t < 0 else 1 if t > 1 else t
    return t * t * (3 - 2 * t)
def strecke(p, a, b):
    dx, dy = b[0] - a[0], b[1] - a[1]; t = ((p[0] - a[0]) * dx + (p[1] - a[1]) * dy) / (dx * dx + dy * dy); t = 0 if t < 0 else 1 if t > 1 else t
    return hypot(p[0] - a[0] - t * dx, p[1] - a[1] - t * dy), t
def innen(P, p):
    "Abstand zum Rand, innen positiv"
    d = 1e9; c = False; j = len(P) - 1
    for i in range(len(P)):
        a, b = P[i], P[j]; d = min(d, strecke(p, a, b)[0])
        if (a[1] > p[1]) != (b[1] > p[1]) and p[0] < (b[0] - a[0]) * (p[1] - a[1]) / (b[1] - a[1]) + a[0]: c = not c
        j = i
    return d if c else -d
def kante(P, p):
    "naechste Kante: Richtung ihrer Normale nach oben (-1 unten .. 1 oben)"
    best = (1e9, 0)
    mx = sum(q[0] for q in P) / len(P); my = sum(q[1] for q in P) / len(P)
    for i in range(len(P)):
        a, b = P[i - 1], P[i]; d = strecke(p, a, b)[0]
        if d < best[0]:
            nx, ny = b[1] - a[1], a[0] - b[0]; l = hypot(nx, ny)
            if nx * ((a[0] + b[0]) / 2 - mx) + ny * ((a[1] + b[1]) / 2 - my) < 0: nx, ny = -nx, -ny
            best = (d, -ny / l)
    return best[1]
# Knoten der linken Haelfte
A = (25, .55); B = (19, 1.5); C = (11.2, 9.8); D = (7.4, 11.4); E = (5.4, 16.2); F = (4.4, 21.6); G = (.6, 24.4); H = (.6, 34.2); I = (6.4, 38.6)
J = (4.8, 43.6); K = (2.3, 46.6); L = (4.2, 51); M = (10.4, 57.3); M2 = (12.4, 57.2); O = (19.4, 55.6); Q = (29.2, 63.4)
S0 = (22.6, 4.6); S1 = (22.6, 17.2); T = (27.5, 21.3); U = (27.5, 34.9); N = (16.9, 33.6); V = (21.7, 42.4); W = (20, 47); X = (14.6, 55.9)
Y = (33.6, 40.6); Z = (30.9, 46.2); R = (30.5, 49.4); RU = (30.5, 63.4); a1 = (22.6, 6.4); b1 = (22.6, 9.4); c1 = (22.6, 13.6); i1 = (15.4, 36.4); i2 = (13.2, 41.3); i3 = (12.3, 47)
sp = lambda q: (80 - q[0], q[1])
# Grate: Punkte, halbe Breite, Glanz
AUSSEN = [A, B, C, D, E, F, G, H, I, J, K, L, M, M2, X, O, Q]
GRATE = [(AUSSEN, .62, .35), ([A, S0, S1, T], .55, .45), ([a1, C], .42, .2), ([b1, F], .46, .3), ([c1, (1.4, 34.6)], .46, .35), ([S1, I], .5, .3),
         ([S1, (19.6, 24.6), N], .34, .1), ([N, U], .48, .35), ([N, V, W, X], .5, .3), ([I, i1, N], .42, .2), ([i1, i2, i3, (10.7, 56.8)], .46, .25),
         ([i2, J], .4, .2), ([U, V], .5, .3), ([U, Y], .5, .35), ([Y, Z, R, RU], .5, .35)]
MITTE = [([(25, .55), (55, .55)], .62, .5), ([T, sp(T)], .55, .5), ([Y, sp(Y)], .5, .35), ([R, sp(R)], .55, .75), ([Q, sp(Q)], .62, .4)]
# Flaechen: Eckpunkte, Helligkeit oben/unten, Fenster (Einzug, Halbebene (Punkt, Richtung) hinter der es zu ist)
def f(P, h, einzug=None, zu=None, streifen=(), rand=.0): return dict(P=P, h=h, e=einzug, zu=zu, s=streifen, rand=rand)
u = lambda p: p[0] - p[1]
v = lambda p: p[0] + p[1]
LINKS = [
    f([A, B, C, a1, S0], (.86, .5), 1.5, ((15.5, 7), (-1, 1))),
    f([a1, C, D, E, F, b1], (.62, .46), 1.7, ((10.8, 14.5), (-1, .8)), ((1, u, -3.2, .7, .3),)),
    f([b1, F, G, H, (1.4, 34.6), c1], (.55, .42), 1.75, ((4.6, 26.5), (-1, .9)), ((2, v, 35.4, .5, .26),)),
    f([c1, (1.4, 34.6), H, I, S1], (.52, .48), 1.05, ((8, 31.5), (-1, .9)), ((2, v, 36.5, .5, .2),)),
    f([S1, I, i1, N, (19.6, 24.6)], (.6, .55), .95, ((11, 34), (-1, .9))),
    f([S1, T, U, N, (19.6, 24.6)], (.38, .58), 1.7, ((23, 28.5), (.9, 1)), ((1, u, -4.6, .8, .22),)),
    f([N, U, V], (.7, .42), 1.9, ((22, 37.5), (0, 1))),
    f([I, i1, i2, J], (.68, .58), 1.05, ((10.5, 40), (1, -.6))),
    f([J, i2, i3, (10.7, 56.8), M, L, K], (.7, .62), 1.6, ((8, 48.3), (-.2, 1)), ((2, v, 57.5, 1.2, .16),)),
    f([i1, N, V, W, X, M2, (10.7, 56.8), i3, i2], (.5, .5), 1.75, ((16, 47.6), (-.2, 1)), ((2, v, 56, .9, .22),)),
    f([U, Y, Z, O, X, W, V], (.5, .55), 1.0, ((18.5, 53.6), (-1, 1)), ((2, v, 66.9, .75, 1.05), (2, v, 71.9, .3, .4), (2, v, 76.4, .8, 1.05))),
    f([Z, R, RU, Q, O], (.55, .4), None, None, ((2, v, 78.6, .9, -.3), (1, u, -27, 1.6, .14))),
]
def scheibe(p):
    "obere Platte: schraege Baender wie im Original"
    q = u(p); h = 0
    baender = ((-9, 8.6, .4, .52), (18.9, 28.2, .6, .82), (37.4, 46.1, .92, .56), (46.9, 60, .46, .4))
    for a, b, x, y in baender:
        m = weich(a - .2, a + .2, q) * (1 - weich(b - .2, b + .2, q)); t = (q - a) / (b - a); h = max(h, m * (x + (y - x) * t))
    h += .05 * (1 - p[1] / 21)
    for m, w, s in ((24.1, .95, .5), (21.4, .35, .3 * weich(8, 15, p[1])), (37.2, .6, .5), (41.6, .5, .12)): h += s * (1 - weich(w - .2, w + .25, abs(q - m)))
    return h
def fenster(p, whites, unten, P):
    d = innen(P, p); h = .5 * (1 - weich(.7, 2.6, d)) + .42 * unten
    for m, w, s, y0, y1 in whites: h += s * (1 - weich(w - .2, w + .25, abs(u(p) - m))) * weich(y0 - .5, y0 + .5, p[1]) * (1 - weich(y1 - .5, y1 + .5, p[1]))
    return h
TOP = [A, (55, .55), sp(S0), sp(S1), sp(T), T, S1, S0]
BOX = [T, sp(T), sp(U), sp(Y), Y, U]
AUGE = [Y, sp(Y), sp(Z), sp(R), R, Z]
UNTEN = [R, sp(R), sp(RU), RU]
def flaeche(p, l):
    for P in (TOP, BOX, AUGE, UNTEN):
        d = innen(P, p)
        if d < 0: continue
        klar = .07
        if P is TOP: h = scheibe(p) + .28 * (1 - weich(.3, 1.5, d))
        elif P is BOX: h = fenster(p, ((11.6, .85, 1.1, 23.3, 34.6), (9.0, .3, .3, 23.3, 34.6), (5, .5, .95, 28.6, 37.2)), weich(34.5, 39.5, p[1] + abs(p[0] - 40) * .55), P)
        elif P is AUGE: h = fenster(p, ((-4, .4, 0, 0, 1),), weich(45.2, 47.6, p[1] + abs(p[0] - 40) * .12), P)
        else: h = fenster(p, ((-11.6, .9, 1.1, 50.6, 62), (-14.4, .35, .35, 51, 62), (-21.4, .75, .95, 56, 62.4)), weich(17, 21, p[1] - 41 - (p[0] - 31) * .4) * .8, P)
        # Die Randkacheln sind Spiegelbilder: ihr Streifen der Flaeche ist beidseits gleich, als Fase.
        if P in (TOP, UNTEN):
            m = weich(-.12, .12, abs(p[0] - 40) - (16 if P is TOP else 8)); h = h * (1 - m) + m * (.62 - .2 * p[1] / 64)
        return max(h, klar + .05 * (1 - p[1] / 64))
    best = None
    for F_ in LINKS:
        d = innen(F_['P'], l)
        if best is None or d > best[0]: best = (d, F_)
    d, F_ = best
    if d < -.9: return 0
    P = F_['P']; ys = [q[1] for q in P]; t = (l[1] - min(ys)) / (max(ys) - min(ys)); h = F_['h'][0] + (F_['h'][1] - F_['h'][0]) * t
    h += .16 * kante(P, l) * (1 - weich(.5, 1.6, d))  # Fase: Kanten nach oben hell, nach unten dunkel
    if F_['e']:
        (qx, qy), (rx, ry) = F_['zu']; n = hypot(rx, ry); g = min(d - F_['e'], -((l[0] - qx) * rx + (l[1] - qy) * ry) / n)
        offen = weich(-.18, .28, g); lippe = weich(-.8, -.15, g) * (1 - offen)
        h = (h + .17 * lippe) * (1 - offen) + (.07 + .16 * (1 - weich(.2, 2.2, g))) * offen
    for art, k, m, w, s in F_['s']: h += s * (1 - weich(w - .2, w + .3, abs(k(l) - m))) * weich(.3, .9, d)
    return max(0, h)
def farbe(h):
    "Helligkeit -> Violett, Flieder, Weiss"
    h = max(0, h)
    if h < .45: return 2, 2, 0, h / .45 * 112
    if h < .8: return 2, 3, (h - .45) / .35, 112 + (h - .45) / .35 * 16
    return 3, 5, min(1, (h - .8) / .35), 128
FUNKEN = [((25.6, 1.6), 1.9), ((16.9, 33.6), 1.5), ((57.4, 17.2), 1.5), ((30.5, 49.4), 1.7)]
def bild(x, y):
    p = (x, y); l = p if x <= 40 else (80 - x, y); r = g = schein = 0
    for q, Z_ in ((l, GRATE), (p, MITTE)):
        for P, w, gl in Z_:
            for i in range(len(P) - 1):
                d = strecke(q, P[i], P[i + 1])[0]
                if d > 2.2: continue
                c = 1 - weich(w - .16, w + .2, d); r = max(r, c); g = max(g, gl * (1 - weich(.0, w * .8, d))); schein = max(schein, 1 - weich(w, 2.2, d))
    if x < 0 or innen(AUSSEN + [(40, 63.4), (40, .55)], l) < 0: h = 0
    else: h = flaeche(p, l) + .1 * schein
    for (fx, fy), s in FUNKEN:
        dx, dy = abs(x - fx), abs(y - fy)
        if dx < s and dy < s: g = max(g, (1 - dx / s) * (1 - dy / s) * max(1 - dy / .5, 1 - dx / .5, 0) * 1.2)
    a, b, m, s = farbe(h)
    if r > .5 and r > h * .2:
        t = (r - .5) * 2; m = min(1, g + .25 * max(0, h - .8)); s2 = s + (128 - s) * r if h > 0 else 128 * r
        return 4, 5, int(m * 255), int(min(140, s2))
    if r > 0:
        k = a if m < .5 else b
        if h <= 0: s = 128 * r; return (4, 4, 0, int(s)) if s >= 2 else None
        return k, 4, int(r * 255), int(s + (128 - s) * r)
    return (a, b, int(m * 255), int(s)) if s >= 2 else None
