"""rest1_liste.py BOGEN...: Kacheln ohne neue Zeichnung (weder Plan noch Link), mit Figurensorten aus dem Cache"""
import sys,glob,importlib,collections,pickle
B=sys.argv[1:]; sys.argv=['x']
import teile
from teile import *
LINK={int(z,16) for z in open('../link-neu/link-keys.txt').read().split()}
da={}
for p in sorted(glob.glob('plan_*.py')):
    n=p[5:-3]
    if n.startswith('rest1') and '-alt' in B: continue
    for b,tx,ty,w,h,*_ in importlib.import_module('plan_'+n).PLAN:
        for y in range(h):
            for x in range(w): da[BOEGEN[b][2][(ty+y)*16+tx+x]]=n
U=collections.defaultdict(collections.Counter)
for f in glob.glob('cache/*.pkl'):
    for k,(r,n) in pickle.load(open(f,'rb')).items():
        for *_,px in bild.teile(r[6]):
            U[px]['%x'%k[0]]+=n
def info(k):
    e=I.get(k) or I.get(TIEF.get(k)); return e
if __name__=='__main__':
    for b in B or sorted(BOEGEN):
        T=BOEGEN[b if b in BOEGEN else 'spr'+b][2]; z=[]
        for t,k in enumerate(T):
            if not any(k) or k in da: continue
            e=info(k)
            if e and e['key'] in LINK: continue
            u=U.get(k) or U.get(hochpx(k)) if 'hochpx' in globals() else U.get(k)
            z.append('%d.%d%s%s'%(t%16,t//16,'' if e else '!',('['+'/'.join(list(u)[:4])+']') if u else ''))
        if z: print(b,len(z),' '.join(z))
