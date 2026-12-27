# effekte1_pose.py aus.png neu.bin N : zusammengesetzte Aufnahmen, die Effektkacheln enthalten, alt | neu
import sys,os,glob,collections,subprocess,pickle;sys.path[:0]=['.','../figuren-glatt','../figuren-uebersicht']
os.environ.setdefault('HD_TMP','/tmp/hd_figures')
if len(sys.argv)==4:
    for i,b in enumerate(('vorher-shapes.bin',sys.argv[2])): subprocess.check_call([sys.executable,sys.argv[0],'aus/effekte1/_p%d.pkl'%i,sys.argv[3]],env={**os.environ,'FORMEN':b})
    import bild
    A,B=[pickle.load(open('aus/effekte1/_p%d.pkl'%i,'rb')) for i in (0,1)];Z=2;W=780;px=py=rh=0;P=[]
    for (n,w,h,a),(_,_,_,b) in zip(A,B):
        g=2*w+12
        if px+g>W: px=0;py+=rh+6;rh=0
        P.append((px,py,w,h,a,b));print(n,(px*Z,py*Z),end=' ');px+=g;rh=max(rh,h)
    H=py+rh;O=[(90,90,90)]*(W*H*Z*Z)
    for px,py,w,h,a,b in P:
        for q,I in enumerate((a,b)):
            for y in range(h):
                for x in range(w):
                    if px+q*(w+2)+x>=W: continue
                    for j in range(Z):
                        for i in range(Z): O[((py+y)*Z+j)*W*Z+(px+q*(w+2)+x)*Z+i]=I[y*w+x]
    bild.png(sys.argv[1],W*Z,H*Z,O);sys.exit()
import importlib,teile,bild
from filter import *
M={}
for g in 'abc':
    for b,tx,ty,w,m,n,*_ in importlib.import_module('plan_effekte1'+g).PLAN:
        for y in range(m):
            for x in range(w): M[BOEGEN[b][2][(ty+y)*16+tx+x]]=n
seh=collections.Counter();da=set();O=[]
for f in sorted(set(glob.glob(teile.S+'?*_*.bin')+glob.glob(teile.S+'n*.bin')+[teile.S+'f.bin',teile.S+'k3.bin'])):
    for t,V in bild.lese(f).items():
        for r in V:
            T=[(x,y,fl,p) for x,y,fl,p in bild.teile(r[6]) if any(p)];N=tuple(sorted({M[p] for *_,p in T if p in M}))
            if not N or len(T)>60: continue
            k=(t,N);
            if seh[k]>=1 or sum(seh[(t,q)] for q in [N])>1: continue
            b=bild.rahmen(r[6])
            if b[2]-b[0]>90 or b[3]-b[1]>90: continue
            seh[k]+=1;w,h,B=bild.malen(r,(60,72,60));O.append(('%x:%s'%(t,'+'.join(N)),w,h,B))
pickle.dump(O[:int(sys.argv[2])],open(sys.argv[1],'wb'));print(len(O))
