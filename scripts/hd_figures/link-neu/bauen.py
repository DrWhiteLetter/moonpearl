"""Link als 3D-Modell in alle Posen stellen und als HD-Kacheln ausgeben.
python3 bauen.py            fehlende Posen anpassen (posen.json), rendern, hd.bin und Kontaktblaetter schreiben
python3 bauen.py neu K2_0.. genannte Posen neu anpassen ("alle" = alles)"""
import sys,os,json,subprocess
from ziele import *; import probe
H=probe.H; S=probe.S; R=1.12
def cc(q,z):
    if not os.path.exists(z) or os.path.getmtime(z)<max(os.path.getmtime(H+x) for x in(q,'modell.h','link.cpp')): subprocess.check_call(['clang++','-O3','-ffast-math','-mcpu=native','-std=c++17','-o',z,H+q])
n_=lambda a,b: f'{a}{b[0]}_{b[1]}'
# zusammenhaengende Figuren: Kopf- und Koerperblock ueberlappen im Bogen
VERBUND={(0,10):(0,11),(2,10):(2,11),(4,10):(4,11),(6,10):(6,11),(8,10):(8,11),(2,34):(2,35),(2,37):(2,38),(4,34):(4,35),(4,37):(4,38),(0,37):(0,38),(3,13):(3,14),(5,13):(5,14),(7,13):(7,14),(0,13):(1,14),(2,22):(4,22),(12,48):(12,49)}
KOPF=dict(HY); KOPF.update({(2,34):F,(2,37):F,(4,34):Bk,(4,37):-R,(0,37):-R,(2,22):R,(4,50):F,(12,48):F,(6,50):-R,(0,50):2.6,(2,50):2.6,(6,18):F,(8,18):F,(10,14):R,(12,14):R,(14,14):R,(2,46):2.2})
for k in((10,50),(8,52),(2,52)): KOPF.pop(k,None)
KOPF[(0,13)]=.35
HASE={(10,50):F,(8,52):R,(2,52):Bk}; HASENKOERPER={b for k,us in use.items() if k[0]=='B' for b in[k[1]] for u in us if u[5] in HASE}
KOE=koerper(); KOE.update({(2,35):F,(2,38):F,(4,35):Bk,(4,38):-R,(0,38):-R,(4,22):R,(8,54):F,(8,50):-R,(1,14):.5,(14,54):Bk,(12,49):F,(6,48):2.2,(8,48):2.2,(10,48):2.2})
for k in((6,18),(8,18),(10,14),(12,14),(14,14)): KOE.pop(k,None)
for k in((0,0),(11,18),(0,26),(14,30)): KOE.pop(k,None)
KOE[(14,30)]=F; KOE[(11,18)]=R
WASSER=[(6,18),(8,18),(10,14),(12,14),(14,14),(0,37)]  # alte Wasser- und Blitzpunkte bleiben davor
NASS={b for k in use if k[0]=='B' for b in[k[1]] if sum(c in(1,15) for c in px(b))>30 and b not in HASENKOERPER}
for b in NASS: KOE.pop(b,None)
# gleiche obere Haelfte -> gleiche Stellung
KGLEICH={(6,0):(2,0),(12,22):(0,0),(2,40):(0,0),(10,14):(0,0),(12,14):(0,0)}
ANKER={(14,38):(12,2),(2,4):(10,30),(12,26):(3,14),(6,22):(0,6),(8,22):(2,6),(4,54):(2,24),(6,54):(4,24),(12,38):(6,38)}
#            Augen Mund Zipfel Blick   (0 normal, 1 zu, 2 weit, 3 zugekniffen; Mund 0 Laecheln 1 offen 2 weit offen 3 besorgt)
AUSDRUCK={(99,1):(1,3),(6,0):(0,1),(14,0):(2,1),(10,0):(2,2),(4,10):(2,1),(0,13):(2,2),(5,13):(2,1),(3,13):(0,0),(2,34):(2,1),(2,37):(2,2),(4,37):(2,1),(0,37):(3,3),(0,40):(0,3),(2,40):(0,3),(12,48):(0,3),(6,50):(0,3),(4,50):(0,1),(10,22):(0,0),(8,18):(2,2),(14,14):(2,2),(8,0):(0,3),(6,8):(0,3),(12,22):(0,0)}
UEBER={}  # Name -> {Stelle: Wert} Handkorrektur
if os.path.exists(H+'hand.json'): UEBER=json.load(open(H+'hand.json'))
def anpassen(namen=None):
    P=json.load(open(H+'posen.json')) if os.path.exists(H+'posen.json') else {}
    UNB_K={9,10,14,13,2}; UNB_B={3,4,8,11,12,1,15}
    vk=set(VERBUND); vb=set(VERBUND.values()); Z=[]
    for b,y in KOPF.items():
        p=px(b); 
        if b in vk: p=[16 if i>=128 and c in UNB_K|{5,7,6} else c for i,c in enumerate(p)]
        if b in WASSER: p=[16 if c in(1,15,0) else c for c in p]
        if b in((4,50),(0,50),(2,50),(2,22)): p=[16 if c in(13,14,5) else c for c in p]
        Z.append((n_('K',b),'K',.88*(y/abs(y)) if abs(y)==R else y,p,'-'))
    for b,y in KOE.items():
        p=px(b)
        if b in vb: p=[16 if c in UNB_B or(i<128 and c in(0,5)) else c for i,c in enumerate(p)]
        if b in HASENKOERPER: p=[{8:14,1:7,15:14,4:14,3:14}.get(c,c) for c in p]
        Z.append((n_('B',b),'B',y,p,n_('B',ANKER[b]) if b in ANKER else '-'))
    Z=[z for z in Z if (namen and ('alle' in namen or z[0] in namen)) or z[0] not in P]
    for z in list(Z):
        if z[4]!='-' and z[4] not in [q[0] for q in Z]: Z+=[(z[4],'B',KOE[tuple(map(int,z[4][1:].split('_')))],px(tuple(map(int,z[4][1:].split('_')))),'-')]
    if Z:
        print('Anpassen',len(Z)); cc('anpassen.cpp',S+'anpassen')
        open(S+'z.txt','w').write(''.join(f"{a} {n} {y} {''.join('0123456789abcdefg'[c] for c in p)} {k}\n" for n,a,y,p,k in Z))
        for l in subprocess.check_output([S+'anpassen',S+'z.txt'],text=True).splitlines(): w=l.split(); P[w[0]]=[float(x) for x in w[1:]]
        json.dump(P,open(H+'posen.json','w'))
    for a,b in KGLEICH.items(): P[n_('K',a)]=P[n_('K',b)]
    for a,b in HGLEICH.items(): P[n_('B',a)]=P[n_('B',b)]
    for n,d in UEBER.items():
        w=list(P.get(n) or [0]*18)
        for i,x in d.items(): w[int(i)+1]=x
        P[n]=w
    return P
J=[]
def kz(name,b,w,dx=0,dy=0,sc=.95,hase=0):
    a=(AUSDRUCK.get(b,(0,0))+(1.0,0,0))[:5]; J.append(f"K {S}t/{name} {w[1]} {w[2]} {w[3]} {w[4]-dx} {w[5]+dy} {sc} {a[0]} {a[1]} {a[2]} {a[3]} {a[4]} {hase}")
def bz(name,w,dx=0,dy=0,sc=1,hase=0): J.append(f"B {S}t/{name} {w[1]} {w[2]} {w[3]} {w[4]-dx} {w[5]+dy} {sc} "+' '.join(map(str,w[6:18]))+f' 0 0 {hase}')
HASENPOSE={(10,50):(0,-.05,0,0,-2.1),(8,52):(.8,-.05,0,.3,-2.1),(2,52):(3.14,-.05,0,0,-2.1)}
HGLEICH={(4,52):(2,4),(6,52):(0,4),(0,52):(6,2),(14,50):(10,2),(10,52):(0,2),(12,52):(2,2)}
SPRITZ={(6,16):(6,18),(8,16):(8,18)}
OBEN={(4,50):(8,54),(0,50):(10,28),(2,50):(10,28),(10,22):(14,26),(12,22):(4,28),(14,22):(10,28)}  # Kopfblock zeigt auch die erhobenen Arme
KLEIN={(10,8):(.5,.45),(12,8):(-.3,-.5)}
# einzelne Zusatzkacheln: gestreckter Schwertarm, winziger Link am Ende des Sturzes; die losen Haende des Sturzes entfallen (das Modell hat eigene)
ARMK,WINZIG,LOSE=(12,51),(9,14),[(2,13),(0,15)]
def kachel(D,t):
    z=bytearray()
    for y in range(32):
        o=((t//2*32+y)*64+t%2*32)*5
        for x in range(32): a,c,m,s,al=D[o+x*5:o+x*5+5]; z+=bytes((a|c<<4,m,s,al)) if al else b'\0\0\0\0'
    return bytes(z)
def lad(n): return open(S+'t/'+n,'rb').read()
def ueber(o,u): return b''.join(o[i:i+5] if o[i+4]>=u[i+4] or o[i+4]>127 else u[i:i+5] for i in range(0,20480,5))
def altpunkte(b,D,nur=(1,15)):
    "Wasser und Blitze des bisherigen HD-Bildes ueber die neue Zeichnung"
    D=bytearray(D); A=ALT(b)
    for i in range(0,20480,5):
        q=A[i:i+5]
        if q[4]>100 and (q[0] if q[2]<128 else q[1]) in nur: D[i:i+5]=q
    return bytes(D)
_alt=None
def ALT(b):
    global _alt
    if _alt is None: _alt=f.lies(H+'../figuren/gesamt/hd.bin')
    D=bytearray(20480)
    for t in range(4):
        k=T[(b[1]+t//2)*16+b[0]+t%2]
        if not any(k): continue
        d=_alt[f.fnv(k)]
        for y in range(32):
            for x in range(32): i=(y*32+x)*4; o=((t//2*32+y)*64+t%2*32+x)*5; D[o:o+5]=bytes((d[i]&15,d[i]>>4,d[i+1],d[i+2],d[i+3]))
    return bytes(D)
def rendern(P):
    J.clear(); os.makedirs(S+'t',exist_ok=True); TEILE={}
    for b in KOPF:
        w=P[n_('K',b)]; kz(n_('K',b),b,w)
        if b in VERBUND:
            c=VERBUND[b]; dx=(c[0]-b[0])*8 if b==(0,13) else 0; q=P[n_('B',c)]
            kz(n_('K',b)+'u',b,w,dx,8); bz(n_('B',c)+'o',q,-dx,-8)
        if b in OBEN: bz(n_('K',b)+'arm',P[n_('B',OBEN[b])],0,-8)
    for b in KOE: bz(n_('B',b),P[n_('B',b)],hase=int(b in HASENKOERPER))
    for b,c in SPRITZ.items(): kz(n_('K',b),c,P[n_('K',c)],0,-8)
    LK=(0,.5,.1,-1.15,8.6,-.9); LB=(0,.5,0,-1.4,-3.0,-4.4,-3.4,4.0,3,3.2,4.6,3,-1.8,.3,0,1.8,-.2,.6)  # liegend, 24 breit ab (13,18)
    for i in(0,1): kz(f'liegK{i}',(99,1),LK,8*i); bz(f'liegB{i}',LB,8*i)
    bz('hockB',(0,3.14,.35,0,0,-7.6,-4.6,4,1,4.6,4,1,-2.3,0,0,2.3,0,0),sc=.95); kz('hockK',(4,0),(0,3.14,.5,0,0,1.2),sc=.85)
    for b,p in HASENPOSE.items(): kz(n_('K',b),b,(0,)+p,sc=.98,hase=1)
    for b,(y,r) in KLEIN.items():
        kz(n_('K',b)+'k',(0,13),(0,y,0,r,-2.0*r/.45,1.2),sc=.55); bz(n_('K',b)+'b',(0,y,0,r,1.5*r/.45,-6.0,-4.6,7,1,4.6,7,1,-2.2,.4,0,2.2,.2,1),sc=.55)
    J.append(f"B {S}t/armk 0 0 0 0 4 1 "+' '.join(['0']*12)+' 0 0 0 1')
    kz('winzk',(0,13),(0,.5,0,.45,-.45,.75),4,4,sc=.36); bz('winzb',(0,.5,0,.45,.55,-3.9,-4.6,7,1,4.6,7,1,-2.2,.4,0,2.2,.2,1),4,4,sc=.36)
    open(S+'j.txt','w').write('\n'.join(J)+'\n'); cc('link.cpp',S+'link'); subprocess.check_call([S+'link',S+'j.txt'])
    # Kacheln: Block (Bogenplatz) -> Bild; spaetere ueberschreiben nicht
    B={}
    for b in KOPF:
        D=lad(n_('K',b))
        if b in VERBUND:
            c=VERBUND[b]; D=ueber(D,lad(n_('B',c)+'o')); E=ueber(lad(n_('K',b)+'u'),lad(n_('B',c)))
            if b==(0,37): E=altpunkte(c,E,(1,))
            B[c]=E
        if b in OBEN: D=ueber(D,lad(n_('K',b)+'arm'))
        if b in WASSER: D=altpunkte(b,D,(1,) if b==(0,37) else (1,15))
        B[b]=D
    for b in KOE:
        if b not in B: B[b]=lad(n_('B',b))
    for b in HASENPOSE: B[b]=lad(n_('K',b))
    for b in KLEIN: B[b]=ueber(lad(n_('K',b)+'k'),lad(n_('K',b)+'b'))
    for b in SPRITZ: B[b]=altpunkte(b,lad(n_('K',b)))
    for i in(0,1): B[(13+i,18)]=ueber(lad(f'liegK{i}'),lad(f'liegB{i}'))
    kopfueber=lambda D: b''.join(D[y*320:y*320+320] for y in range(63,-1,-1))  # Salto
    B[(0,26)]=kopfueber(B[(14,30)]); B[(4,20)]=kopfueber(B[(2,4)]); B[(0,20)]=kopfueber(B[(4,0)]); B[(2,20)]=ueber(lad('hockB'),lad('hockK'))
    # nach Inhalt zusammenfuehren; Vorbilder zuerst
    K={}; ordn=sorted(B,key=lambda b:(b in KGLEICH or b in ANKER,b in VERBUND or b in VERBUND.values(),-len(use.get(('K',b),[]))-len(use.get(('B',b),[]))))
    for b in ordn:
        for t in range(4):
            k=T[(b[1]+t//2)*16+b[0]+t%2]
            if not any(k) or k in K: continue
            z=bytearray()
            for y in range(32):
                o=((t//2*32+y)*64+t%2*32)*5
                for x in range(32): a,c,m,s,al=B[b][o+x*5:o+x*5+5]; z+=bytes((a|c<<4,m,s,al)) if al else b'\0\0\0\0'
            K[k]=bytes(z)
    for b,z in((ARMK,kachel(lad('armk'),1)),(WINZIG,kachel(ueber(lad('winzk'),lad('winzb')),0)),*((b,bytes(4096)) for b in LOSE)): K[T[b[1]*16+b[0]]]=z
    D={f.fnv(k):v for k,v in K.items()}; f.schreib(H+'hd.bin',D); print(len(D),'Kacheln, Fehler',f.pruefe(D)); return D
def bildblock(D,b,vs=0):
    r=bytearray(20480); alt=0
    for t in range(4):
        k=T[(b[1]+t//2)*16+b[0]+t%2] if (b[1]+t//2)*16+b[0]+t%2<len(T) else bytes(64)
        if not any(k): continue
        d=D.get(f.fnv(k))
        if d is None: ALT(b); d=_alt[f.fnv(k)]
        for y in range(32):
            for x in range(32): i=(y*32+x)*4; o=((t//2*32+y)*64+t%2*32+x)*5; r[o:o+5]=bytes((d[i]&15,d[i]>>4,d[i+1],d[i+2],d[i+3]))
    return bytes(r)
def vflip(D): return b''.join(D[y*320:y*320+320] for y in range(63,-1,-1))
def blatt(D,IDX,datei,sp=10,p=0,z=1):
    import kontakt as kt
    Z=(len(IDX)+sp-1)//sp; CW,CH=150,124; W=sp*CW; Q=bytearray((104,128,84)*(W*Z*CH))
    for n,i in enumerate(IDX):
        y,x,t=B[i]; X,Y=n%sp*CW,n//sp*CH
        for q in range(2):
            for b,c,dx,dy in((bl(S2[i]),t&15,0,8),(bl(S1[i]),t>>4,x,y)):
                if c==15: continue
                E=kt.flip(kt.orig(b) if q==0 else bildblock(D,b),c&4); E=vflip(E) if c&8 else E; probe.lege(Q,W,E,X+5+q*72+dx*4,Y+12+dy*4,3 if p==0 and bl(S1[i]) in HASE else p)
    if z>1: W,h,Q=probe.gross(Q,W,Z*CH,z); probe.png(datei,W,h,Q)
    else: probe.png(datei,W,Z*CH,Q)
if __name__=='__main__':
    from multiprocessing import Process
    a=sys.argv[1:]; P=anpassen(a[1:] if a[:1]==['neu'] else None); D=f.lies(H+'hd.bin') if a[:1]==['zeig'] else rendern(P); I=list(map(int,open(S+'idx.txt').read().split())) if os.path.exists(S+'idx.txt') else list(range(303))
    I=I+[60,61]
    if a[:1]==['zeig']: blatt(D,[int(x) for x in a[2:]],a[1],5,z=2); sys.exit()
    PR=[Process(target=blatt,args=(D,I[q:q+28],S+f'n{q//28}.png',7)) for q in range(0,len(I),28)]; [x.start() for x in PR]; [x.join() for x in PR]
    for q in range(0,len(I),28): print(q//28,I[q:q+28])
