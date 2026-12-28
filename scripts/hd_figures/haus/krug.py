"""krug.py BIBLIOTHEK.bin : der stehende Krug ist derselbe wie der getragene (Figur G1 aus ../figuren-neu/fallenb.cpp) auf der Platte, die nach dem Hochheben liegen bleibt.
krug.py --figur : macht die Figur spiegelgleich (die rechte Haelfte des stehenden Krugs ist im Spiel die gespiegelte linke); danach ../figuren-neu/zusammen.sh.
krug.py --haus : derselbe Krug fuer Links Haus (tiles/indoor/in_pot.png)"""
import sys,ctypes
from haus import *
G0,G1=(H.parent/'figuren-neu/aus/fallenb'/n for n in('G0','G1'))   # Totenkopfkrug der Dunkelwelt, Krug
PG=[(0,0,0),(49,49,49),(90,90,90),(172,123,82),(213,172,49),(123,74,74),(238,238,238),(164,164,164)]  # Farbreihe des getragenen Krugs
RAUM={1:1,2:2,3:7,4:6,5:5,6:4,7:3}  # dieselben Farben in der Farbreihe 3 der Raeume
LIB.fitn.argtypes=[ctypes.c_char_p,ctypes.c_int,ctypes.POINTER(ctypes.c_float),ctypes.c_int,ctypes.c_char_p]
PAL=(ctypes.c_float*48)(*[v for i in range(16) for v in (PG[i] if i<8 else (0,0,0))])
def gew(a,b,mix,shade,f=1.):
    "Texel -> Gewichte der Farben; mix = Anteil von b"
    g=[0.]*17; s=shade/128*f; g[a]+=s*(1-mix/255); g[b]+=s*mix/255; return g
def fit(G):
    q=struct.pack(f'<{17*len(G)}f',*[v for g in G for v in g]); o=ctypes.create_string_buffer(4*len(G)); LIB.fitn(q,len(G),PAL,1,o); return o.raw
def figur(p,links=0):
    d=p.read_bytes(); N=bytearray(); G=[]; C=[]
    for y in range(64):
        for x in range(64):
            g=[0.]*17; c=0
            for X in ((min(x,63-x),)*2 if links else (x,63-x)):
                t=d[(y*64+X)*5:][:5]
                if t[4]: g=[p+q*t[4] for p,q in zip(g,gew(*t[:4]))]; c+=t[4]
            G.append([v/max(c,1) for v in g]); C.append(c//2)
    o=fit(G)
    for i,c in enumerate(C): N+=bytes((o[i*4]&15,o[i*4]>>4,o[i*4+1],o[i*4+2],c)) if c else bytes(5)
    return bytes(N)
def setze(D,p,raum,oben,unten):
    d=p.read_bytes(); r=RAEUME[raum]; INV={v:k for k,v in RAUM.items()}
    def karte(n):
        c,f=kanon(r.kachel(n)); return fnv(c),[(31-y if f&2 else y)*32+(31-x if f&1 else x) for y in range(32) for x in range(32)]
    cov=lambda x,y: d[(y*64+x)*5+4]/255 if 0<=x<64 and 0<=y<64 else 0
    for k,(krug,platte) in enumerate(((oben,0x10e),(unten,0x11e))):
        a,A=karte(krug); b,B=karte(platte); P=D[b]; G=[]
        for y in range(32):
            for x in range(32):
                p=P[B[y*32+x]*4:][:4]; t=d[((y+k*32)*64+x)*5:][:5]; al=t[4]/255
                s=sum(cov(x+i,y+k*32-j) for i in range(-4,5,2) for j in (2,4,6,8))/20  # weicher Schatten vor dem Fuss
                g=gew(INV[p[0]&15],INV[p[0]>>4],p[1],p[2],(1-.42*s)*(1-al)); G.append([u+al*v for u,v in zip(g,gew(*t[:4]))] if al else g)
        o=fit(G); e=bytearray(4096)
        for i,z in enumerate(A): e[z*4:z*4+4]=bytes((RAUM[o[i*4]&15]|RAUM[o[i*4]>>4]<<4,o[i*4+1],o[i*4+2],255))
        assert a in D; D[a]=bytes(e)
def links_haus():
    "Links Haus hat eigene Bilder: derselbe Krug auf der dortigen Platte"
    import subprocess; O=H.parents[2]/'app/src/main/assets/hd-pack/tiles/indoor'; ff=lambda *a,**k:subprocess.run(['ffmpeg','-v','error','-y',*a],check=True,capture_output=True,**k).stdout
    g=ff('-i',str(O/'in_pot_pedestal.png'),'-f','rawvideo','-pix_fmt','rgba','-'); d=G1.read_bytes(); cov=lambda x,y:d[(y*64+x)*5+4]/255 if 0<=x<64 and 0<=y<64 else 0; o=bytearray()
    for y in range(64):
        for x in range(64):
            i=y*64+x; a,b,m,h,c=d[i*5:i*5+5]; s=1-.42*sum(cov(x+k,y-j) for k in range(-4,5,2) for j in (2,4,6,8))/20; q=[(PG[a][z]*(1-m/255)+PG[b][z]*m/255)*h/128 for z in range(3)] if c else (0,0,0)
            o+=bytes(min(255,round(g[i*4+z]*s*(1-c/255)+q[z]*c/255)) for z in range(3))+b'\xff'
    ff('-f','rawvideo','-pix_fmt','rgba','-s','64x64','-i','-',str(O/'in_pot.png'),input=bytes(o))
if __name__=='__main__':
    if sys.argv[1]=='--haus': links_haus(); sys.exit()
    if sys.argv[1]=='--figur': G1.write_bytes(figur(G1)); G0.write_bytes(figur(G0,1)); sys.exit()
    D=mische.lies(open(sys.argv[1],'rb').read()); setze(D,G1,0x80,0x128,0x138); setze(D,G0,0x4a,0x101,0x11c); d=mische.p.pack(D); assert mische.lies(d)==D; open(sys.argv[1],'wb').write(d); print('Krug gesetzt,',len(d),'Byte')
