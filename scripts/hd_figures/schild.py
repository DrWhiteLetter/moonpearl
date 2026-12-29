"""schild.py : nimmt dem Schild der Schattenwelt (dw_m16_0257) den eckigen Schatten; dahinter geht die Wiese von dw_m16_0052 weiter.
Aufruf aus moonpearl: python3 scripts/hd_figures/schild.py [ALT.png]"""
import math,sys; sys.path.insert(0,'scripts')
from hd_tile_pipeline import read_png,write_png
P='app/src/main/assets/hd-pack/tiles/darkworld/dw_m16_%04d.png'; Z=P%257
w,h,b=read_png(sys.argv[1] if len(sys.argv)>1 else Z)[:3]; g=read_png(P%52)[2]; assert (w,h)==(64,64)
px=lambda a,x,y:a[(y*64+x)*4:(y*64+x)*4+3]
schatten=lambda x,y:px(b,x,y)[2]>=0x2f and px(b,x,y)[0]<0xa0
S={(x,y) for x in range(64) for y in range(64) if (x in(0,63) or y in(0,63)) and schatten(x,y)}; Q=list(S)
while Q:
    x,y=Q.pop()
    for q in((x+1,y),(x-1,y),(x,y+1),(x,y-1)):
        if 0<=q[0]<64 and 0<=q[1]<64 and q not in S and schatten(*q): S.add(q); Q.append(q)
S|={(x,y) for x in(11,12,13) for y in range(64) if y<6 or y>50}  # Rest einer Kachelkante im Schatten
B=bytearray(b)
for x,y in S:
    # kleiner weicher Schatten nur am Fuss des Pfahls
    d=math.hypot((x-32)/17,(y-60)/5); f=1-.38*max(0,1-d)**.7 if d<1 else 1
    B[(y*64+x)*4:(y*64+x)*4+4]=bytes(int(c*f+.5) for c in px(g,x,y))+b'\xff'
# Der Pfahl war unten schraeg abgeschnitten: gerade bis zum Boden, mit Kontur.
for y in range(54,64):
    for x in range(25,39):
        if y<61: c=px(b,x,53)
        elif y==61 and 25<x<38: c=px(b,x,50)
        else: d=math.hypot((x-32)/17,(y-60)/5); c=[int(v*(1-.38*max(0,1-d)**.7)+.5) for v in px(g,x,y)]
        if x in(25,38) and y<61: c=[(p+q)//2 for p,q in zip(c,px(g,x,y))]
        B[(y*64+x)*4:(y*64+x)*4+4]=bytes(c)+b'\xff'
write_png(Z,64,64,bytes(B))
