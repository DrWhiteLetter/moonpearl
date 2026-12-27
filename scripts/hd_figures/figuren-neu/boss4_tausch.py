"""boss4_tausch.py ALLE.bin NAME..: Kacheln der Gruppen, die im Gesamtstand eine fremde Zeichnung tragen (geteilte Formen), eigene gegen fremde Deckung"""
import sys,os,importlib
os.environ['FORMEN']=sys.argv[1]
from teile import *
for n in sys.argv[2:]:
    for b,tx,ty,w,h,bd,sx,sy,bw in importlib.import_module('plan_'+n).PLAN:
        d=open(f'aus/{n}/{bd}','rb').read(); W=bw*4
        for y in range(h):
            for x in range(w):
                k=BOEGEN[b][2][(ty+y)*16+tx+x]
                if not any(k): continue
                f=bild.form(k); a=bytes(d[(((sy+y)*32+v)*W+(sx+x)*32+u)*5+4] for v in range(32) for u in range(32))
                if f and sum(abs(p-q)>60 for p,q in zip(a,f[3]))>12: print(n,bd,b,tx+x,ty+y,'eigen',sum(p>60 for p in a),'gezeigt',sum(p>60 for p in f[3]),'nur eigen',sum(p>60>=q for p,q in zip(a,f[3])),'nur fremd',sum(q>60>=p for p,q in zip(a,f[3])))
