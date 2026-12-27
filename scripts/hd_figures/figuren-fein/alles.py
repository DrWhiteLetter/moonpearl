"""alles.py AUSGABE DUMPS...: rechnet alle Figurenkacheln fein. Umfeld aus den zusammengesetzten Figuren (haeufigstes), sonst aus dem Bogen.
Unveraendert: Link, Schrift und Zeichentafeln, reine Schattenformen."""
import sys,os,collections,pickle,ctypes
from multiprocessing import Pool
sys.path[:0]=['../figuren-glatt','../figuren-uebersicht','.']
from filter import *
import bild,vorschau,fprobe as probe
hell=lambda c:.3*c[0]+.59*c[1]+.11*c[2]
import importlib.util as _u; _q=_u.spec_from_file_location('mische','../restgrafik/mische.py'); mische=_u.module_from_spec(_q); _q.loader.exec_module(mische)
G=mische.lies(open('vorher-shapes.bin','rb').read())  # Stand vor dieser Charge
LINK=lies('../link-neu/hd.bin'); I={e['px']:e for e in FORMEN}; TIEF={hochpx(k):k for k in I if I[k]['key_hoch']}
def grundform(p): return (p,0) if p in I else (TIEF[p],8) if p in TIEF else (None,0)
def sammle(f):
    Z=collections.defaultdict(collections.Counter); ge=set()
    for t,V in bild.lese(f).items():
        if t>=1000: continue
        for r in V:
            pal,Q=r[5],r[6]; h=hash((pal,tuple((q[0],b''.join(q[1])) for q in Q)))
            if h in ge: continue
            ge.add(h); C=[((v&31)*255//31,(v>>5&31)*255//31,(v>>10&31)*255//31) for v in pal]; TE=list(bild.teile(Q)); K={}
            voll=[any(p) and any(hell(C[(fl>>1&7)*16+v])>=62 for v in p if v) for x,y,fl,p in TE]
            for (x,y,fl,p),v in reversed(list(zip(TE,voll))):
                if v:
                    for j in range(8):
                        for i in range(8):
                            c=p[(7-j if fl&128 else j)*8+(7-i if fl&64 else i)]
                            if c: K[x+i,y+j]=(fl>>1&7)*16+c
            for (x,y,fl,p),v in zip(TE,voll):
                if not v: continue
                b,d=grundform(p)
                if b is None: b,d=p,0
                ro=(fl>>1&7)*16; g=bytearray(576)
                for j in range(24):
                    for i in range(24):
                        if 8<=i<16 and 8<=j<16: c=p[(j-8)*8+i-8]; g[j*24+i]=ro+c if c else 0
                        else: g[j*24+i]=K.get((x+(23-i if fl&64 else i)-8,y+(23-j if fl&128 else j)-8),0)
                Z[b][bytes(g),ro+d,bytes(z for c in C for z in c)]+=1
    return {k:v.most_common(40) for k,v in Z.items()}
def wahl(Z):
    "haeufigstes Umfeld, in dem die Figur an den Kachelkanten weitergeht"
    def wert(cn):
        (g,ro,rgb),n=cn; da=fort=0
        for i in range(8):
            for p,q in((8*24+8+i,7*24+8+i),(15*24+8+i,16*24+8+i),((8+i)*24+8,(8+i)*24+7),((8+i)*24+15,(8+i)*24+16)):
                if g[p]: da+=1; fort+=bool(g[q])
        C={c for y in range(8,16) for c in g[y*24+8:y*24+16] if c}; L=[hell(rgb[c*3:c*3+3]) for c in C]
        return n*(.05+(fort/da if da else 1))**3*(.1 if len(L)>1 and max(L)-min(L)<70 or max(L)<110 else 1)   # abgeblendete Farben taugen nicht
    dz=lambda k:sum((hell(k[2][c*3:c*3+3])<62)!=(c&7==5) for c in {c for y in range(8,16) for c in k[0][y*24+8:y*24+16] if c})
    mi=min(dz(k) for k in Z)
    g,ro,rgb=max(Z.items(),key=lambda cn:wert(cn)*.02**(dz(cn[0])-mi))[0]
    # Umfeld punktweise nach Mehrheit: was nur in einzelnen Bildern danebenliegt (Waffe, andere Pose), zaehlt nicht
    g=bytearray(g); V=[(k,n) for k,n in Z.items() if dz(k)==mi]; su=sum(n for _,n in V)
    for y in range(24):
        for x in range(24):
            if 8<=x<16 and 8<=y<16: continue
            i=y*24+x; H=collections.Counter()
            for k,n in V:
                c=k[0][i]; H[0 if not c else c-(k[1]&0xf0) if c&0xf0==k[1]&0xf0 else 99]+=n
            c,n=H.most_common(1)[0]
            if n>=.45*su and c!=99: g[i]=c+(ro&0xf0) if c else 0
            elif H[0]<.5*su: g[i]=g[min(15,max(8,y))*24+min(15,max(8,x))]
            else: g[i]=0
    return bytes(g),ro,rgb
def weiter(g,dk):
    "Farbflaechen ohne Kontur laufen ueber die Kachelkante weiter, wenn dort nichts bekannt ist"
    g=bytearray(g)
    for i in range(8):
        for p,d in((8*24+8+i,-24),(15*24+8+i,24),((8+i)*24+8,-1),((8+i)*24+15,1)):
            if g[p] and not dk[g[p]] and not g[p+d]: g[p+d]=g[p+2*d]=g[p]
    return bytes(g)
def bereinigt(g,ro):
    "Umfeld aus fremden Farbreihen zaehlt nur als 'Figur geht weiter': es bekommt die Farbe des naechsten eigenen Punkts"
    g=bytearray(g); r=ro&0xf0
    for y in range(24):
        for x in range(24):
            c=g[y*24+x]
            if c and c&0xf0!=r: g[y*24+x]=g[min(15,max(8,y))*24+min(15,max(8,x))]
    return bytes(g)
def rechne(a):
    b,ctx=a; e=I.get(b)
    if ctx: g,ro,rgb=ctx; g=bereinigt(g,ro); rgb+=bytes(384); eig=bytes(i-ro if ro<i<ro+(8 if e['key_hoch'] else 16) else 0 for i in range(256)); dk=bytes(1 if i%16 and i<128 and hell(rgb[i*3:i*3+3])<62 else 0 for i in range(256))
    else:
        P=D.palette(e) or vorschau.ERSATZ; ed=bytes(1 if c and hell(P[c])<62 else 0 for c in range(16)); e['_dunkel']=ed; u=D.umfeld(e); g=bytearray(576)
        for y in range(16): g[(y+4)*24+4:(y+4)*24+20]=bytes(u[y*16:y*16+16])
        g=bytes(g); rgb=bytes(z for c in P[:16] for z in c)+bytes(720); eig=bytes(range(16))+bytes(240); dk=ed+bytes(240)
        if not any(c and not ed[c] for c in b): return b,None
    g=weiter(g,dk); o=ctypes.create_string_buffer(5120); probe.L.fein(g,rgb,eig,dk,ctypes.byref(probe.P),o); r=o.raw; T=[tuple(r[i:i+5]) for i in range(0,5120,5)]
    # leere Punkte: am Kachelrand nur, was an einen eigenen Punkt anschliesst, und nur in Farben der Kachel
    da={c&7 if e['key_hoch'] else c for c in b if c}
    for y in range(8):
        for x in range(8):
            if b[y*8+x]: continue
            nah=[(u,v) for v in range(max(0,y-1),min(8,y+2)) for u in range(max(0,x-1),min(8,x+2)) if b[v*8+u]]
            for v in range(4):
                for u in range(4):
                    X,Y=x*4+u,y*4+v; t=T[Y*32+X]
                    if not t[4]: continue
                    d=min((max(p*4-X,0,X-p*4-3)**2+max(q*4-Y,0,Y-q*4-3)**2 for p,q in nah),default=99)
                    if d>8 or t[0] not in da or (X in(0,31) or Y in(0,31)) and (d>2 or t[4]<160 or T[min(30,max(1,Y))*32+min(30,max(1,X))][4]<90): T[Y*32+X]=(0,0,0,0,0)
    # sparsam: Stufen, die man nicht sieht, fallen weg
    def spar(t):
        A,B,m,s_,al=t; al=0 if al<14 else 255 if al>241 else min(255,(al+8)//17*17)
        if not al: return (0,0,0,0,0)
        m=(m+8)//16*16; s_=(s_+3)//6*6
        if A==B or m<=0: m=0; B=A
        elif m>=255: m=0; A=B
        return (A,B,min(m,255),min(s_,255),al)
    T=[spar(t) for t in T]
    return b,T
if __name__=='__main__':
    with Pool(6) as p:
        Z=collections.defaultdict(collections.Counter)
        for d in p.imap_unordered(sammle,sys.argv[2:]):
            for k,v in d.items():
                for c,n in v: Z[k][c]+=n
        def dunkel(e):
            P=D.palette(e); return {c for c in e['px'] if c and (hell(P[c])<62 if P and P[c] else c in(5,13))}
        # Effekte (Feuer, Funken, Eis, Boeden) haben keine Kontur; ihr ganzer 16er-Block bleibt, wie er ist
        flach=set()
        for n_,(w_,h_,T_) in ((n_,v_[:3]) for n_,v_ in D.BOEGEN.items() if n_!='link'):
            for t_,k_ in enumerate(T_):
                e_=I.get(k_)
                if not e_ or not any(k_) or dunkel(e_): continue
                x_,y_=t_%w_//2*2,t_//w_//2*2
                for q_ in range(4):
                    u_=(y_+q_//2)*w_+x_+q_%2
                    if u_<len(T_): flach.add((n_,T_[u_]))
        GEMEIN={'spr%03d'%i for i in range(12)}|{'spr090','spr091','spr092','spr093','spr094','spr095','spr096'}
        behalten={b for n_,b in flach if n_ in GEMEIN or b not in Z}
        # Ziffern und Bumerang waren vorher schaerfer
        for n_,X_ in (('spr000',(6,7)),('spr001',(8,9,10)),('spr005',range(8,16))): behalten|={D.BOEGEN[n_][2][y_*16+x_] for y_ in (2,3) for x_ in X_}
        L=[]; FL={'spr097','spr098','spr099'}
        for b,e in I.items():
            if e['key'] in LINK or e['bogen'] in FL or e['bogen']=='link' or b in behalten: continue
            L.append((b,wahl(Z[b]) if b in Z else None))
        N=dict(G); n=0
        for b,T in p.imap_unordered(rechne,L,32):
            if T and any(t[4] for t in T): N.update({k:v for k,v in eintraege(I[b],T).items() if k in G and k not in LINK}); n+=1
    print('Effekte unveraendert',len(behalten)); print('Formen',len(I),'gerechnet',n,'mit ganzer Figur',sum(b in Z for b,_ in L),'unbekannt im Bestand',sum(k not in I for k in Z)); print('geaendert',sum(N[k]!=G[k] for k in G),'von',len(G),'Fehler',pruefe(N)); d=mische.p.pack(N); assert mische.lies(d)==N; open(sys.argv[1],'wb').write(d); print(len(d),'Byte')
