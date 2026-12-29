"""kiefer.py PAKET : Unterkiefer des huepfenden Schaedels (Stal, spr011 0/3) aus demselben Knochen wie der Schaedel in wild1d.cpp"""
import sys,math; sys.path[:0]=['../figuren-glatt','../restgrafik']
from filter import *
import mische
ss=lambda a,b,x:(lambda t:t*t*(3-2*t))(max(0,min(1,(x-a)/(b-a))))
def punkt(x,y):
    "x -4..4, y 0..8 -> Knochen 6/7, Kontur und Mundhoehle 1; (Mischung zu 7, Helligkeit, dunkel, Deckung)"
    w=3.75*max(0,1-(max(0,y-2.2)/5.5)**2.5)**.5; d=min(w-abs(x),7.7-y) if w>0 else -1
    if d<=0: return 0,0,0,0
    dunkel=1-ss(.35,.65,d)
    hell=1.2-.10*(y-5)-.05*x-.02*x*x; mix=.12+.55*ss(1.6,.6,d)
    zahn=2.6-.12*x*x*.4+2.2      # Unterkante der Zahnreihe
    if abs(x)<2.75 and y<zahn:
        t=abs((x/.92+.5)%1-.5)*.92*2 if False else abs(((x/.92)%1)-.5)*.92
        if y>zahn-1.75 and t<.36: hell,mix=1.38-.25*ss(zahn-.5,zahn,y),.0
        else: dunkel=1
    elif abs(x)<2.75 and y<zahn+.3: mix=.8; hell=.9
    return mix,hell,dunkel,1
def bild():
    T=[]
    for v in range(32):
        for u in range(32):
            m=h=k=a=0
            for i in range(16):
                q=punkt((u+(i%4+.5)/4)/4-4,(v+(i//4+.5)/4)/4); m+=q[0]*q[3]; h+=q[1]*q[3]; k+=q[2]*q[3]; a+=q[3]
            if a<1: T.append((0,0,0,0)); continue
            m/=a;h/=a;k/=a; D=255 if a>=16 else min(127,int(a/16*255)) if a<8 else 255
            if k>.5: T.append((0x61,int(255*(1-k)),int(128*(1-.15*(1-k))),D))
            elif k>.02: T.append((0x16,int(255*k),int(128*min(1.9,h)),D))
            else: T.append((0x76,int(255*m),int(128*min(1.9,h)),D))
    return b''.join(bytes(t) for t in T)
if __name__=='__main__':
    k={e['px']:e for e in FORMEN}[BOEGEN['spr011'][2][3*16]]['key']; P=sys.argv[1]; D=mische.lies(open(P,'rb').read()); assert k in D; D[k]=bild(); print(pruefe(D),'Fehler') if 'pruefe' in globals() else None
    d=mische.p.pack(D); assert mische.lies(d)==D; open(P,'wb').write(d)
