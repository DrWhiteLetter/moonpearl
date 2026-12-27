"""boss1_pruef.py NAME: Bildinhalt, der in leeren Kacheln verloren geht, harte Schnitte am Bildrand, ungleiche Doppelkacheln"""
import sys,importlib; sys.path[:0]=['../figuren-glatt','../restgrafik']
from filter import *
da={}
for name in sys.argv[1:]:
    P=importlib.import_module('plan_'+name).PLAN; U={}
    for b,tx,ty,n,m,bd,sx,sy,bw in P:
        d=open(f'aus/{name}/{bd}','rb').read(); W=bw*4; H=len(d)//5//W; U.setdefault(bd,[d,W,H,set()])
        for y in range(m):
            for x in range(n):
                k=BOEGEN[b][2][(ty+y)*16+tx+x]; al=[d[(((y+sy)*32+v)*W+(x+sx)*32+u)*5+4] for v in range(32) for u in range(32)]; z=sum(a>127 for a in al)
                if not any(k):
                    if z: print(name,b,tx+x,ty+y,'leer, verloren:',z)
                else:
                    if not z: print(name,b,tx+x,ty+y,'Bild leer, Vorlage nicht')
                    T=b''.join(d[(((y+sy)*32+v)*W+(x+sx)*32)*5:(((y+sy)*32+v)*W+(x+sx)*32+32)*5] for v in range(32))
                    if k in da and da[k][1]!=T: print(name,b,tx+x,ty+y,'gleich wie',da[k][0],'Bild verschieden',sum(abs(p-q)>40 for p,q in zip(da[k][1][4::5],T[4::5])))
                    da.setdefault(k,((b,tx+x,ty+y),T))
    for bd,(d,W,H,_) in U.items():
        r=[sum(d[(y*W+x)*5+4]>127 for x,y in R) for R in ([(x,0) for x in range(W)],[(x,H-1) for x in range(W)],[(0,y) for y in range(H)],[(W-1,y) for y in range(H)])]
        if any(r): print(name,bd,'Rand oben/unten/links/rechts',r)
