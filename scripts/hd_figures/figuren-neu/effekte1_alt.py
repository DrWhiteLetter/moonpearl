# welche Kacheln stehen noch auf dem alten Stand? effekte1_alt.py BOGEN...  (Bild aus/effekte1/iBOGEN.png)
import sys,os,pickle,glob,collections,importlib,struct
sys.path[:0]=['.','../figuren-glatt'];sys.path.append('../restgrafik')
import teile,bild
from filter import *
import mische
P='../../../app/src/main/assets/hd-pack/sprites/shapes.bin'
A=mische.lies(open('vorher-shapes.bin','rb').read());N=mische.lies(open(P,'rb').read())
LINK={int(z,16) for z in open('../link-neu/link-keys.txt').read().split()};I={e['px']:e for e in FORMEN};W={}
for f in glob.glob('plan_*.py'):
    n=f[5:-3]
    for b,tx,ty,w,m,*_ in importlib.import_module('plan_'+n).PLAN:
        for y in range(m):
            for x in range(w):
                try: W.setdefault(BOEGEN[b][2][(ty+y)*16+tx+x],n)
                except Exception: pass
def stand(k):
    e=I.get(k)
    if not e: return 'KEINE'
    if e['key'] in LINK: return 'LINK'
    if k in W: return W[k]
    return 'ALT' if A.get(e['key'])==N.get(e['key']) else 'ANDERS'
if __name__=='__main__':
    U=collections.defaultdict(collections.Counter)
    for f in glob.glob('cache/*.pkl'):
        for k,(r,n) in pickle.load(open(f,'rb')).items():
            for x in k[1:]: U[x[3:]][f[6:9]]+=n
    for b in sys.argv[1:]:
        B='spr'+b
        if B not in BOEGEN: print('kein',B); continue
        T=BOEGEN[B][2];print('==',b,len(T));Z=9;P=8*Z;R=len(T)//16;O=[(118,150,92)]*(16*P*R*P);pals=collections.Counter()
        for t,k in enumerate(T):
            e=I.get(k);pal=(D.palette(e) if e else None);st=stand(k) if any(k) else ''
            if any(k):
                o=e and(e['bogen'],e['tx'],e['ty']);s=' '+st
                if o and o!=(B,t%16,t//16): s+=' ='+'%s.%d.%d'%o
                u=U.get(o,{})
                if u: s+=' '+','.join(k for k,_ in sorted(u.items(),key=lambda e:-e[1])[:5])
                if pal: pals[tuple(tuple(int(v) for v in c) if c else None for c in pal[1:8])]+=1
                if st=='ALT': print('%d.%d%s'%(t%16,t//16,s[4:]),end=' | ')
            for y in range(P):
                for x in range(P):
                    c=k[y//Z*8+x//Z];q=(t//16*P+y)*16*P+t%16*P+x
                    if c:
                        v=pal[c] if pal and pal[c] else (c*17,)*3; O[q]=tuple(int(a) for a in v)
                        if st not in('ALT','KEINE'): O[q]=tuple((a+2*b)//3 for a,b in zip(O[q],(118,150,92)))
                    if x==0 or y==0: O[q]=(255,255,0) if (t%2==0 and x==0) or (t//16%2==0 and y==0) else (90,120,70)
        print();[print(n,p) for p,n in pals.most_common(6)]
        bild.png('aus/effekte1/i%s.png'%b,16*P,R*P,O)
