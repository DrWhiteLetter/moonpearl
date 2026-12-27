# effekte1_naht.py aus.png : zusammengesetzte Teile (Blitzkette, Ringe, Explosionen) Original | neu
import sys,os;sys.path[:0]=['.','../figuren-glatt','../figuren-uebersicht'];sys.path.append('../restgrafik')
os.environ['FORMEN']='vorher-shapes.bin'
import importlib,teile,bild
from filter import *
I={e['px']:e for e in FORMEN};Q={}
for g in 'abcd':
    for b,tx,ty,n,m,bd,*_ in importlib.import_module('plan_effekte1'+g).PLAN: Q.setdefault(bd,(g,b,tx,ty,n,m))
def hol(n,roh):
    g,b,tx,ty,w,h=Q[n];d=open('aus/effekte1%s/%s'%(g,n),'rb').read();W=w*32;P=next(D.palette(I[k]) for y in range(h) for x in range(w) for k in [BOEGEN[b][2][(ty+y)*16+tx+x]] if k in I)
    def f(x,y):
        if roh:
            c=BOEGEN[b][2][(ty+y//32)*16+tx+x//32][y%32//4*8+x%32//4];return (P[c],1.) if c else None
        q=d[(y*W+x)*5:(y*W+x)*5+5]
        if not q[4]: return None
        A=P[q[0]];E=P[q[1]];return tuple(min(255,(A[c]+(E[c]-A[c])*q[2]/255)*q[3]/128) for c in range(3)),q[4]/255
    return f,W,h*32
V=lambda n,s=16:[(n,0,0,''),(n,s,0,'h'),(n,0,s,'v'),(n,s,s,'hv')]
S=[[('f4',0,0,''),('f2',0,16,'')],[('f2',0,4,''),('f4',0,0,'')],[('f2',0,8,''),('f4',0,0,'')],[('f2',0,12,''),('f4',0,0,'')],[('f4',0,0,'')],[('f2',0,0,'')],[(n,0,16*i,'') for i,n in enumerate(('a0','a2','a0','a2'))],[(n,0,16*i,'') for i,n in enumerate(('a4','a6','a4','a6'))],[('a8',0,0,''),('a8',16,0,'h'),('a10',0,18,''),('a10',16,18,'h')],[('a12',0,0,''),('a12',16,0,'h'),('a14',0,18,''),('a14',16,18,'h')],[('r0',0,0,''),('r0',15,14,''),('r0',29,29,'')],V('g2'),V('g4'),V('g6'),V('c4'),V('c8'),V('c12',8),V('c0',8),V('i9',8),[('p6',0,0,''),('p6',16,0,'h'),('p6',0,16,'v'),('p6',16,16,'hv')],V('h62',8),[('h2',0,0,''),('h2',16,0,'h')],[('n9',0,0,''),('n9',8,0,'h')],[('j42',0,0,''),('j42',16,0,'h')],[('w8',0,0,''),('w8',8,0,'h')],[('d8',0,0,''),('d8',8,0,'h')],[('i93',0,0,''),('i93',8,0,'h')]]
Z=2;W=780;px=py=rh=0;B={}
for L in S:
    w=max(x+hol(n,0)[1]//4 for n,x,y,f in L)*4;h=max(y+hol(n,0)[2]//4 for n,x,y,f in L)*4
    if px+2*w+16>W: px=0;py+=rh+6;rh=0
    for r in (1,0):
        ox=px+(0 if r else w+4)
        for y in range(h):
            for x in range(w): B[ox+x,py+y]=(40,48,60)
        for n,X,Y,fl in L:
            f,a,b=hol(n,r)
            for y in range(b):
                for x in range(a):
                    c=f(a-1-x if 'h' in fl else x,b-1-y if 'v' in fl else y)
                    if c: k=(ox+X*4+x,py+Y*4+y);g=B[k];B[k]=tuple(int(g[i]+(c[0][i]-g[i])*c[1]) for i in range(3))
    px+=2*w+14;rh=max(rh,h)
H=py+rh;O=[]
for y in range(H*Z):
    for x in range(W*Z): O.append(B.get((x//Z,y//Z),(90,90,90)))
bild.png(sys.argv[1],W*Z,H*Z,O)
