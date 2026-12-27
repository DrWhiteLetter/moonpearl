# Posen finden, die eine Kachel enthalten: boss1_find.py aus.png TYP bogen.tx.ty [n]
import os,sys
fo=[a for a in sys.argv if a.endswith('.shapes.bin')]
if fo: os.environ['FORMEN']=fo[0]; sys.argv.remove(fo[0])
import teile,bild
if 'orig' in sys.argv: bild.form=lambda p:None; sys.argv.remove('orig')
b,tx,ty=sys.argv[3].split('.');n=int(sys.argv[4]);L=[]
for k,(r,_) in teile.posen([int(sys.argv[2],16)]).items():
    if any(teile.ort(p)==('spr'+b,int(tx),int(ty)) for *_,p in bild.teile(r[6]) if any(p)): L.append(r)
print(len(L)); s=max(1,len(L)//n); X=[bild.malen(r) for r in L[::s][:n]]; W=sum(x[0]+8 for x in X)*2;H=max(x[1] for x in X)*2;O=[(118,150,92)]*(W*H);a=0
for w,h,B in X:
    for y in range(h*2):
        for x in range(w*2): O[y*W+a+x]=B[y//2*w+x//2]
    a+=w*2+16
bild.png(sys.argv[1],W,H,O)
