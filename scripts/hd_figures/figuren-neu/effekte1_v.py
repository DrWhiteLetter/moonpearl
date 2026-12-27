# effekte1_v.py aus.png ZOOM plan... : je Eintrag Original | alt | neu auf dunklem und hellem Grund; meldet Deckung mit dem Original
import sys,os;sys.path[:0]=['.','../figuren-glatt'];sys.path.append('../restgrafik')
os.environ['FORMEN']='vorher-shapes.bin'
import importlib,teile,bild
from filter import *
I={e['px']:e for e in FORMEN};Z=int(sys.argv[2]);X=[];nur=set(filter(None,os.environ.get('NUR','').split(',')))
GR=((28,30,46),(196,204,168))
def alt(k,P):
    f=bild.form(k)
    if not f: return lambda i:None
    def g(i):
        al=f[3][i]
        if not al: return None
        ab=f[0][i];A=P[(ab&15)+f[4] if ab&15 else 0] or (0,0,0);E=P[(ab>>4)+f[4] if ab>>4 else 0] or (0,0,0);m=f[1][i];s=f[2][i]
        return tuple(min(255,(A[c]+(E[c]-A[c])*m/255)*s/128) for c in range(3)),al/255
    return g
for name in sys.argv[3:]:
    for b,tx,ty,n,m,bd,sx,sy,bw in importlib.import_module('plan_'+name).PLAN:
        if nur and bd not in nur: continue
        d=open(f'aus/{name}/{bd}','rb').read();W=bw*4;T=n*m*1024;R=[None]*T;O=[None]*T;N=[None]*T;s=u_=0
        P0=None
        for y in range(m):
            for x in range(n):
                k=BOEGEN[b][2][(ty+y)*16+tx+x];e=I.get(k)
                if e and P0 is None: P0=D.palette(e)
        for y in range(m):
            for x in range(n):
                k=BOEGEN[b][2][(ty+y)*16+tx+x];e=I.get(k);P=P0;h=alt(k,P)
                for v in range(32):
                    for u in range(32):
                        o=(y*32+v)*n*32+x*32+u;c=k[v//4*8+u//4]
                        if c: R[o]=((P[c] or (0,0,0)),1.)
                        O[o]=h(v*32+u);i=(((y+sy)*32+v)*W+(x+sx)*32+u)*5;q=d[i:i+5];a=q[4]>127
                        if q[4]: A_=P[q[0]] or (0,0,0);E=P[q[1]] or (0,0,0);N[o]=(tuple(min(255,(A_[j]+(E[j]-A_[j])*q[2]/255)*q[3]/128) for j in range(3)),q[4]/255)
                        s+=a and c>0;u_+=a or c>0
        print('%s:%.0f'%(bd,100*s/max(1,u_)),end=' ')
        for q in (R,O,N): X.append((n*32,m*32,q))
print()
W=int(os.environ.get('BR','1560'))//Z;px=py=rh=0;L=[]
for i in range(0,len(X),3):
    w,h,_=X[i];g=5*w+16
    if px+g>W: px=0;py+=rh+6;rh=0
    L+=[(px,py,X[i],0),(px+w+2,py,X[i+1],0),(px+2*w+4,py,X[i+2],0),(px+3*w+6,py,X[i+1],1),(px+4*w+8,py,X[i+2],1)];px+=g;rh=max(rh,h)
H=py+rh;Oo=[(90,90,90)]*(W*Z*H*Z)
for px,py,(w,h,B),gi in L:
    g=GR[gi]
    for y in range(h):
        for x in range(w):
            c=B[y*w+x];v=g
            if c: v=tuple(int(v[j]+(c[0][j]-v[j])*c[1]) for j in range(3))
            for j in range(Z):
                for i in range(Z): Oo[((py+y)*Z+j)*W*Z+(px+x)*Z+i]=v
bild.png(sys.argv[1],W*Z,H*Z,Oo)
