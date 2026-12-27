"""dorf2e_strauss.py aus.png shapes.bin...: Strauss (4 Bilder) und alle Posen mit der geteilten Kachel 078.3.1, eine Zeile je Bibliothek"""
import sys,os,importlib
aus,*L=sys.argv[1:]; Z=2; R=[]
import pickle
for f in L:
    os.environ['FORMEN']=f
    for m in ('teile','bild'): sys.modules.pop(m,None)
    import teile,bild
    from filter import BOEGEN
    q=lambda b,x,y: BOEGEN[b][2][y*16+x]
    inv={}
    PR=[(255,255,255),(180,189,49),(180,98,41),(246,164,106),(41,41,41),(246,123,131),(189,65,74)]
    def fig(T,P,w,h):
        C=[(0,0,0)]+P+[(200,0,200)]*8; B=[(118,150,92)]*(w*h*16)
        for x,y,b,tx,ty,n,m in T:
            for j in range(m):
                for i in range(n):
                    p=q(b,tx+i,ty+j)
                    if not any(p): continue
                    F=bild.form(teile.TIEF.get(p,p)) or bild.form(p)
                    if not F: print('ohne Form',b,tx+i,ty+j); continue
                    for v in range(32):
                        for u in range(32):
                            k=v*32+u; al=F[3][k]; X=(x+i*8)*4+u; Y=(y+j*8)*4+v
                            if al and X<w*4 and Y<h*4:
                                a=C[(F[0][k]&15)]; e=C[(F[0][k]>>4)]; g=B[Y*w*4+X]; B[Y*w*4+X]=tuple(int(g[c]+(min(255,(a[c]+(e[c]-a[c])*F[1][k]/255)*F[2][k]/128)-g[c])*al/255) for c in range(3))
        return w*4,h*4,B
    X=[fig([(0,16,'spr078',*o,3,2),(0,0,'spr078',0,0,3,2)],PR,24,32) for o in ((3,2),(0,2),(3,0))]
    P=teile.posen([0x7a]); n=0
    for k,(r,_) in sorted(P.items(),key=lambda e:-e[1][1]):
        if any(x[3:6]==('spr026',9,1) for x in k[1:]) and n<8: X.append(bild.malen(r)); n+=1
    R.append(X); print(f,len(X),'Bilder, Agahnim-Posen',n)
W=max(sum(x[0]+12 for x in X) for X in R)*Z; hh=[(max(x[1] for x in X)+12)*Z for X in R]; O=[(118,150,92)]*(W*sum(hh)); y0=0
for X,h in zip(R,hh):
    x0=8
    for w,g,B in X:
        for y in range(g*Z):
            for x in range(w*Z): O[(y0+8+y)*W+x0+x]=B[y//Z*w+x//Z]
        x0+=(w+12)*Z
    y0+=h
bild.png(aus,W,len(O)//W,O); print(W,len(O)//W)
