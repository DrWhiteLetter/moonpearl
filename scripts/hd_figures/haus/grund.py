"""grund.py PACK.bin [RAUM ...] : zaehlt je Raum die verschiedenen durchscheinenden Boeden (Spiel kann hoechstens 15 je Bild), schlechtester 48x28-Ausschnitt"""
from schau import *
def zaehle(rr,D):
    r=RAEUME[rr]; W={}
    for l,L in((1,r.bg1),(2,r.bg2)):
        for ty in range(64):
            for tx in range(64):
                k=key(r,L[ty*64+tx])
                if not k or not glas(D,k): continue
                u=boden(r,L,D,tx,ty)
                if u is not None: W[l,tx,ty]=(key(r,u),kanon(r.kachel(u&1023))[1]^(u>>14&3))
    b=(0,)
    for y0 in range(0,37,4):
        for x0 in range(0,17,4):
            n=len({v for (l,x,y),v in W.items() if x0<=x<x0+48 and y0<=y<y0+28}); b=max(b,(n,x0,y0))
    return b,len(set(W.values()))
if __name__=='__main__':
    D=mische.lies(open(sys.argv[1],'rb').read()); Q=[int(a,16) for a in sys.argv[2:]] or sorted(RAEUME)
    for q in Q:
        b,g=zaehle(q,D)
        if b[0]>12 or sys.argv[2:]: print(f'{q:x}',b,g,flush=True)
