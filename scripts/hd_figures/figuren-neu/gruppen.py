"""Kacheln je Figurensorte und gemeinsame Nutzung"""
import sys,glob,collections,pickle,teile,bild
from multiprocessing import Pool
S=teile.S
def f(d):
    R=collections.defaultdict(collections.Counter); N=collections.defaultdict(set)
    for t,V in bild.lese(d).items():
        if t>=1000: continue
        for r in V:
            if not bild.rahmen(r[6]): continue
            k=[]
            for x,y,fl,p in bild.teile(r[6]):
                if any(p):
                    o=teile.ort(p); k.append((x,y,fl&192,o))
                    if o: R[t][o]+=1
            N[t].add(hash(tuple(k)))
    return dict(R),dict(N)
if __name__=='__main__':
    A=collections.defaultdict(collections.Counter); N=collections.defaultdict(set)
    with Pool(6) as p:
        for R,M in p.imap_unordered(f,sorted(set(glob.glob(S+'?*_*.bin')+glob.glob(S+'n*.bin')+[S+'f.bin',S+'k3.bin']))):
            for t,c in R.items(): A[t].update(c)
            for t,c in M.items(): N[t]|=c
    pickle.dump(dict(A),open(S+'orte.pkl','wb'))
    for t in sorted(A):
        b=collections.Counter(o[0] for o in A[t]); print('%03x'%t,len(N[t]),'Posen',' '.join('%s:%d'%(k[3:],v) for k,v in b.most_common()))
