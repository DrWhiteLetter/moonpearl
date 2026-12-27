import teile,glob,collections,sys,pickle
B={'spr023','spr024','spr027','spr039','spr044','spr047','spr054'}
N=collections.defaultdict(collections.Counter)
for f in sorted(glob.glob('cache/*.pkl')):
    t=f[6:9]
    for k,(r,n) in pickle.load(open(f,'rb')).items():
        for x in k[1:]:
            if x[3] in B: N[x[3],x[4]//2*2,x[5]//2*2][t]+=n
for k in sorted(N): print(k[0][3:],k[1],k[2],' '.join('%s:%d'%e for e in N[k].most_common(9)))
