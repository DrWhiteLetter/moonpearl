import sys; sys.path[:0]=['../figuren-uebersicht','../figuren-glatt']
from filter import *
import collections
for b in ['spr023','spr024','spr027','spr039','spr044','spr047','spr054']:
    W=collections.defaultdict(list)
    for i,k in enumerate(BOEGEN[b][2]):
        if any(k): W[k].append((i%16,i//16))
    print(b,[v for v in W.values() if len(v)>1])
