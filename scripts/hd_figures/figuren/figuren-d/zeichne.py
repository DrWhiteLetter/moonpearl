"""Paket figuren-d: spr070..spr093, spr097..spr102 und 'extra'. python3 zeichne.py -> hd.bin (2 Prozesse)."""
import sys,os,ctypes,subprocess
from pathlib import Path
HIER=Path(__file__).resolve().parent; sys.path[:0]=[str(HIER.parent/'werkzeug'),str(HIER)]; sys.dont_write_bytecode=True
import vorschau
from figuren import *
import grund
TMP=Path(__import__('os').environ.get('HD_TMP','/tmp/hd_figures')+'/figuren-d')
MEINE=['spr%03d'%i for i in [*range(70,94),*range(97,103)]]+['extra']
_L=None
def lib():
    global _L
    if _L is None:
        TMP.mkdir(parents=True,exist_ok=True); so=TMP/'kern.dylib'; c=HIER/'kern.c'
        if not so.exists() or so.stat().st_mtime<c.stat().st_mtime:
            t=TMP/('kern%d.dylib'%os.getpid()); subprocess.check_call(['cc','-O3','-shared','-o',str(t),str(c)]); os.replace(t,so)
        _L=ctypes.CDLL(str(so))
    return _L
_I={e['px']:e for e in FORMEN}
def _gut(e):
    "haeufigste brauchbare Farbreihe (nicht ab- oder aufgeblendet) als 16 Farben"
    u={c for c in e['px'] if c}
    for r,p in e['pal'].items():
        P=[p[c+8] if r>7 and c<8 else p[c] for c in range(16)]; h=[hell(P[c]) for c in range(1,8)]
        if max(h)-min(h)>60: return P
def palette(e):
    "Farben zum Beurteilen von Kontur und Farbnaehe; None = unbekannt"
    P=_gut(e)
    if P or e['bogen']=='extra': return P
    T=BOEGEN[e['bogen']][2]
    for u in sorted(range(64),key=lambda u:abs(u%16-e['tx'])+4*abs(u//16-e['ty'])):
        f=_I.get(T[u]); P=f and _gut(f)
        if P: return P
def hell(p): return .3*p[0]+.59*p[1]+.11*p[2]
ORTE={}
for _n in MEINE[:-1]:
    for _t,_k in enumerate(BOEGEN[_n][2]):
        if any(_k): ORTE.setdefault(_k,[]).append((_n,_t%16,_t//16))
def _nn(b,x,y,dx,dy):
    X,Y=x+dx,y+dy; return _I[BOEGEN[b][2][Y*16+X]]['n'] if X//2==x//2 and Y//2==y//2 and any(BOEGEN[b][2][Y*16+X]) else 0
def heim(e):
    "Fundort im Bogen: kommt eine Kachel in mehreren 16er-Bloecken vor, zaehlt der, dessen Nachbarkacheln am haeufigsten zu sehen sind"
    if '_heim' not in e:
        O=ORTE.get(e['px']) or [(e['bogen'],e['tx'],e['ty'])]
        e['_heim']=max(O,key=lambda o:sum(min(e['n'],_nn(*o,*d)) for d in((1,0),(-1,0),(0,1),(0,-1))))
    return e['_heim']
def _aussen(e,s):
    _,x,y=heim(e); return e['bogen']!='extra' and (x%2==0,x%2==1,y%2==0,y%2==1)[s]
def umfeld(e):
    """16x16 Indizes, Kachel ab (4,4). Innerhalb des 16er-Blocks gilt der Bogen, wenn das Spiel ueberwiegend dasselbe zeigt; aussen der Rand aus dem Spiel.
    Wo eine Flaeche ohne Kontur an die Kachelkante stoesst und nichts bekannt ist, laeuft sie gerade weiter (keine Naht)."""
    r=e['rand']; g=[0]*256; dk=e['_dunkel']; px=e['px']
    for y in range(16):
        for x in range(16): g[y*16+x]=r[min(11,max(0,y-2))*12+min(11,max(0,x-2))]
    if e['bogen']!='extra':
        hb,hx,hy=heim(e); w,h,T=BOEGEN[hb]; X0,Y0=hx*8,hy*8; bx,by=X0&~15,Y0&~15
        def b(x,y): return T[(y>>3)*w+(x>>3)][(y&7)*8+(x&7)]
        for sx,sy in((-1,0),(1,0),(0,-1),(0,1),(-1,-1),(1,1),(1,-1),(-1,1)):
            P=[(x,y) for y in(range(8) if not sy else range(-4,0) if sy<0 else range(8,12)) for x in(range(8) if not sx else range(-4,0) if sx<0 else range(8,12)) if bx<=X0+x<bx+16 and by<=Y0+y<by+16]
            if not P: continue
            Q=[(x,y) for x,y in P if -2<=x<10 and -2<=y<10]
            if sum(b(X0+x,Y0+y)==r[(y+2)*12+x+2] for x,y in Q)*2>=len(Q) or _nn(hb,hx,hy,sx,sy)*4>=e['n']>0:
                for x,y in P: g[(y+4)*16+x+4]=b(X0+x,Y0+y)
    # Fortsetzung an unbekannten Kanten
    for s in range(4):
        for i in range(8):
            def z(d): return {0:(4-d,4+i),1:(11+d,4+i),2:(4+i,4-d),3:(4+i,11+d)}[s]
            q=lambda d:g[z(d)[1]*16+z(d)[0]]
            if dk[q(0)] and q(1) and not dk[q(1)] and _aussen(e,s):   # Kontur am Blockrand: darunterliegende Figur nicht einfaerben lassen
                for d in(1,2,3,4): x,y=z(d); g[y*16+x]=q(0)
            if (e['bogen']=='extra' or _aussen(e,s)) and q(0) and not q(1) and not q(2) and (not dk[q(0)] or q(-1)==q(0)==q(-2)):
                for d in(1,2,3,4): x,y=z(d); g[y*16+x]=q(0)
    return g
def _gk(s,R): k=[2.718281828**(-.5*i*i/s/s) for i in range(-R,R+1)]; t=sum(k); return [v/t for v in k]
K2=_gk(1.9,5)
def woelbung(e,g):
    "32x32 shade: Licht von oben links auf der weichgezeichneten Figurenmasse des ganzen Blocks"
    if e['bogen'] in FLACH or _fuell(e): return [128]*1024
    dk=e['_dunkel']; hb,hx,hy=heim(e); w,h,T=BOEGEN[hb]; R=8; n=8+2*R; X0,Y0=hx*8,hy*8; bx,by=X0&~15,Y0&~15
    def m(c): return 0. if not c else .45 if dk[c] else 1.
    H=[0.]*(n*n)
    for y in range(-R,8+R):
        for x in range(-R,8+R):
            X,Y=X0+x,Y0+y
            if -4<=x<12 and -4<=y<12: v=g[(y+4)*16+x+4]
            elif bx<=X<bx+16 and by<=Y<by+16: v=T[(Y>>3)*w+(X>>3)][(Y&7)*8+(X&7)]
            else: v=g[(min(11,max(-4,y))+4)*16+min(11,max(-4,x))+4]
            H[(y+R)*n+x+R]=m(v)
    a=5; t=[0.]*(n*n); f=[0.]*(n*n)
    for y in range(n):
        for x in range(a,n-a): t[y*n+x]=sum(K2[i]*H[y*n+x+i-a] for i in range(11))
    for y in range(a,n-a):
        for x in range(a,n-a): f[y*n+x]=sum(K2[i]*t[(y+i-a)*n+x] for i in range(11))
    s={}
    for y in range(-1,9):
        for x in range(-1,9):
            o=(y+R)*n+x+R; s[x,y]=(f[o+1]-f[o-1])*.5*.6+(f[o+n]-f[o-n])*.5*.8
    out=[]
    for y in range(32):
        for x in range(32):
            wx,wy=grund.GEW[x&3],grund.GEW[y&3]; v=sum(wx[i]*wy[j]*s[(x>>2)+i-1,(y>>2)+j-1] for j in range(3) for i in range(3))
            out.append(int(max(112,min(146,128.5+v*STAERKE))))
    return out
STAERKE=110
def _fuell(e): return all(e['px']) and len(ORTE.get(e['px'],()))>4   # Platzhalterkachel, liegt flaechig aneinander
FLACH=('extra','spr086','spr087','spr097','spr098','spr099')   # ohne Zusammenhang bzw. Schrift und Zeichentafeln: keine Woelbung
def hd(e,hand=True):
    P=palette(e); dk=bytes((1 if c and hell(P[c])<62 else 0) if P else c in(5,13) for c in range(16)); e['_dunkel']=dk
    g=umfeld(e); L=lib(); we=(ctypes.c_float*256)()
    for a in range(1,16):
        for b in range(1,16):
            d=sum(abs(P[a][i]-P[b][i]) for i in range(3)) if P else 999; we[a*16+b]=3.0 if dk[a] or dk[b] else 1.0 if d<130 else 1.3 if d<220 else 2.2
    o=ctypes.create_string_buffer(4096); L.zeichne(bytes(g),dk,we,ctypes.c_float(.56),ctypes.c_float(.88),o); o=o.raw; s=woelbung(e,g)
    T=[]; voll=_fuell(e)
    for i in range(1024):
        a,b,m,al=o[i*4:i*4+4]
        if not al: T.append((0,0,0,0,0)); continue
        q=s[i]
        if voll: al=255
        if dk[a]: q=128+(q-128)*m//255 if not dk[b] else 128   # Kontur bleibt ruhig
        elif P and hell(P[a])>225: q=max(q,120)   # Weiss nicht vergrauen
        T.append((a,b,m,q,al))
    if hand:
        import hand as H; T=H.nachziehen(e,T)
    return T
def _f(i): e=FORMEN[i]; return eintraege(e,hd(e))
if __name__=='__main__':
    from multiprocessing import Pool
    lib(); L=[i for i,e in enumerate(FORMEN) if e['bogen'] in MEINE]; D={}
    with Pool(2) as p:
        for d in p.imap_unordered(_f,L,32): D.update(d)
    # Kacheln meiner Boegen, die FORMEN einem fremden Bogen zuordnet: eigene Datei, damit z.B. Helmoberteil und -unterteil zusammenpassen
    G={}
    for k in ORTE:
        if _I[k]['bogen'] not in MEINE: G.update(eintraege(_I[k],hd(_I[k])))
    schreib(str(HIER/'geteilt.bin'),G); print('geteilt',len(G),'Fehler',pruefe(G))
    schreib(str(HIER/'hd.bin'),D); print(len(L),'Formen',len(D),'Eintraege, Fehler',pruefe(D))
