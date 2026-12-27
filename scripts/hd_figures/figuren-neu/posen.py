"""posen.py aus.png TYP[,TYP..] ANZAHL [shapes.bin] [orig] [AB]: haeufigste Spielposen gross; mit 'orig' Originalpixel statt HD; AB = erste Pose (Nummer)"""
import sys,os
a=sys.argv[1:]; orig='orig' in a; a=[x for x in a if x!='orig']; fo=[x for x in a[3:] if x.endswith('.bin')]; ab=[int(x) for x in a[3:] if x.isdigit()]
os.environ['FORMEN']=fo[0] if fo else os.environ.get('FORMEN','vorher-shapes.bin')
import teile,bild
if orig: bild.form=lambda p:None
P=teile.posen([int(x,16) for x in a[1].split(',')]); L=[]; da=set()
for k,(r,n) in sorted(P.items(),key=lambda e:-e[1][1]):
    c=tuple(x[:3]+x[3:] for x in k[1:] if x[3]!='spr001')
    if c in da: continue
    da.add(c); L.append(r)
i=ab[0] if ab else 0; print(len(L),'verschiedene Posen'); L=L[i:i+int(a[2])]; Z=2; X=[bild.malen(r) for r in L]; CW=max(x[0] for x in X)+10; CH=max(x[1] for x in X)+10; sp=min(max(1,1700//(CW*Z)),len(X)); z=(len(X)+sp-1)//sp; W=sp*CW*Z; H=z*CH*Z; O=[(118,150,92)]*(W*H)
for n,(w,h,B) in enumerate(X):
    for y in range(h*Z):
        for x in range(w*Z): O[(n//sp*CH*Z+y+8)*W+n%sp*CW*Z+x+8]=B[y//Z*w+x//Z]
bild.png(a[0],W,H,O)
