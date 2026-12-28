"""pruef_ereignis.py : vergleicht jede HD-Oberweltkachel verkleinert mit der Vorlage (bestes Gebiet); niedrige Aehnlichkeit = falsches Bild"""
import sys; from orig_m16 import *; from multiprocessing import Pool
def lum(o): return [.3*p[0]+.59*p[1]+.11*p[2] for p in o]
def korr(a,b):
    n=len(a); ma,mb=sum(a)/n,sum(b)/n; va=sum((x-ma)**2 for x in a); vb=sum((x-mb)**2 for x in b); c=sum((x-ma)*(y-mb) for x,y in zip(a,b))
    if va<n*30: return 1.0 if vb<n*400 else 0.0
    return c/(va*vb)**.5 if vb else 0
def eins(a):
    d,n=a; f=R_/KP/('darkworld/dw' if d else 'overworld/ow'); f=Path(f'{f}_m16_{n:04d}.png')
    if not f.exists(): return d,n,None,None
    w,h,o=png(f); k=[[sum(o[(y*4+j)*64+x*4+i][c] for j in range(4) for i in range(4))/16 for c in range(3)] for y in range(16) for x in range(16)]; kl=lum(k); best=(-2,0)
    for g in G[d]:
        q=original(g,[n])[n][2]; ql=lum([q[y*4*64+x*4] for y in range(16) for x in range(16)]); best=max(best,(korr(kl,ql),g))
    return d,n,*best
A=T._A; TH=A.get_bytes(X.ASSET_OVERWORLD_AUX_TILE_THEMES); G=[[],[]]
for d in (0,1):
    s=set()
    for g in range(64*d,64*d+64):
        if (TH[g],) not in s: s.add((TH[g],)); G[d].append(g)
if __name__=='__main__':
    a,b=int(sys.argv[1],0),int(sys.argv[2],0)
    with Pool(5) as p: E=p.map(eins,[(d,n) for d in(0,1) for n in range(a,b)],4)
    for d in(0,1):
        print('dunkel' if d else 'licht','fehlt:',[n for x,n,s,_ in E if x==d and s is None]); print(' schwach:',[(n,round(s,2),hex(g)) for x,n,s,g in sorted((e for e in E if e[2] is not None),key=lambda e:e[2]) if x==d and s<.55])
