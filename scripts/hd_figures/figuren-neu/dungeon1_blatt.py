"""dungeon1_blatt.py aus.png shapes.bin [orig]: Kontaktblatt aller Figuren der Gruppe, oben zusammengesetzte Spielposen"""
import sys,os
os.environ['FORMEN']=sys.argv[2]
import teile,bild
if 'orig' in sys.argv: bild.form=lambda p:None
M={'spr030','spr031','spr032','spr034','spr036','spr037'}; X=[]
for t,n in ((0x26,2),(0x18,3),(0x13,4),(0xa7,8),(0x85,5),(0x7c,1),(0x23,3),(0x24,3),(0x91,7),(0x8f,4),(0x9d,2),(0x81,3),(0x94,8),(0x9a,10),(0x6f,3),(0x6d,8),(0x20,8),(0x9b,3)):
    da=set(); L=[]
    for k,(r,c) in sorted(teile.posen([t]).items(),key=lambda e:-e[1][1]):
        o=tuple(x for x in k[1:] if x[3]!='spr001')
        if not o or o in da or not all(x[3] in M for x in o): continue
        b=bild.rahmen(r[6])
        if b[3]-b[1]>44: continue
        da.add(o); L.append(bild.malen(r))
    X+=L[:n]
Z=2; W=1680; O=[]; z=[]; b=8
def zeile(z):
    H=max(x[1] for x in z)*Z+16; R=[(118,150,92)]*(W*H); u=8
    for w,h,B in z:
        for y in range(h*Z):
            for x in range(w*Z): R[(H-8-h*Z+y)*W+u+x]=B[y//Z*w+x//Z]
        u+=w*Z+16
    return R
for x in X:
    if b+x[0]*Z+16>W: O+=zeile(z); z=[]; b=8
    z.append(x); b+=x[0]*Z+16
O+=zeile(z); bild.png(sys.argv[1],W,len(O)//W,O)
