import teile,collections,glob,bild
from filter import *
B={'spr'+a for a in '029 048 049 056 057 058 062 066 067'.split()}
R=collections.defaultdict(collections.Counter);C={}
for f in glob.glob('cache/*.pkl'):
    t=int(f[6:9],16)
    for k,(r,n) in teile.posen([t]).items():
        for q in r[6]:
            for x,y,fl,p in bild.teile([q]):
                o=teile.ort(p) if any(p) else None
                if o and o[0] in B: R[(o[0],o[1],o[2])][('%x'%t,fl>>1&7)]+=n
G=collections.defaultdict(set)
for (b,x,y),c in R.items(): G[(b,tuple(sorted(c)))].add((x,y))
for (b,c),s in sorted(G.items()): print(b,c,' '.join('%d.%d'%q for q in sorted(s,key=lambda a:(a[1],a[0]))))
for e in FORMEN:
    if e['bogen'] in B:
        P=D.palette(e); 
        if P: C.setdefault((e['bogen'],tuple(tuple(map(int,c)) if c else None for c in P[:8])),[]).append((e['tx'],e['ty']))
for (b,P),s in C.items(): print(b,P[1:],s)
