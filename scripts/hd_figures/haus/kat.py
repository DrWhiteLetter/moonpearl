"""kat.py: alle Formen der Raeume mit th 3 (aux 3), Fundstellen"""
from haus import *
from collections import defaultdict
A=lade(); th=int(sys.argv[1]); T=defaultdict(list)
ALLE=defaultdict(set)
for r,R in A.items():
    for l,L in((1,R.bg1),(2,R.bg2)):
        for i,w in enumerate(L):
            k=R.kachel(w&1023)
            if any(k):
                q=fnv(kanon(k)[0]); ALLE[q].add((R.th,R.aux))
                if R.th==th: T[q].append((w&1023,r,l,i%64,i//64,w>>10&7))
for q,v in sorted(T.items(),key=lambda t:t[1][0][0]):
    w,r,l,x,y,p=v[0]; print(f'{w:03x} {len(v):5d} {r:x} bg{l} {x},{y} p{sorted({a[5] for a in v})} in {len({a[1] for a in v})} R., andere Saetze {len(ALLE[q])-1}')
