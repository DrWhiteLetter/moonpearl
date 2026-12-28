"""farben.py : aus/farben.json = Farbreihen, mit denen jede Kachelform in den Raeumen vorkommt (hoechstens 4, moeglichst verschiedene)"""
from haus import *
import json
from collections import defaultdict,Counter
F=defaultdict(Counter)
for r,R in RAEUME.items():
    for ph in range(3):
        P=phase(r,ph)
        for w in {w&0x1fff for L in(R.bg1,R.bg2) for w in L}:
            n=w&1023
            if ph and not 0x1b0<=n<0x1d0: continue
            k=P.kachel(n)
            if any(k): F[fnv(kanon(k)[0])][tuple(v for c in range(16) for v in R.farbe(w>>10&7,c))]+=1
O={}
for q,C in F.items():
    L=[p for p,_ in C.most_common()]; W=[L[0]]
    while len(W)<4 and len(W)<len(L):
        b=max(L,key=lambda p:min(sum(abs(a-c) for a,c in zip(p,x)) for x in W))
        if min(sum(abs(a-c) for a,c in zip(b,x)) for x in W)<150: break
        W.append(b)
    O[f'{q:x}']=W
json.dump(O,open(H/'aus/farben.json','w')); print(len(O),Counter(len(v) for v in O.values()))
