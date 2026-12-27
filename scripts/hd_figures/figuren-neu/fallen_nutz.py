import sys,glob,collections,pickle,importlib,os
sys.argv=['x']
import teile
from teile import *
B=['spr082','spr083','spr084','spr010','spr011']
R=collections.defaultdict(collections.Counter); K={}
for b in B:
    for t,k in enumerate(BOEGEN[b][2]): K.setdefault((b,t%16,t//16),k)
try: A=pickle.load(open(teile.S+'orte.pkl','rb'))
except Exception: A={}
for t in A:
    for o,n in A[t].items():
        if o[0] in B: R[(o[0],o[2],o[1])]['%x'%t]+=n
da={}
for p in sorted(glob.glob('plan_*.py')):
    if 'fallen' in p: continue
    n=p[5:-3]
    for q in importlib.import_module('plan_'+n).PLAN:
        b,tx,ty,w,h=q[:5]
        for y in range(h):
            for x in range(w):
                k=BOEGEN[b][2][(ty+y)*16+tx+x]
                if any(k): da[k]=n
for b in B:
    print('==',b)
    for y in range(len(BOEGEN[b][2])//16):
        print(y,' '.join('%d[%s%s%s]'%(x,'/'.join(list(R[(b,y,x)])[:4]),'' if BOEGEN[b][2][y*16+x] in I else ' OHNE','*'+da[BOEGEN[b][2][y*16+x]] if BOEGEN[b][2][y*16+x] in da else '') if any(BOEGEN[b][2][y*16+x]) else '%d-'%x for x in range(16)))
