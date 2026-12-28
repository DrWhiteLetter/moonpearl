"""offen.py PACK.bin [JSON] : Kacheln aller Raeume, die noch das Bild aus aus/vorher.bin haben, nach Kachelsatz (th) und Verbreitung"""
from haus import *
import json
from collections import defaultdict,Counter
A=mische.lies(open(H/'aus/vorher.bin','rb').read()); B=mische.lies(open(sys.argv[1],'rb').read())
alt={k for k in A if sum(a!=b for a,b in zip(A[k],B[k]))<=8}
W=defaultdict(list); RT=defaultdict(set)
for r,R in RAEUME.items():
    RT[R.th].add(r)
    for ph in range(3):
        P=phase(r,ph)
        for l,L in((1,R.bg1),(2,R.bg2)):
            for i,w in enumerate(L):
                n=w&1023
                if ph and not 0x1b0<=n<0x1d0: continue
                k=P.kachel(n)
                if any(k):
                    q=fnv(kanon(k)[0])
                    if q in alt: W[q].append((r,R.th,l,i%64,i//64,n,ph))
print('Formen in Raeumen offen:',len(W),'von',len({q for q in W}|(set(B)-alt)),'; Bibliothek alt gesamt',len(alt))
V=Counter(); E=defaultdict(set)
for q,v in W.items():
    t={a[1] for a in v}; V[len(t)]+=1
    if len(t)==1: E[next(iter(t))].add(q)
print('Verbreitung (Zahl der Saetze: Formen)',sorted(V.items()))
for t in sorted(RT): print(f'th {t:2d}: {len(RT[t]):3d} Raeume, nur hier {len(E[t]):4d}, insgesamt offen {sum(any(a[1]==t for a in v) for v in W.values()):4d}',[f'{r:x}' for r in sorted(RT[t])][:12])
if len(sys.argv)>2: json.dump({f'{q:016x}':v[:40] for q,v in W.items()},open(sys.argv[2],'w'))
