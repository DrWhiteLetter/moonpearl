"""wild2_blatt.py aus.png SHAPES Z ZEILENBREITE EINTRAG... : Bogenbloecke (HD ueber Original) im Kontaktblatt.
Eintrag: Bogen.tx.ty.breit.hoch[m] (m = rechts gespiegelt anfuegen, letzte Spalte Zahl = Ueberlappung in Kacheln mN)"""
import sys,os
aus,sh,Z,BR=sys.argv[1],sys.argv[2],int(sys.argv[3]),int(sys.argv[4]); os.environ['FORMEN']=sh
import teile,bild
from filter import *
I={e['px']:e for e in FORMEN}; G=(118,150,92)
def block(a,hd):
    ue=None
    if 'm' in a: a,u=a.split('m'); ue=int(u or 0)
    b,tx,ty,n,m=a.split('.'); tx,ty,n,m=map(int,(tx,ty,n,m)); w,h=n*32,m*32; o=[G]*(w*h)
    for y in range(m):
        for u in range(n):
            px=BOEGEN['spr'+b][2][(ty+y)*16+tx+u]; e=I.get(px); P=e and D.palette(e)
            if not P: continue
            f=bild.form(px) if hd else None
            for i in range(1024):
                q=(y*32+i//32)*w+u*32+i%32
                if f:
                    al=f[3][i]
                    if al:
                        A,E=P[f[0][i]&15],P[f[0][i]>>4]; A=A or E; E=E or A
                        o[q]=tuple(int(G[c]+(min(255,(A[c]+(E[c]-A[c])*f[1][i]/255)*f[2][i]/128)-G[c])*al/255) for c in range(3))
                else:
                    c=px[i//128*8+i%32//4]
                    if c and P[c]: o[q]=tuple(int(z) for z in P[c])
    if ue is not None:
        r=w-ue*32; W=w+r; o2=[G]*(W*h)
        for y in range(h):
            z=o[y*w:y*w+w]; o2[y*W:y*W+W]=z+(z[:r])[::-1]
        w,o=W,o2
    return w,h,o
Q=[]
for a in sys.argv[5:]: Q.append((block(a,1),block(a,0)))
x=y=0; hh=0; P=[]; RW=0
for h,o in Q:
    w=h[0]+8; g=2*h[1]+16
    if x and (x+w)*Z>BR: x=0; y+=hh; hh=0
    P.append((x,y,h)); P.append((x,y+h[1]+4,o)); x+=w; hh=max(hh,g); RW=max(RW,x)
W,H=(RW or 1)*Z,(y+hh)*Z; O=[G]*(W*H)
for x,y,(w,h,B) in P:
    for v in range(h*Z):
        for u in range(w*Z): O[((y+4)*Z+v)*W+(x+4)*Z+u]=B[v//Z*w+u//Z]
if aus!='/dev/null': bild.png(aus,W,H,O)
