"""vorlage.py aus.png BOGEN...: Boegen (z.B. 074) in echten Farben, Schachbrett = 16er-Bloecke, 8-fach. Gibt die Farbreihe je Bogen aus. Zeile = 16 Kacheln; tx von links, ty von oben."""
import sys,teile,collections,pickle,glob,bild
from filter import *
B=[('spr' if a.isdigit() else '')+a for a in sys.argv[2:]]; C=collections.defaultdict(collections.Counter)
for e in FORMEN:
    if e['bogen'] in B:
        P=D.palette(e)
        if P: C[e['bogen']][tuple(tuple(int(v) for v in c) if c else None for c in P[:16])]+=1
Z=8; H=sum(len(BOEGEN[b][2])//16*8*Z+16 for b in B); O=[(0,0,0)]*(1024*H); y0=0; I={e['px']:e for e in FORMEN}
for b in B:
    T=BOEGEN[b][2]
    for P,n in C[b].most_common(3): print(b,n,'Kacheln:',' '.join('%d=%s'%(i,'%d,%d,%d'%c) for i,c in enumerate(P[:8]) if c and i))
    G=C[b].most_common(1)[0][0] if C[b] else [(i*16,)*3 for i in range(16)]
    for t,k in enumerate(T):
        e=I.get(k); P=(D.palette(e) if e else None) or G
        for y in range(8*Z):
            for x in range(8*Z):
                c=k[y//Z*8+x//Z]; O[(y0+t//16*8*Z+y)*1024+t%16*8*Z+x]=tuple(int(v) for v in P[c]) if c and P[c] else (118,150,92) if (t%16//2+t//32)%2 else (104,136,80)
    y0+=len(T)//16*8*Z+16
bild.png(sys.argv[1],1024,H,O)
