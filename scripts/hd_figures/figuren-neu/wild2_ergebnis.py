"""Kontaktblatt aller Figuren wild2 (Spielposen, sonst Bogenbloecke)"""
import os,sys; os.environ['FORMEN']='aus/wild2.shapes.bin'
sys.argv=['x','/dev/null','aus/wild2.shapes.bin','1','1600']
import wild2_blatt as w,teile,bild
X=[]
def pose(t,n,mit=None):
    da=set(); i=0
    for k,(r,m) in sorted(teile.posen([t]).items(),key=lambda e:-e[1][1]):
        c=tuple(x for x in k[1:] if x[3]!='spr001'); b={x[3] for x in c}
        if c in da or (mit and b!={mit}): continue
        da.add(c); X.append(bild.malen(r)); i+=1
        if i>=n: return
def b(*a):
    for q in a: X.append(w.block(q,1))
pose(0x12,12); b('023.2.0.2.2','023.8.2.2.2'); pose(0xe,2,'spr023'); pose(8,9,'spr024'); pose(0xc0,5,'spr024'); b('024.4.2.2.2','024.6.2.2.2')
pose(0xa8,4); b('027.0.2.2.2m0','027.2.2.2.2m0','027.4.0.2.2','027.6.0.2.2'); pose(0xaa,8); pose(0xc7,2); pose(0xca,3); b('039.8.2.2.2','039.12.0.2.2','039.6.2.2.2','039.8.0.3.2'); pose(0x5f,1)
pose(0x4e,4); pose(0x61,9); b('044.4.0.2.3m1','044.6.0.2.3m1','044.14.0.2.2','044.12.2.2.2','044.14.2.2.2')
pose(0x71,14,'spr047'); pose(0x63,5); b('047.10.0.2.2','047.12.0.2.2','047.14.0.2.2','047.14.2.2.2','047.4.2.2.2','047.0.0.2.2','047.0.2.2.2','054.5.0.2.2','054.1.2.2.2','054.3.2.2.2','054.5.2.2.2')
X.sort(key=lambda x:x[1]>200)
G=(118,150,92); BR=1600; x=y=hh=0; P=[]
for q in X:
    if x+q[0]+12>BR: x=0; y+=hh; hh=0
    P.append((x+6,y+6,q)); x+=q[0]+12; hh=max(hh,q[1]+12)
H=y+hh; O=[G]*(BR*H)
for x,y,(a,h,B) in P:
    for v in range(h): O[(y+v)*BR+x:(y+v)*BR+x+a]=B[v*a:v*a+a]
bild.png('aus/wild2/ergebnis.png',BR,H,O)
