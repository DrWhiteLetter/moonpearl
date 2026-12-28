"""haus.py: setzt gemalte Bilder in die Raumbibliothek ein.
Aufruf: haus.py ZIEL.bin QUELLE.bin plan_a [plan_b ...]   (erste Nennung einer Kachel gewinnt)
Plan: PLAN = [(Bild, Raum, Ebene 1|2, x, y)] mit x,y = Lage der linken oberen Kachel im Raum (Raum = (Raum,Phase) fuer animierte Kacheln, Ebene = Liste von Wortreihen fuer Kacheln, die kein Raum gesetzt hat); dazu optional AUS = {(Bild,tx,ty)} auslassen, BODEN = {Bild:Art}: 1 Boden, 2 Randleiste laengs x, 3 Randleiste laengs y (scheinen unter Moebeln durch), 4 Teppichrand (nie), 5 Teppichmitte und einfarbiger Filz (nicht unter dem Teppichrand, sonst nach 1); (Bild,tx,ty) als Schluessel geht auch."""
import os,sys,struct,ctypes,importlib,pathlib
H=pathlib.Path(__file__).resolve().parent; R=H.parents[2]; BAU=pathlib.Path(os.environ.get('HD_BUILD',R/'build/hd-batches'))
os.environ.setdefault('DUMP',str(BAU/'innenraeume/dump')); sys.path[:0]=[str(H),str(BAU/'innenraeume/werkzeug'),str(H.parent/'restgrafik'),str(R/'scripts')]
from raeume import lade
from formen import kanon,fnv
import mische
RAEUME=lade(); LIB=ctypes.CDLL(str(H/'aus/fitn.dylib'))
import json; FARBEN=json.load(open(H/'aus/farben.json')) if (H/'aus/farben.json').exists() else {}  # siehe farben.py
def bild(name):
    d=(H/'aus'/f'{name}.f32').read_bytes(); w,h=struct.unpack_from('<2i',d); return w,h,d[8:]
def phase(raum,n):
    "Raum mit Animationsphase n (0..2) der Kacheln 1b0..1cf"
    a=RAEUME[raum]; r=type(a).__new__(type(a)); r.__dict__.update(a.__dict__); r._k={}; r.v=a.v[:432*32]+a.anim[n*1024:n*1024+1024]+a.v[464*32:]; return r
def kacheln(plan,melde=True):
    "-> {Schluessel: 4096 Byte}, Doppelte mit abweichendem Bild werden gemeldet"
    N={}; WO={}
    for name,raum,eb,x0,y0 in plan.PLAN:
        w,h,d=bild(name); r=phase(*raum) if isinstance(raum,tuple) else RAEUME[raum]; L=r.bg1 if eb==1 else r.bg2
        if isinstance(eb,(list,tuple)): L=[0]*4096; x0=y0=0; [L.__setitem__(j*64+i,q) for j,z in enumerate(eb) for i,q in enumerate(z)]  # Worte statt Fundstelle
        for ty in range(h):
            for tx in range(w):
                if (name,tx,ty) in getattr(plan,'AUS',()): continue
                u=L[(y0+ty)*64+x0+tx]; k=r.kachel(u&1023)
                if not any(k): continue
                q=b''.join(d[((ty*32+y)*w*32+tx*32)*68:][:32*68] for y in range(32)); p=u>>10&7
                c,f=kanon(k); eig=[v for c_ in range(16) for v in r.farbe(p,c_)]; T=[eig]+[x for x in FARBEN.get(f'{fnv(c):x}',[]) if x!=eig]
                pal=(ctypes.c_float*(48*len(T)))(*[v for x in T for v in x]); o=ctypes.create_string_buffer(4096); LIB.fitn(q,1024,pal,len(T),o)
                f^=u>>14&3; e=bytearray(4096); o=o.raw
                for y in range(32):
                    for x in range(32):
                        X=31-x if f&1 else x; Y=31-y if f&2 else y
                        if c[(Y>>2)*8+(X>>2)]: e[(Y*32+X)*4:(Y*32+X)*4+4]=o[(y*32+x)*4:(y*32+x)*4+4]
                B=getattr(plan,'BODEN',{}); art=B.get((name,tx,ty),B.get(name,0))
                for i in range(art): e[i*4+3]=254
                key=fnv(c); wo=(name,tx,ty)
                if key in N:
                    a=sum(abs(N[key][i]-e[i]) for i in range(2,4096,4))/1024
                    if melde and a>6: print('verschieden',WO[key],wo,round(a))
                else: N[key]=bytes(e); WO[key]=wo
    return N,WO
if __name__=='__main__':
    ziel,quelle,*P=sys.argv[1:]; D=mische.lies(open(quelle,'rb').read()); n=len(D); G={}
    for p in P:
        N,_=kacheln(importlib.import_module(p))
        for k,v in N.items(): G.setdefault(k,v)
    fehlt=[k for k in G if k not in D]; print(len(G),'Kacheln gemalt, nicht in Bibliothek:',len(fehlt)); D.update(G); assert len(D)==n
    for z in open(H/'boeden.txt'):  # Boeden der Dungeons: nur gekennzeichnet, siehe boeden.py
        k,*a=z.split(); k=int(k,16)
        if D[k][3]==255:
            e=bytearray(D[k])
            for i in range(int(*a or [1])): e[i*4+3]=254
            D[k]=bytes(e)
    d=mische.p.pack(D); assert mische.lies(d)==D; open(ziel,'wb').write(d); print(len(d),'Byte')
