"""bogen.py aus.png boegen...: Boegen alt (links) und neu (rechts)"""
import sys; sys.path[:0]=['../figuren-glatt','../figuren-uebersicht','../restgrafik']
from filter import *
import vorschau,mische,bild
A=mische.lies(open('vorher-shapes.bin','rb').read()); N=mische.lies(open('../../../app/src/main/assets/hd-pack/sprites/shapes.bin','rb').read()); I={e['px']:e for e in FORMEN}
X=[]
for n in sys.argv[2:]:
    w,h,T=BOEGEN[n][:3]; print(n,w,h)
    for Q in (A,N):
        B=[(118,150,92)]*(512*128)
        for t,k in enumerate(T[:64]):
            e=I.get(k)
            if not e or e['key'] not in Q: continue
            P=D.palette(e) or vorschau.ERSATZ; r=Q[e['key']]
            for i in range(1024):
                a,m,s,al=r[i*4:i*4+4]
                if al:
                    p=(t//16*32+i//32)*512+t%16*32+i%32; C,E,g=P[a&15] or (128,)*3,P[a>>4] or (128,)*3,B[p]; B[p]=tuple(int(g[c]+(min(255,(C[c]+(E[c]-C[c])*m/255)*s/128)-g[c])*al/255) for c in range(3))
        X.append(B)
Z=len(X)//2; O=[]
for z in range(Z):
    for y in range(128): O+=X[2*z][y*512:y*512+512]+[(0,0,0)]*8+X[2*z+1][y*512:y*512+512]
bild.png(sys.argv[1],1032,128*Z,O)
