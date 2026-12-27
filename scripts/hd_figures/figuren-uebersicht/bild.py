"""Setzt Datensaetze aus figurendump.c mit den HD-Formen aus shapes.bin zusammen (4-fach)."""
import struct,zlib,sys
from collections import defaultdict
P=__import__('os').path.dirname(__import__('os').path.abspath(__file__))+'/../../../'
L=open(__import__('os').environ.get('FORMEN',P+'app/src/main/assets/hd-pack/sprites/shapes.bin'),'rb').read(); _,_,nk,nt=struct.unpack_from('<4sIII',L); a=16
K={k:i for i,k in enumerate(struct.unpack_from('<%dQ'%nk,L,a))}; a+=8*nk; R=struct.unpack_from('<%dH'%nk,L,a); a+=2*nk; O=struct.unpack_from('<%dI'%(nt+1),L,a); a+=4*nt+4
def lese(f):
    D=open(f,'rb').read(); i=0; T=defaultdict(list)
    while i<len(D):
        h=struct.unpack_from('<8i',D,i); i+=32; pal=struct.unpack_from('<128H',D,i); i+=256; Q=[]
        for _ in range(h[6]): Q.append((struct.unpack_from('<4i',D,i),[D[i+16+32*j:i+48+32*j] for j in range(4)])); i+=144
        T[h[1]].append((h[2],h[3],h[4],h[5],h[7],pal,Q))
    return T
def px(t):
    o=[]
    for y in range(8):
        a,b,c,d=t[y*2],t[y*2+1],t[16+y*2],t[17+y*2]
        for x in range(7,-1,-1): o.append((a>>x&1)|(b>>x&1)<<1|(c>>x&1)<<2|(d>>x&1)<<3)
    return bytes(o)
_c={}
def form(p):
    if p not in _c:
        h=0xcbf29ce484222325
        for b in p: h=((h^b)*0x100000001b3)&0xffffffffffffffff
        i=K.get(h); v=None
        if i is not None:
            r=R[i]; q=zlib.decompressobj(-15).decompress(L[a+O[r&32767]:a+O[(r&32767)+1]]); v=(q[:1024],q[1024:2048],q[2048:3072],q[3072:4096],8 if r>>15 else 0)
        _c[p]=v
    return _c[p]
fehlt=set()
def teile(Q):
    for (x,y,fl,gr),t in Q:
        s=2 if gr else 1
        for j in range(4 if gr else 1):
            cx,cy=j&1,j>>1
            if fl&64: cx=s-1-cx
            if fl&128: cy=s-1-cy
            yield x+cx*8,(y if y<232 else y-256)+cy*8,fl,px(t[j])
def rahmen(Q):
    X=[(x,y) for x,y,fl,p in teile(Q) if any(p)]
    return (min(x for x,_ in X),min(y for _,y in X),max(x for x,_ in X)+8,max(y for _,y in X)+8) if X else None
def malen(rec,grund=(118,150,92)):
    pal,Q=rec[5],rec[6]; x0,y0,x1,y1=rahmen(Q); W,H=(x1-x0)*4,(y1-y0)*4; B=[grund]*(W*H)
    C=[((v&31)*255//31,(v>>5&31)*255//31,(v>>10&31)*255//31) for v in pal]
    for x,y,fl,p in reversed(list(teile(Q))):
        if not any(p): continue
        f=form(p); F=C[(fl>>1&7)*16:][:16]; ox,oy=(x-x0)*4,(y-y0)*4
        if f is None: fehlt.add(p)
        for v in range(32):
            for u in range(32):
                su=31-u if fl&64 else u; sv=31-v if fl&128 else v; o=(oy+v)*W+ox+u
                if f is None:
                    n=p[(sv>>2)*8+(su>>2)]
                    if n: B[o]=F[n]
                    continue
                i=sv*32+su; al=f[3][i]
                if not al: continue
                ab=f[0][i]; A=F[(ab&15)+f[4] if ab&15 else 0]; E=F[(ab>>4)+f[4] if ab>>4 else 0]; m=f[1][i]; s=f[2][i]; g=B[o]
                B[o]=tuple(int(g[c]+(min(255,(A[c]+(E[c]-A[c])*m/255)*s/128)-g[c])*al/255) for c in range(3))
    return W,H,B
def png(f,W,H,B):
    ch=lambda t,d: struct.pack('>I',len(d))+t+d+struct.pack('>I',zlib.crc32(t+d))
    open(f,'wb').write(b'\x89PNG\r\n\x1a\n'+ch(b'IHDR',struct.pack('>IIBBBBB',W,H,8,2,0,0,0))+ch(b'IDAT',zlib.compress(b''.join(b'\0'+bytes(v for p in B[y*W:y*W+W] for v in p) for y in range(H)),3))+ch(b'IEND',b''))
