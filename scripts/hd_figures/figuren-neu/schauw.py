import sys; from schau import *
o,aus=sys.argv[1:3]; Z=3; L=[('K0','V0a','V0b',-28),('K0','V1a','V1b',-28),('K0','V2a','V2b',-28),('K2','H0a','H0b',-32),('K2','H1a','H1b',-32),('K2','H2a','H2b',-32),('K1','S0',None,-36),('K1','S1',None,-36),('K1','S2',None,-36)]
W=len(L)*104*Z; H=116*Z; O=[(118,150,92)]*(W*H); r=lambda n:open(o+'/'+n,'rb').read()
for n,(k,a,b,d) in enumerate(L):
    x=n*104+4
    if b: leg(O,W,r(b),x+32,44,PAL['blau'],Z); D=r(a); leg(O,W,D[:0]+b''.join(D[y*320:y*320+160]+bytes(160) for y in range(64)),x,44,PAL['blau'],Z)
    else: leg(O,W,r(a),x+16,44,PAL['blau'],Z)
    leg(O,W,r(k),x+16,44+d,PAL['blau'],Z)
bild.png(aus,W,H,O)
