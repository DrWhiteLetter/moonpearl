import pickle,glob,collections,teile,bild
B='014 015 021 028 052 076 077 078'.split()
C=collections.defaultdict(collections.Counter)
for f in glob.glob('cache/*.pkl'):
    t=f[6:9]
    for k,(r,n) in pickle.load(open(f,'rb')).items():
        for x,y,fl,p in bild.teile(r[6]):
            o=any(p) and teile.ort(p)
            if o and o[0][3:] in B: C[o[0][3:],o[1]//2*2,o[2]//2*2][t+':r%d'%(fl>>1&7)+('h' if fl&64 else '')]+=n
for b in B:
    for ty in (0,2):
        for tx in range(0,16,2): print(b,tx,ty,dict(C[b,tx,ty].most_common(7)))
