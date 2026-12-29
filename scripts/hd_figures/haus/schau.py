"""schau.py AUS.png PACK.bin|orig RAUM(hex) x0 y0 x1 y1 : Raumausschnitt wie im Spiel, mit durchscheinendem Boden"""
import sys; from haus import *; from vorschau import png
def art(D,k):
    v=D.get(k); n=0
    while v and n<6 and v[n*4+3]==254: n+=1
    return n
_G={}
def glas(D,k):
    if k not in _G: _G[k]=any(128<c<254 for c in D[k][3::4]) if k in D else False
    return _G[k]
def gerade(r,D,w,tx,ty,rand):
    frei=[1]*4
    for n in range(1,17):
        for s,(dx,dy) in enumerate(((1,0),(-1,0),(0,1),(0,-1))):
            if not frei[s]: continue
            u=w(tx+dx*n,ty+dy*n); a=art(D,key(r,u)) if u is not None else 0
            if u is None or a==4 or not(a or glas(D,key(r,u))): frei[s]=a==4 and rand
            elif n%2==0 and (a==1 or a==5 and not rand): return u
    return None
def boden(r,L,D,tx,ty):
    u=_boden(r,L,D,tx,ty)
    return u if u is not None else _boden(r,r.bg2 if L is r.bg1 else r.bg1,D,tx,ty)
def _boden(r,L,D,tx,ty):
    rand=art(D,key(r,L[ty*64+tx]))==4
    "wie HdRoom_FindGround in hd_tile_layer.c"
    w=lambda x,y: L[y*64+x] if 0<=x<64 and 0<=y<64 else None
    if 253 in D.get(key(r,L[ty*64+tx]),b"")[3::4]:  # steht vor Mauer oder Leiste, siehe FindWall
        m=lambda u,t: u is not None and key(r,u) in D and D[key(r,u)][t*4+3]==254
        for dx,dy,t in((1,0,513),(-1,0,513),(0,1,514),(0,-1,514)):
            for n in range(1,9):
                u=w(tx+dx*n,ty+dy*n)
                if u is None: break
                if glas(D,key(r,u)): continue
                if m(u,t): v=w(tx+dx*(n+1),ty+dy*(n+1)); return v if n&1 and m(v,t) else u
                break
    for ri,(dx,dy) in ((2,(1,0)),(3,(0,1))):
        for n in range(1,32):
            for s in (1,-1):
                x,y=tx+dx*n*s,ty+dy*n*s; pass
                if n==1: offen[s]=True
                if not offen[s]: continue
                u=w(x,y); a=art(D,key(r,u)) if u is not None else 9
                if a==ri: return u
                if a in(1,5,9) or (a==4 and not rand): offen[s]=False
            if not(offen[1] or offen[-1]): break
    for dy in (0,2,-2):
        u=w(tx,ty+dy)
        if dy and not(u is not None and glas(D,key(r,u))): continue
        if dy and not rand and art(D,key(r,u))==4: continue
        u=gerade(r,D,w,tx,ty+dy,rand)
        if u is not None: return u
    for n in range(2,17,2):
        u=w(tx,ty+n)
        if u is not None and art(D,key(r,u))==1: return u
    for g in (1,5,6):
      for n in range(1,9):
        for i in range(n+1):
            for sx in (1,-1):
                for sy in (1,-1):
                    u=w(tx+2*i*sx,ty+2*(n-i)*sy)
                    if u is not None and art(D,key(r,u)) ==g and not(rand and g>1): return u
    return None
offen={}
_K={}
def key(r,u):
    k=(id(r),u&1023)
    if k not in _K: _K[k]=fnv(kanon(r.kachel(u&1023))[0]) if any(r.kachel(u&1023)) else 0
    return _K[k]
def farben(r,D,u):
    c,f=kanon(r.kachel(u&1023)); f^=u>>14&3; T=D[fnv(c)]; p=u>>10&7; P=[r.farbe(p,i) for i in range(16)]; o=[]
    for y in range(32):
        for x in range(32):
            i=((31-y if f&2 else y)*32+(31-x if f&1 else x))*4; a=T[i+3]
            if not a: o.append(None); continue
            A,B=P[T[i]&15],P[T[i]>>4]; m=T[i+1]/255; s=T[i+2]/128; o.append((*[min(255,(A[j]+(B[j]-A[j])*m)*s) for j in range(3)],0 if a>253 else (255-a)/127))
    return o
def male(datei,pack,raum,x0,y0,x1,y1):
    r=RAEUME[raum]; D=mische.lies(open(pack,'rb').read()); w,h=(x1-x0)*32,(y1-y0)*32; B=bytearray(bytes(r.farbe(0,0))*(w*h)); C={}; F={}
    for L in(r.bg2,r.bg1):
        for ty in range(y0,y1):
            for tx in range(x0,x1):
                u=L[ty*64+tx]; k=key(r,u)
                if not k: continue
                v=D[k]; g=boden(r,L,D,tx,ty) if any(128<a<254 for a in v[3::4]) else None
                if (u,g) not in C:
                    q=F.setdefault(u&0xdfff,None) or farben(r,D,u); F[u&0xdfff]=q; z=farben(r,D,g) if g is not None else None
                    C[u,g]=[None if a is None else bytes(int(a[j]*(1-a[3])+(z[i][j] if z else a[j])*a[3]) for j in range(3)) for i,a in enumerate(q)]
                q=C[u,g]
                for y in range(32):
                    o=(((ty-y0)*32+y)*w+(tx-x0)*32)*3; R_=q[y*32:y*32+32]
                    if None in R_:
                        for x,a in enumerate(R_):
                            if a: B[o+x*3:o+x*3+3]=a
                    else: B[o:o+96]=b''.join(R_)
    png(datei,w,h,B)
if __name__=='__main__':
    a=sys.argv; male(a[1],a[2],int(a[3],16),*map(int,a[4:8]))
