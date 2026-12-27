"""dorf1_roh.py aus.png PLAN... : zeigt gerenderte Bilder direkt (6-fach je SNES-Punkt/4) neben der Vorlage, r4-Farben"""
import sys,importlib; sys.path[:0]=['../figuren-uebersicht','../figuren-glatt']
from filter import *
import bild,re
A=[(0,)*3]*16
PA={4:[(0,)*3,(255,255,255),(222,98,98),(180,98,41),(246,164,106),(41,41,41),(180,148,255),(82,115,205)],3:[(0,)*3,(255,255,255),(180,189,49),(180,98,41),(246,164,106),(41,41,41),(246,123,131),(189,65,74)],5:[(0,)*3,(255,255,255),(246,222,65),(172,90,32),(246,164,106),(41,41,41),(139,222,49),(0,156,57)]}
r=4; L=[]; Z=int(__import__('os').environ.get('Z','3')); G=(118,150,92)
ITEM={}
for a in sys.argv[2:]:
    if a[0]=='r' and a[1:].isdigit(): continue
    a=a.partition(':')[0]; q=open(a+'.cpp').read(); t={}
    for m in re.finditer(r'float (\w+)\[16\]\[3\]=\{(.*?)\}\};',open('waffen_g.h').read()+q): t[m[1]]=(([(0,)*3]+[tuple(map(int,w.split(','))) for w in re.findall(r'\{(\d+,\d+,\d+)',m[2])])+[(0,)*3]*8)[:8]
    for m in re.finditer(r'ding\("(\w+)",\d+,\d+,(\w+)',q): ITEM[a,m[1]]=t[m[2]]
for a in sys.argv[2:]:
    if a[0]=='r' and a[1:].isdigit(): r=int(a[1:]); continue
    a,_,w=a.partition(':'); w=w.split(',') if w else None
    for b,tx,ty,n,m,bd,sx,sy,bw in importlib.import_module('plan_'+a).PLAN:
        if w and not any(bd.startswith(q) for q in w): continue
        F=ITEM.get((a,bd)) or PA[r]; d=open('aus/%s/%s'%(a,bd),'rb').read(); W=n*32*Z; H=m*32*Z; I=[G]*(2*W*H); 
        for y in range(H):
            for x in range(W):
                X=x//Z;Y=y//Z; k=BOEGEN[b][2][(ty+Y//32)*16+tx+X//32][(Y%32//4)*8+X%32//4]
                if k: I[y*2*W+x]=F[k&7]
                i=((Y+sy*32)*bw*4+X+sx*32)*5; A_,B_,mi,s,al=d[i:i+5]
                I[y*2*W+W+x]=tuple(int(G[c]+(min(255,(F[A_][c]+(F[B_][c]-F[A_][c])*mi/255)*s/128)-G[c])*al/255) for c in range(3))
        L.append((2*W,H,I))
W=1740;x=y=4;h=0;P=[]
for w,hh,I in L:
    if x+w>W: x=4;y+=h+6;h=0
    P.append((x,y));x+=w+8;h=max(h,hh)
H=y+h+4;O=[(70,90,60)]*(W*H)
for (x,y),(w,hh,I) in zip(P,L):
    for v in range(hh): O[(y+v)*W+x:(y+v)*W+x+w]=I[v*w:v*w+w]
bild.png(sys.argv[1],W,H,O)
