"""pakete.py PACK.bin : verteilt alle noch alten Raumkacheln auf Pakete -> aus/paket_NAME.txt (Schluessel Nummer Raum Ebene x,y Phase Farbreihe Anzahl Saetze)"""
from haus import *
from collections import defaultdict,Counter
A=mische.lies(open(H/'aus/vorher.bin','rb').read()); B=mische.lies(open(sys.argv[1],'rb').read())
alt={k for k in A if sum(a!=b for a,b in zip(A[k],B[k]))<=8}
W=defaultdict(list)
for r,R in RAEUME.items():
    for ph in range(3):
        P=phase(r,ph)
        for l,L in((1,R.bg1),(2,R.bg2)):
            for i,w in enumerate(L):
                n=w&1023
                if ph and not 0x1b0<=n<0x1d0: continue
                k=P.kachel(n)
                if any(k):
                    q=fnv(kanon(k)[0])
                    if q in alt: W[q].append((R.th,r,l,i%64,i//64,n,ph,w>>10&7))
HEIM={6:'th6',18:'th18_5',5:'th18_5',4:'th4_1',1:'th4_1',9:'th9_12',12:'th9_12',13:'th13',14:'th14_8',8:'th14_8',7:'schloss',10:'schloss',11:'schloss',19:'schloss',2:'schloss',20:'th13',15:'th13',17:'th13',3:'schloss'}
G=defaultdict(list)
for q,v in W.items():
    t=Counter(a[0] for a in v); n=Counter(a[5] for a in v).most_common(1)[0][0]
    p=HEIM[t.most_common(1)[0][0]] if len(t)<=3 else 'mauern' if n<0xb0 else 'boeden' if n<0x140 else 'dinge'
    a=min(v,key=lambda a:(a[6],a[1])); G[p].append((n,q,a,len(t)))
if __name__=='__main__':
    for p,z in sorted(G.items()):
        z.sort(); open(H/f'aus/paket_{p}.txt','w').write(''.join(f'{q:016x} {a[5]:03x} {a[1]:x} bg{a[2]} {a[3]},{a[4]} ph{a[6]} p{a[7]} {s}\n' for n,q,a,s in z))
        print(p,len(z),'Raeume',len({a[1] for n,q,a,s in z}))
