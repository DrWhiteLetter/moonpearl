"""probe.py aus.png wahl.pkl typ:n ... : oben bisherige Fassung, unten die feine"""
import sys,os,ctypes,subprocess,pickle,functools
sys.path.insert(0,'../figuren-uebersicht'); import bild
so='/tmp/fein%d.dylib'%os.getuid(); subprocess.check_call(['cc','-O3','-shared','-o',so,'fein.c','../figuren-glatt/kern.c']); L=ctypes.CDLL(so)
class Par(ctypes.Structure): _fields_=[(k,ctypes.c_float) for k in 'kern fade aussen linie licht glatt farbe'.split()]
P=Par(*[float(x) for x in os.environ.get('PAR','.5 1.7 1.1 24 1.1 2.9 100').split()])
def fein(rec):
    "liefert je Kachel (Schluessel: Teilnummer) die Texel"
    pal,Q=rec[5],rec[6]; C=[((v&31)*255//31,(v>>5&31)*255//31,(v>>10&31)*255//31) for v in pal]; TE=list(bild.teile(Q)); K={}
    hell=lambda c:.3*c[0]+.59*c[1]+.11*c[2]
    voll=[any(p) and any(hell(C[(fl>>1&7)*16+v])>=62 for v in p if v) for x,y,fl,p in TE]
    for (x,y,fl,p),v in reversed(list(zip(TE,voll))):
        if not v: continue
        for j in range(8):
            for i in range(8):
                c=p[(7-j if fl&128 else j)*8+(7-i if fl&64 else i)]
                if c: K[x+i,y+j]=(fl>>1&7)*16+c
    r=[]
    for (x,y,fl,p),v in zip(TE,voll):
        if not v: r.append(None); continue
        ro=(fl>>1&7)*16; g=bytearray(576)
        for j in range(24):
            for i in range(24):
                u,w=(23-i if fl&64 else i),(23-j if fl&128 else j)
                g[j*24+i]=(ro+p[(j-8)*8+i-8] if p[(j-8)*8+i-8] else 0) if 8<=i<16 and 8<=j<16 else K.get((x+u-8,y+w-8),0)
        rgb=bytes(z for c in C for z in c)+bytes(384); eig=bytes(i-ro if ro<i<ro+16 else 0 for i in range(256)); dk=bytes(1 if i%16 and i<128 and hell(C[i])<62 else 0 for i in range(256))
        o=ctypes.create_string_buffer(5120); L.fein(bytes(g),rgb,eig,dk,ctypes.byref(P),o); r.append(o.raw)
    return r
def malen(rec,F,grund=(118,150,92)):
    pal,Q=rec[5],rec[6]; x0,y0,x1,y1=bild.rahmen(Q); W,H=(x1-x0)*4,(y1-y0)*4; B=[grund]*(W*H); C=[((v&31)*255//31,(v>>5&31)*255//31,(v>>10&31)*255//31) for v in pal]
    for (x,y,fl,p),o in reversed(list(zip(bild.teile(Q),F))):
        if not any(p): continue
        G=C[(fl>>1&7)*16:][:16]; f=bild.form(p) if o is None else None
        for v in range(32):
            for u in range(32):
                i=(31-v if fl&128 else v)*32+(31-u if fl&64 else u)
                if o: a,b,m,s,al=o[i*5:i*5+5]
                elif f: a,b,m,s,al=f[0][i]&15,f[0][i]>>4,f[1][i],f[2][i],f[3][i]
                else: a=b=p[(i//32>>2)*8+(i%32>>2)];m=0;s=128;al=255 if a else 0
                if not al: continue
                q=(y-y0)*4+v; k=q*W+(x-x0)*4+u; A,E,g=G[a],G[b],B[k]; B[k]=tuple(int(g[c]+(min(255,(A[c]+(E[c]-A[c])*m/255)*s/128)-g[c])*al/255) for c in range(3))
    return W,H,B
if __name__=='__main__':
    A={}; 
    for d in 'pqnmhk':
        f=os.environ['FZ']+'/'+d+'/wahl.pkl'
        if os.path.exists(f): A[d]=pickle.load(open(f,'rb'))
    X=[]
    for a in sys.argv[2:]: d=a[0]; t,n=a[1:].split('_'); r=A[d][int(t,16),int(n,16)]; X.append((bild.malen(r),malen(r,fein(r))))
    Z=2; W=sum(o[0]*Z+24 for o,_ in X); h=max(o[1] for o,_ in X)*Z; H=2*h+36; O=[(118,150,92)]*(W*H); px=12
    for o,n in X:
        for z,(w,hh,B) in enumerate((o,n)):
            for y in range(hh*Z):
                for x in range(w*Z): O[(12+z*(h+12)+h-hh*Z+y)*W+px+x]=B[y//Z*w+x//Z]
        px+=o[0]*Z+24
    bild.png(sys.argv[1],W,H,O)
