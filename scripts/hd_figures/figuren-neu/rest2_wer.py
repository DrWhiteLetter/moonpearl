"""rest2_wer.py: Posen (auch ausserhalb des Cache), in denen die Kacheln aus rest2 vorkommen"""
import sys,glob,collections,pickle; sys.path[:0]=['../figuren-uebersicht','../figuren-glatt']
import teile,bild
from filter import *
Z={BOEGEN['spr'+b][2][t]:(b,t%16,t//16) for b,L in {'026':[1],'015':[8,10,12,14,40,42],'090':[1,20,42],'091':[24,8,10,44,14],'092':[3,5,21,31],'005':[33],'001':[26],'000':[34,35,36,37,50,51,52,53]}.items() for t in L}
C=collections.defaultdict(collections.Counter); R={}
for f in sorted(glob.glob(teile.S+'*.bin')):
    try: J=bild.lese(f)
    except Exception: print("kaputt",f); continue
    for t,V in J.items():
        for r in V:
            for *_,p in bild.teile(r[6]):
                if p in Z: C[Z[p]][(f.split('/')[-1],'%x'%t)]+=1; R.setdefault((Z[p],t),r)
for k in sorted(C): print(k,C[k].most_common(5))
pickle.dump(R,open(teile.S+'../rest2_R.pkl','wb'))
