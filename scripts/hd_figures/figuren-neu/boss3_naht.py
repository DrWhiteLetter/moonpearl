"""boss3_naht.py: groesster Unterschied zwischen Kacheln, die das Spiel als dieselbe Form fuehrt, und Alpha an Schnittkanten"""
import importlib,sys
from teile import *
for n in sys.argv[1:]:
    G={}
    for b,tx,ty,w,h,bd,sx,sy,bw in importlib.import_module('plan_'+n).PLAN:
        d=open(f'aus/{n}/{bd}','rb').read()
        for y in range(h):
            for x in range(w):
                k=BOEGEN[b][2][(ty+y)*16+tx+x]; B=b''.join(d[(((sy+y)*32+j)*bw*4+(sx+x)*32)*5:(((sy+y)*32+j)*bw*4+(sx+x)*32+32)*5] for j in range(32))
                if not any(k):
                    m=max(B[4::5]); 
                    if m>40: print('leer im Original, aber Inhalt',b,tx+x,ty+y,bd,m,sum(v>40 for v in B[4::5]))
                elif k in G and G[k][1]!=B:
                    V=lambda B,i:[B[i+4]]; df=[abs(p-q) for p,q in zip(B,G[k][1])]; print('geteilt',G[k][0],(b,tx+x,ty+y),bd,'Alpha',max(df[4::5]),'Schatten',max(df[3::5]),'Pixel mit Index-Unterschied',sum(B[i:i+2]!=G[k][1][i:i+2] for i in range(0,5120,5)))
                else: G.setdefault(k,((b,tx+x,ty+y),B))
