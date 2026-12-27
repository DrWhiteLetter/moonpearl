"""rest1_blatt.py aus.png shapes.bin: Kontaktblatt alt (oben) / neu (unten), Teile wie im Spiel zusammengesetzt"""
import sys,os
os.environ['FORMEN']=sys.argv[2]
from teile import *
def P(s): return [(0,0,0)]+[tuple(int(x) for x in q.split(',')) for q in s.split()]
P4=P('255,255,255 222,98,98 180,98,41 246,164,106 41,41,41 180,148,255 82,115,205');P5=P('255,255,255 246,222,65 172,90,32 246,164,106 41,41,41 139,222,49 0,156,57');P6=P('255,255,255 205,49,16 172,90,32 246,164,106 41,41,41 213,197,65 156,139,24')
P3=P('255,255,255 180,189,49 180,98,41 246,164,106 41,41,41 246,123,131 189,65,74');GR=P('255,255,255 49,90,49 230,98,24 222,172,0 41,41,41 82,197,148 65,139,90');WZ=P('255,255,255 164,164,164 57,49,139 115,106,197 41,41,41 222,139,49 172,90,32')
MT=P('49,49,32 164,131,32 238,205,115 246,180,205 205,131,164 106,189,131 74,139,74');ST=P('255,255,255 205,90,49 180,41,41 230,115,115 41,41,41 189,189,205 123,123,139')
g=lambda s,x,y,w=2,h=2,dx=0,dy=0,f='':(dx,dy,s,x,y,w,h,f)
S='053';T='054'
def sym(L,W): return L+[(W-dx-8*w,dy,s,x,y,w,h,'h') for dx,dy,s,x,y,w,h,f in L]
QA=lambda o:sym([g(T,7 if not o else 13,0),g(T,15 if not o else 9,0,1,1,0,16),g(T,10,0,1,1,8,16),g(T,15 if not o else 9,1,1,1,0,24),g(T,10,1,1,1,8,24),g(T,11,0,2,2,0,32)],32)
DK=lambda o:sym(([g(T,15,2,1,2)] if o else [])+[g(T,9,2),g(T,11,2,2,2,0,16),g(T,13,2,2,2,0,32)],32)
KU=lambda n:[g('046',n,0),g('046',8,0,2,2,16,0),g('046',8,0,2,2,0,16,'hv'),g('046',8,0,2,2,16,16,'v')]
X=[[(P5,[g(S,11,2,1,2,-3,17)]+sym([g(S,14,0,2,4)],32)),(P4,[g(S,4,0,2,2,8,-11,'5')]+sym([g(S,6,0)],32)),(P6,[g(S,0,0,1,1),g(S,1,0,1,1,8,0),g(S,0,1,1,1,0,8),g(S,1,1,1,1,8,8),g(S,2,0,2,2,0,11)]),(P3,[g(S,10,2,1,2,1,4),g(S,6,2,2,2,4,0),g(S,4,2,2,2,0,9),g(S,4,2,2,2,8,9,'h')]),(P4,[g(S,2,2)]),(P6,[g(S,12,0)]),(P6,[g(S,10,0)]),(P4,[g(S,12,2,1,1)]),(P4,[g(S,13,2,1,1)]),(P4,[g(T,3,0,2,2,0,0),g(T,0,2,1,1,0,16),g(T,0,3,1,1,8,16)]),(P5,QA(0)),(P5,QA(1)),(P5,DK(0)),(P5,DK(1))],
[(WZ,[g('041',15,2,1,1,16,16),g('041',6,2,2,2,0,8),g('041',8,2,2,2,8,0),g('041',14,2,1,1,0,0)]),(WZ,[g('041',10,2)]),(WZ,[g('041',12,2)]),(WZ,[g('041',14,3,1,1)]),(P4,[g('046',0,0)]),(P4,[g('046',2,0)]),(P4,KU(4)),(P4,KU(6)),(P4,[g('055',10,0)]),(P3,[g('071',6,0)]),(MT,sym([g('071',12,2),g('071',14,2,2,2,0,16)],32)),(P3,[g('044',10,2,2,2,0,0),g('044',5,3,1,1,16,8)]),(GR,[g('044',6,3,1,1,8,12),g('044',4,0,2,3),g('044',4,0,1,3,16,0,'h')]),(GR,[g('044',7,3,1,1,0,12),g('044',14,0)]),(ST,[g('082',2,2,1,1)]),(ST,[g('082',1,3,1,1)])]]
def mal(pal,T,neu):
    x0=min(t[0] for t in T);y0=min(t[1] for t in T);w=max(t[0]+t[5]*8 for t in T)-x0;h=max(t[1]+t[6]*8 for t in T)-y0;o=[(118,150,92)]*(w*h*16)
    P0=pal
    for dx,dy,s,tx,ty,tw,th,f in reversed(T):
        pal=P5 if '5' in f else P0 # Teil in Farbreihe 5
        for j in range(th):
            for i in range(tw):
                px=BOEGEN['spr'+s][2][(ty+j)*16+tx+i];fo=bild.form(px) if neu else None
                if neu and not fo and any(px): print('ohne Form',s,tx+i,ty+j)
                ax=dx-x0+8*(tw-1-i if 'h' in f else i);ay=dy-y0+8*(th-1-j if 'v' in f else j)
                for v in range(32):
                    for u in range(32):
                        U=31-u if 'h' in f else u;W=31-v if 'v' in f else v
                        if fo:
                            n=W*32+U;al=fo[3][n]
                            if not al: continue
                            C=pal[fo[0][n]&15];D_=pal[fo[0][n]>>4];m=fo[1][n];z=fo[2][n];q=[min(255,(C[r]+(D_[r]-C[r])*m/255)*z/128) for r in range(3)]
                        else:
                            r=px[W//4*8+U//4]
                            if not r: continue
                            q=pal[r];al=255
                        K=(ay*4+v)*w*4+ax*4+u;g0=o[K];o[K]=tuple(int(g0[r]+(q[r]-g0[r])*al/255) for r in range(3))
    return w*4,h*4,o
W=1700;O=[];BG=(118,150,92)
AUS=[int(q) for q in sys.argv[3:]]
for nr,z in enumerate(X):
    if AUS and nr not in AUS: continue
    for neu in(0,1):
        L_=[mal(p,t,neu) for p,t in z];hh=max(x[1] for x in L_)+16;Rw=[BG if not neu else (108,140,84)]*(W*hh);x=8
        for w,h,o in L_:
            for y in range(h):
                for i in range(w):
                    if x+i<W: Rw[(hh-8-h+y)*W+x+i]=o[y*w+i] if o[y*w+i]!=BG or not neu else (108,140,84)
            x+=w+14
        if x>W: print('zu breit',x)
        O+=Rw
bild.png(sys.argv[1],W,len(O)//W,O)
