# Kontaktblatt aller Figuren aus aus/boss1.shapes.bin
import os; os.environ['FORMEN']='aus/boss1.shapes.bin'
import teile,bild
from boss1_roh_lib import roh
X=[]
def pose(t,ab,n=1,mit=None):
    L=[];da=set()
    for k,(r,c) in sorted(teile.posen([t]).items(),key=lambda e:-e[1][1]):
        s=tuple(x for x in k[1:] if x[3]!='spr001')
        if s in da or (mit and not any(x[3:]==mit for x in k[1:])): continue
        da.add(s);L.append(r)
    X.extend(bild.malen(r) for r in L[ab:ab+n])
pose(0x92,0);pose(0x92,0,1,('spr058',10,2));X.append(roh('helm','boss1b/K',64));pose(0x09,0,2);pose(0x53,0,2);pose(0x88,0,3);pose(0x8c,0,3);pose(0x8d,0,3);pose(0xc8,0,3);pose(0xc1,0);pose(0xc1,2,3)
for b in 'D0 D1 S0 S1 B0 B1 FX BX'.split(): X.append(roh('agah','boss1a/'+b,32))
pose(0x7a,2);pose(0x7a,8);pose(0x54,0,1,('spr049',12,0));pose(0x54,3,1,('spr049',0,0))
for i in range(5): X.append(roh('lanm','boss1d/LK%d'%i,16))
for i in range(5): X.append(roh('lanm','boss1d/LH%d'%i,16))
for i in range(3): X.append(roh('erde','boss1d/E%d'%i,16))
for i in (1,2,3): X.append(roh('moth','boss1b/S%d'%i,16))
pose(0x40,0);X+= [roh('gold','boss1c/F0',16),roh('gold','boss1c/F1',16)]
W=1800;x=y=8;h=0;P=[]
for w,H,B in X:
    if x+w+12>W: x=8;y+=h+14;h=0
    P.append((x,y,w,H,B));x+=w+16;h=max(h,H)
HH=y+h+8;O=[(118,150,92)]*(W*HH)
for x,y,w,H,B in P:
    for v in range(H): O[(y+v)*W+x:(y+v)*W+x+w]=B[v*w:v*w+w]
bild.png('aus/boss1/ergebnis.png',W,HH,O)
