"""Grundzeichner fuer Figuren: hd(e) -> 1024 Tupel (A,B,mix,shade,deckung). Glatte Konturen, weicher Umriss."""
def _k(t):
    t=abs(t); return .75-t*t if t<.5 else (.5*(1.5-t)**2 if t<1.5 else 0)
GEW=[[_k((i+.5)/4-.5-d) for d in(-1,0,1)] for i in range(4)]
def staerke(g):
    s=[1.0]*144
    for y in range(12):
        for x in range(12):
            c=g[y*12+x]; n=m=0
            for j in(-1,0,1):
                for i in(-1,0,1):
                    if (i or j) and 0<=x+i<12 and 0<=y+j<12: m+=1; n+=g[(y+j)*12+x+i]==c
            s[y*12+x]=(1.35 if n<=2*m/8 else 1.15 if n<=3*m/8 else 1.0) if c else 1.0
    return s
def hd(e):
    g=e['rand']; s=staerke(g); out=[]
    for y in range(32):
        for x in range(32):
            px,py=x>>2,y>>2; gx,gy=GEW[x&3],GEW[y&3]; W={}; leer=0
            for j in range(3):
                for i in range(3):
                    p=(py+1+j)*12+px+1+i; w=gx[i]*gy[j]*s[p]
                    if g[p]: W[g[p]]=W.get(g[p],0)+w
                    else: leer+=w
            voll=sum(W.values()); d=max(0,min(1,.5+(voll-leer)*1.6)); al=int(d*255)
            if al<4 or not W: out.append((0,0,0,0,0)); continue
            L=sorted(((w,c) for c,w in W.items()),reverse=True); a=L[0]; b=L[1] if len(L)>1 else (0,a[1])
            out.append((a[1],b[1],int(max(0,.5-(a[0]-b[0])*2.2)*255),128,al))
    return out
