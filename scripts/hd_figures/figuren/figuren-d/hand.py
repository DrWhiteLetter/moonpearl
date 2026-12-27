"""Von Hand nachgezogene Gesichter. Einheit: Originalpixel im 16x16-Block (Bogen, tx, ty).
('e',cx,cy,rx,ry,farbe) Ellipse, ('p',[(x,y)..],farbe) konvexes Vieleck (Uhrzeigersinn). Spaetere liegen oben."""
from figuren import BOEGEN
def paar(xl,xr,y0,y1,weiss=True,dunkel=5,w=1.5,aussen=True):
    "zwei Augen von vorn: xl/xr = Mitte der Pupillen, y0..y1 Hoehe des Weiss, Pupille fuellt den unteren Teil"
    L=[]
    if weiss:
        d=.5 if aussen else 0; L+=[('e',xl-d-.1,(y0+y1)/2,w/2+.05,(y1-y0)/2,1),('e',xr+d+.1,(y0+y1)/2,w/2+.05,(y1-y0)/2,1)]
    h=2.1; return L+[('e',x,y1-h/2,.55,h/2,dunkel) for x in(xl,xr)]
HAND={
 ('spr073',0,0):[('p',[(4.9,10.0),(5.7,10.3),(7.0,11.3),(6.9,12.0),(5.1,12.0)],1),('p',[(11.1,10.0),(10.9,12.0),(9.1,12.0),(9.0,11.3),(10.3,10.3)],1)],
 ('spr074',4,0):paar(6.5,9.5,9,11.05,False),
 ('spr101',0,2):paar(6.5,9.5,9,11.05,False),
 ('spr101',0,0):[('e',7.6,11.4,.75,.6,4)]+paar(6.5,9.5,11,13.05,False),
 ('spr101',4,0):[('e',5.5,12,.52,1.05,5)],
 ('spr100',0,0):paar(6.5,9.5,9.95,12.4)+[('e',8,11.7,.75,1.3,4)],
 ('spr085',8,2):paar(6.5,9.5,9.95,12.4)+[('e',8,11.7,.75,1.3,4)],
 ('spr100',4,0):[('e',5.15,11.2,.8,.95,1),('e',4.6,12.0,.55,1.0,5)],
 ('spr075',0,0):[('e',6.5,11,.6,1.0,1),('e',9.5,11,.6,1.0,1)],
}
_Z={}
for (b,x,y),L in HAND.items():
    for j in(0,1):
        for i in(0,1):
            k=BOEGEN[b][2][(y+j)*16+x+i]
            if any(k): _Z.setdefault(k,(i*8,j*8,L))
def _deck(p,x,y):
    if p[0]=='e':
        _,cx,cy,rx,ry,_c=p; u,v=(x-cx)/rx,(y-cy)/ry; r=(u*u+v*v)**.5
        if r>3: return 0
        g=((u/rx)**2+(v/ry)**2)**.5/max(r,1e-6) if r else 1/min(rx,ry); d=(1-r)/max(g,1e-6)
    else:
        P=p[1]; d=9
        for i in range(len(P)):
            (ax,ay),(bx,by)=P[i-1],P[i]; l=((bx-ax)**2+(by-ay)**2)**.5; d=min(d,((bx-ax)*(y-ay)-(by-ay)*(x-ax))/l)
    return max(0,min(1,.5+d*3.2))
def nachziehen(e,T):
    z=_Z.get(e['px'])
    if not z: return T
    ox,oy,L=z; T=list(T)
    for p in L:
        c=p[-1]
        for i in range(1024):
            k=_deck(p,ox+(i%32+.5)/4,oy+(i//32+.5)/4); a,b,m,s,al=T[i]
            if k<.02 or al<255: continue
            if k>=.5 and a==c: T[i]=(a,b,min(m,int((1-k)*255)),s,al)
            elif k>=.5: T[i]=(c,a if a!=c else b,int((1-k)*255),128,al)
            elif a!=c: T[i]=(a,c,int(k*255),s,al)
    return T
