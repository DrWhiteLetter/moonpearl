"""boss2_rand.py NAME: meldet Bildinhalt an Schnittkanten und in Kacheln, die im Spiel leer sind"""
import sys,importlib
from teile import *
LINK={int(z,16) for z in open('../link-neu/link-keys.txt').read().split()}; n=sys.argv[1]; P=importlib.import_module('plan_'+n).PLAN; G={}
for b,tx,ty,w,h,bd,sx,sy,bw in P:
    d=open(f'aus/{n}/{bd}','rb').read(); W=bw*4; H=len(d)//5//W; A=lambda x,y,d=d,W=W:d[(y*W+x)*5+4]
    q=G.setdefault(bd,[A,W,H,set()])
    for y in range(h):
        for x in range(w):
            k=BOEGEN[b][2][(ty+y)*16+tx+x]; e=I.get(k)
            if any(k) and e and e['key'] not in LINK: q[3].add((sx+x,sy+y))
for bd,(A,W,H,S) in G.items():
    m=[]
    Mi=W//2 if any(p[5]==bd and p[8]==32 and p[3]==2 for p in P) else None
    for y in range(H//32):
        for x in range(W//32):
            if (x,y) not in S:
                c=sum(A(x*32+i,y*32+j)>60 for i in range(32) for j in range(32))
                if c and not(Mi and x*32>=Mi): m.append('leer%d.%d:%d'%(x,y,c))
            else:
                for nx,ny,z in((x-1,y,'L'),(x+1,y,'R'),(x,y-1,'O'),(x,y+1,'U')):
                    if 0<=nx*32<W and 0<=ny*32<H: continue
                    c=sum(A(*((x*32+(31 if z=='R' else 0),y*32+i) if z in 'LR' else (x*32+i,y*32+(31 if z=='U' else 0))))>200 for i in range(32))
                    if c: m.append('%s%d.%d:%d'%(z,x,y,c))
    if m: print(bd,' '.join(m))
