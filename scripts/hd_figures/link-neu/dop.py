from ziele import *
O={}
for t,k in enumerate(T):
    if any(k): O.setdefault(k,[]).append((t%16,t//16))
d={k:v for k,v in O.items() if len(v)>1}
print(len(d))
def block(t): return [k for k in use if k[1][0]<=t[0]<k[1][0]+2 and k[1][1]<=t[1]<k[1][1]+2]
for k,v in d.items(): print(sum(map(bool,k)),v,[ [a[0]+str(a[1]) for a in block(t)] for t in v][:5])
# andere Boegen
print('fremd',[(e['bogen'],e['tx'],e['ty']) for e in f.FORMEN if e['px'] in O and e['bogen']!='link'][:20])
