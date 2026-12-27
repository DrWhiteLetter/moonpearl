"""bogen(name,datei,holen=None,farben=None): Bogen als Bild, oben Original, unten HD (holen(e)->1024 Tupel; ohne: Grundzeichner). Karierter Grund zeigt den Umriss.
Aufruf: python3 vorschau.py spr070 aus.png [zeile0 zeile1]"""
import sys,os,struct,zlib
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from figuren import *; import grund
def png(f,w,h,B):
    ch=lambda t,d: struct.pack('>I',len(d))+t+d+struct.pack('>I',zlib.crc32(t+d)&0xffffffff)
    open(f,'wb').write(b'\x89PNG\r\n\x1a\n'+ch(b'IHDR',struct.pack('>IIBBBBB',w,h,8,2,0,0,0))+ch(b'IDAT',zlib.compress(b''.join(b'\0'+bytes(B[y*w*3:y*w*3+w*3]) for y in range(h)),2))+ch(b'IEND',b''))
ERSATZ=[(0,0,0),(248,248,248),(240,200,80),(200,70,60),(60,60,80),(100,140,200),(60,110,60),(40,32,40)]+[(0,0,0)]+[(248,248,248),(240,216,64),(184,104,32),(240,160,104),(40,40,40),(248,120,0),(192,24,32)]
def tafel(e):
    "16 Farben fuer die Indizes dieser Form (haeufigste Palette im Spiel) oder None"
    if not e['pal']: return None
    r,p=next(iter(e['pal'].items())); return [p[c+8] if r>7 and c<8 else p[c] for c in range(16)]
_I={e['px']:e for e in FORMEN}
def zeichne(T,w,h,holen,pal=None,original=False):
    W,H=w*32,h*32; B=bytearray(W*H*3)
    for t,k in enumerate(T):
        ox,oy=t%w*32,t//w*32; e=_I.get(k); D=None if original or not e else (holen or grund.hd)(e)
        if e:
            P=pal or tafel(e)
            if not P:
                for u in sorted(range(len(T)),key=lambda u:abs(u%w-t%w)+4*abs(u//w-t//w)):
                    f=_I.get(T[u]); P=f and tafel(f)
                    if P: break
            P=P or ERSATZ
        for y in range(32):
            for x in range(32):
                g=(92,104,92) if (x>>3^y>>3)&1 else (112,124,112); o=((oy+y)*W+ox+x)*3; c=g
                if e:
                    if D is None:
                        v=k[(y>>2)*8+(x>>2)]
                        if v: c=P[v]
                    else:
                        a,b,m,s,al=D[y*32+x]
                        if al: A=P[a];C=P[b]; c=tuple(min(255,int(g[i]+(min(255,(A[i]+(C[i]-A[i])*m/255)*s/128)-g[i])*al/255)) for i in range(3))
                B[o:o+3]=bytes(c)
    return W,H,B
def bogen(name,datei,holen=None,pal=None,z0=0,z1=None):
    w,h,T=BOEGEN[name]; z1=z1 or h; T=T[z0*w:z1*w]; h=z1-z0
    W,H,A=zeichne(T,w,h,holen,pal,True); _,_,B=zeichne(T,w,h,holen,pal); png(datei,W,H*2,A+B)
if __name__=='__main__': a=sys.argv; bogen(a[1],a[2],z0=int(a[3]) if len(a)>3 else 0,z1=int(a[4]) if len(a)>4 else None)
