"""dorf2_schau.py NAME aus.png [Z] [Bildfilter]: je Planeintrag Original neben HD in Bogenfarben"""
import sys,importlib
from teile import *
def farben(b,tx,ty,n,m):
    for y in range(m):
        for x in range(n):
            e=I.get(BOEGEN[b][2][(ty+y)*16+tx+x]); P=e and D.palette(e)
            if P: return [tuple(int(v) for v in c) if c else (0,0,0) for c in P[:16]]
    return FALL.get(b,[(i*30,)*3 for i in range(16)])
FALL={}
def blatt(plan,aus,Z=2,sp=6,orig=True):
    CW=max(e[3] for e in plan)*32*Z*(2 if orig else 1)+16; CH=max(e[4] for e in plan)*32*Z+12; ze=(len(plan)+sp-1)//sp; W=CW*sp; H=CH*ze; O=[(118,150,92)]*(W*H)
    for i,(name,b,tx,ty,n,m,bd,sx,sy,bw) in enumerate(plan):
        X=i%sp*CW+4; Y=i//sp*CH+6; P=farben(b,tx,ty,n,m); d=open('aus/%s/%s'%(name,bd),'rb').read()
        for y in range(m*32*Z):
            for x in range(n*32*Z):
                u=x//Z; v=y//Z; c=BOEGEN[b][2][(ty+v//32)*16+tx+u//32][(v%32//4)*8+u%32//4]
                if orig and c: O[(Y+y)*W+X+x]=P[c]
                q=((v+sy*32)*bw*4+u+sx*32)*5; a,b2,mm,s,al=d[q:q+5]
                if al:
                    p=(Y+y)*W+X+x+(n*32*Z+4 if orig else 0); g=O[p]; O[p]=tuple(int(g[c]+(min(255,(P[a][c]+(P[b2][c]-P[a][c])*mm/255)*s/128)-g[c])*al/255) for c in range(3))
    bild.png(aus,W,H,O)
if __name__=='__main__':
    f=sys.argv[4:]; pl=[(sys.argv[1],)+e for e in importlib.import_module('plan_'+sys.argv[1]).PLAN]; blatt([e for e in pl if not f or any(e[6].startswith(x) for x in f)],sys.argv[2],int(sys.argv[3]) if len(sys.argv)>3 else 2)
