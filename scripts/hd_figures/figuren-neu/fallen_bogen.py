"""dungeon1_bogen.py aus.png shapes.bin Z BOGEN...: Boegen in HD in der Farbreihe der Kachel (Z = Vergroesserung der HD-Punkte 1..3)"""
import sys,os
ORIG=sys.argv[2]=='-'
if not ORIG: os.environ['FORMEN']=sys.argv[2]
from teile import *
A,_,z,*BB=sys.argv[1:]; z=int(z); H=[]; W=512*z; O=[]
I={e['px']:e for e in FORMEN}
for b in BB:
    T=BOEGEN['spr'+b][2]; o=[(0,0,0)]*(512*128)
    for t,k in enumerate(T[:64]):
        e=I.get(k); P=e and D.palette(e); g=(118,150,92) if (t%16//2+t//32)%2 else (104,136,80); f=bild.form(k) if P and not ORIG else None
        for v in range(32):
            for u in range(32):
                c=g
                if P and f:
                    i=v*32+u; al=f[3][i]; ab=f[0][i]
                    if al:
                        X=P[ab&15] or (0,0,0); Y=P[ab>>4] or (0,0,0); m=f[1][i]; s=f[2][i]; c=tuple(int(g[q]+(min(255,(X[q]+(Y[q]-X[q])*m/255)*s/128)-g[q])*al/255) for q in range(3))
                elif P and k[v//4*8+u//4]: c=tuple(int(q) for q in P[k[v//4*8+u//4]])
                o[(t//16*32+v)*512+t%16*32+u]=c
    for y in range(128*z): O+=[o[y//z*512+x//z] for x in range(W)]
bild.png(A,W,len(O)//W,O)
