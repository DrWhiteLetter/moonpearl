"""grab_offen.py FIGUREN : das offene Koenigsgrab (Kacheln 3537, 3539, 3541, 3543, 3545; rechte Haelften spiegelt das Spiel) mit demselben Grabstein wie die Figur"""
import sys; from gleich import *; from math import hypot
def st(a,b,x): t=min(1,max(0,(x-a)/(b-a))); return t*t*(3-2*t)
def misch(a,b,t): return tuple(x+(y-x)*t for x,y in zip(a,b))
def male_grab(lib):
    D=mische.lies(open(lib,'rb').read()); T.AUSSEN[('spr014',99)]=grabfarben(); _,_,A_=sprite(D,'spr014',8,0,2,2,99); _,_,B_=sprite(D,'spr014',8,2,2,1,99); stein=A_+B_
    u=bild('ow_m16_0910'); gras=bild('ow_m16_0527'); hell=u[36*64+14]; dunkel=(35,31,32); braun=(140,115,82); T.AUSSEN[('spr011',99)]=[(0,0,0),(22,34,30),(60,104,90),(41,123,57),(74,156,74),(165,140,99),(190,240,200),(112,180,146)]
    _,_,S=sprite(D,'spr011',4,0,2,2,99); aus={}
    gruen=[sum(gras[y*64+x][c] for y in range(8) for x in range(8))/64 for c in range(3)]   # Rasen aus der Ecke der Steinkachel
    def rausch(x,y): return ((x*7919+y*104729+(x*y)*31)%97)/97-.5
    for art in ('schaedel','treppe'):
        C=[]
        for y in range(192):
            for x in range(64):
                g=tuple(v+1.2*rausch(x//2,y//2) for v in gruen)
                c=g
                if y>=74:
                    k=2.5+1.5*(1-st(74,80,y)); rahmen=hell if x<20 else misch(hell,braun,st(19,22,x)); rahmen=tuple(v*(1+.035*rausch(x//2,y//2)) for v in rahmen); rahmen=misch(misch(rahmen,(250,244,232),.8*(1-st(5,8,x))),rahmen,st(4,7,x)); c=misch(dunkel,rahmen,st(k,k+1.5,x)*st(75,78,y)); c=misch(c,dunkel,st(22.5,24.5,x))
                if 24<=x and 90<=y<160:
                    tief=(30,42,38)
                    if art=='schaedel':
                        X=x/1.; u0,v0=(X-64)/.80+32,(y-125)/.86+32; f=c=misch(dunkel,tief,st(28,33,x))
                        for bx,by,dx,dy in ((37,108,3,7),(39,131,-2,8),(36,146,6,3)):   # verstreute Knochen am Rand
                            t=max(-1,min(1,((x-bx)*dx+(y-by)*dy)/(dx*dx+dy*dy))); e=hypot(x-bx-t*dx,y-by-t*dy); c=misch(c,(82,132,115),.9*(1-st(1.2,2.4,e))); c=misch(c,(140,196,164),.8*(1-st(.2,1.2,hypot(x-bx-t*dx+.5,y-by-t*dy+.6))))
                        if 0<=u0<32 and 0<=v0<64: r,g_,b,a=S[int(v0)*64+int(u0)]; c=misch(c,(r,g_,b),a/255)
                    else:
                        c=misch(dunkel,misch((20,28,26),tief,st(96,150,y)),st(28,33,x))
                        for x0,y0,y1,h in ((47,113,119,.62),(40,122,131,.8),(33,134,152,1)):
                            if y0<=y<=y1 and x>=x0:
                                kante=1-st(y0+1.5,y0+4,y); q=misch((74,122,106),(150,212,178),max(kante,1-st(x0+1,x0+3,x))); q=misch(q,(40,70,62),st(y1-3,y1,y)*.6); c=tuple(v*h*(1+.05*rausch(x//3,y//3)) for v in q)
                    if y>=154 and x>=30: c=misch(c,misch((82,132,115),(56,96,84),st(156,160,y)),st(154,156,y))
                if y>=160: c=u[(y-128)*64+x]
                if y<96: p=stein[y*64+x]; c=misch(c,p[:3],p[3]/255)
                C.append(tuple(min(255,max(0,round(v))) for v in c))
        aus[art]=C
    s,t=aus['schaedel'],aus['treppe']; K={3537:s[:4096],3539:s[4096:8192],3541:s[8192:],3543:t[4096:8192],3545:t[8192:]}
    for n,o in K.items(): subprocess.run(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','64x64','-i','-','-pix_fmt','rgba',str(R_/KP/f'overworld/ow_m16_{n}.png')],input=bytes(sum(o,())),check=True)
    B=bytearray()
    for y in range(192):
        for a in (s,t): z=a[y*64:y*64+64]; B+=bytes(sum(z+z[::-1],()))+bytes(24)
    subprocess.run(['ffmpeg','-v','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','272x192','-i','-','-vf','scale=iw*4:-1',str(H/'aus/grab.png')],input=bytes(B),check=True)
if __name__=='__main__': male_grab(sys.argv[1])
