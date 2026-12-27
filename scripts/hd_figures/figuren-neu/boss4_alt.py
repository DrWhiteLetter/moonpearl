"""boss4_alt.py [BOGEN..]: Kacheln der Bossboegen, die nach zusammen.sh noch unveraendert waeren (kein Plan belegt sie)"""
import re,importlib,sys
from teile import *
Z=open('zusammen.sh').read().split('"$1"')[1]; N=[]
for w in Z.split():
    m=re.match(r'(\w+)\{(.*)\}$',w); N+= [m[1]+x for x in m[2].split(',')] if m else [w]
B=set(); 
for n in N:
    for b,tx,ty,w,h,*_ in importlib.import_module('plan_'+n).PLAN:
        for y in range(h):
            for x in range(w): B.add(BOEGEN[b][2][(ty+y)*16+tx+x])
LINK={int(x,16) for x in open('../link-neu/link-keys.txt').read().split()}
for b in sys.argv[1:]:
    T=BOEGEN['spr'+b][2]; print(b)
    for y in range(4): print('  ',' '.join('.' if not any(k:=T[y*16+x]) else 'n' if k in B else 'L' if (e:=I.get(k)) and e['key'] in LINK else 'A' if I.get(k) else '?' for x in range(16)))
