"""boeden.py: sucht Bodenmuster neben Toepfen, Truhen und Fackeln in allen Raeumen -> boeden.txt (Schluessel).
Diese Kacheln behalten ihr Bild und scheinen nur unter Moebeln durch."""
from haus import *
from collections import Counter,defaultdict
S={0x12c,0x13c,0x128,0x138,0x1e1,0x1f1}; T3=RAEUME[0x104]; OBJ=set()
for r,L in((0x104,(0x128,0x138,0x1e1,0x1f1)),(0x109,(0x12c,0x13c))):
    for n in L: OBJ.add(fnv(kanon(RAEUME[r].kachel(n))[0]))
EIN=set() # einfarbige Flaechen: Art 5, siehe haus.py
FACKEL={fnv(kanon(phase(0x110,p).kachel(n))[0]) for p in range(3) for n in(0x1c0,0x1c1,0x1c2,0x1c3)}; OBJ|=FACKEL
def key(R,w,C={}):
    k=(R.r,w&1023)
    if k not in C: C[k]=(fnv(kanon(R.kachel(w&1023))[0]),all(R.kachel(w&1023))) if any(R.kachel(w&1023)) else (0,False)
    if len(set(R.kachel(w&1023)))==1: EIN.add(C[k][0])
    return C[k]
N=Counter(); RR=defaultdict(set)
for r,R in RAEUME.items():
    for L in(R.bg1,R.bg2):
        A=Counter(key(R,w)[0] for w in L)
        for i,w in enumerate(L):
            if key(R,w)[0] not in OBJ: continue
            x,y=i%64,i//64
            for dx,dy in((2,0),(-2,0),(0,2),(0,-2)):
                if not(0<=x+dx<64 and 0<=y+dy<64): continue
                u=L[(y+dy)*64+x+dx]; k,voll=key(R,u)
                if k and voll and k not in OBJ and A[k]>=24: N[k]+=1; RR[k].add(r)
def flaechig(k):
    "Anteil der Fundstellen, die waagrecht und senkrecht im Abstand 2 weitergehen"
    a=b=0
    for r in sorted(RR[k])[:12]:
        R=RAEUME[r]
        for L in(R.bg1,R.bg2):
            for i,w in enumerate(L):
                if key(R,w)[0]!=k: continue
                x,y=i%64,i//64; f=lambda X,Y: 0<=X<64 and 0<=Y<64 and key(R,L[Y*64+X])[0]==k
                a+=1; b+=(f(x+2,y) or f(x-2,y)) and (f(x,y+2) or f(x,y-2))
    return b/max(a,1)
def bewegt(gut):
    "alle Phasen bewegter Boeden (Wasser, Laufbaender): Art 6, nur wenn es keinen anderen Boden gibt, sonst flackert er unter Moebeln"
    G=set(gut); B=set()
    for r,R in RAEUME.items():
        A=Counter(w&1023 for L in(R.bg1,R.bg2) for w in L)
        P=[phase(r,p) for p in range(3)]
        for n in range(0x1b0,0x1d0):
            T={fnv(kanon(p.kachel(n))[0]) for p in P if any(p.kachel(n))}
            if len(T)>1 and (T&G or A[n]>=24 and all(all(p.kachel(n)) for p in P)): B|=T
    return B
if __name__=='__main__':
    Z=[(k,n,flaechig(k)) for k,n in N.most_common()]; gut=[k for k,n,f in Z if (f>=.8 or k in EIN and f>=.4) and k not in FACKEL]
    print(len(N),len(gut)); print([(f'{k:016x}',n,round(f,2),hex(min(RR[k]))) for k,n,f in Z if .4<f<.93]); LETZTE=bewegt(gut)|{0x8919e914cceea0c6}  # Gewebekante neben den Laufbaendern
    open(H/'boeden.txt','w').write('\n'.join(f'{k:016x}' +(' 6' if k in LETZTE else ' 5' if k in EIN else '') for k in dict.fromkeys(gut+sorted(LETZTE)))+'\n')
    # Objekte ohne Boden in Reichweite (gleiche Suche wie das Spiel)
    G=set(gut); o=0; m=Counter()
    for r,R in RAEUME.items():
        for L in(R.bg1,R.bg2):
            for i,w in enumerate(L):
                if key(R,w)[0] in OBJ:
                    x,y=i%64,i//64; o+=1
                    if not any(0<=x+sx*2*a<64 and 0<=y+sy*2*(n-a)<64 and key(R,L[(y+sy*2*(n-a))*64+x+sx*2*a])[0] in G for n in range(1,9) for a in range(n+1) for sx in(1,-1) for sy in(1,-1)): m[hex(r)]+=1
    print('Objektkacheln',o,'ohne Boden',sum(m.values()),dict(m))
