"""dorf1_blatt.py aus.png shapes.bin|orig [TYP:MAX[:boegen] ...] : Kontaktblatt der Dorfpersonen"""
import sys,os
o=sys.argv[2]=='orig'
if not o: os.environ['FORMEN']=sys.argv[2]
import teile,bild
if o: bild.form=lambda p:None
L=[]; Z=2; B4={'spr074','spr075','spr079','spr080'}
for a in sys.argv[3:]:
    t,n=(a.split(':')+['4'])[:2]; da=set(); m=0
    for k,(r,_) in sorted(teile.posen([int(t,16)]).items(),key=lambda e:-e[1][1]):
        c=tuple(x for x in k[1:] if x[3]!='spr001')
        if c in da or not any(x[3] in B4 for x in c): continue
        da.add(c); L.append(bild.malen(r)); m+=1
        if m>=int(n): break
W=1720; x=y=8; h=0; P=[]
for w_,h_,b in L:
    if x+w_*Z+8>W: x=8; y+=h+12; h=0
    P.append((x,y)); x+=w_*Z+12; h=max(h,h_*Z)
H=y+h+8; O=[(118,150,92)]*(W*H)
for (x,y),(w,h,b) in zip(P,L):
    for v in range(h*Z):
        z=b[v//Z*w:v//Z*w+w]; O[(y+v)*W+x:(y+v)*W+x+w*Z]=[c for c in z for _ in range(Z)]
bild.png(sys.argv[1],W,H,O)
