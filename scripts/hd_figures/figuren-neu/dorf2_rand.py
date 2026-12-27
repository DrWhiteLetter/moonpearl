"""Bilder, die ohne Kontur an den Bildrand stossen"""
import importlib
da=set()
for c in 'abcde':
    for b,tx,ty,n,m,bd,sx,sy,w in importlib.import_module('plan_dorf2'+c).PLAN:
        if bd in da: continue
        da.add(bd); d=open('aus/dorf2%s/%s'%(c,bd),'rb').read(); W=w*4; H=len(d)//5//W; R={}
        for s,P in (('oben',[(x,0) for x in range(W)]),('unten',[(x,H-1) for x in range(W)]),('links',[(0,y) for y in range(H)]),('rechts',[(W-1,y) for y in range(H)])):
            k=0
            for x,y in P:
                a,b2,mm,sh,al=d[(y*W+x)*5:(y*W+x)*5+5]; k+=al>200 and not (a==5 and b2==5) and sh>60
            if k: R[s]=k
        if R: print(c,bd,R)
