"""rest2_info.py: Indexbilder der alten Kacheln, Nutzer in cache/, Unterschied aus/shapes.bin zu vorher"""
import sys,glob,pickle,collections,os; sys.path[:0]=['../figuren-uebersicht','../figuren-glatt','../restgrafik']
import teile
from filter import *
import mische
def z(b,tx,ty,n,m):
    T=BOEGEN['spr'+b][2]; print('##',b,tx,ty)
    for r in range(m*8): print(' '.join(''.join('.' if not c else str(c) for c in T[(ty+r//8)*16+tx+i][(r%8)*8:(r%8)*8+8]) for i in range(n)))
if __name__=='__main__':
    A=mische.lies(open('vorher-shapes.bin','rb').read()); B=mische.lies(open('aus/shapes.bin','rb').read()); I={e['px']:e for e in FORMEN}
    for b,tx,ty,n,m in [('001',0,0,4,2),('001',10,0,4,2),('091',10,0,1,1)]:
        print(b,tx,ty,[[A[I[k]['key']]!=B[I[k]['key']] for x in range(n) for k in [BOEGEN['spr'+b][2][(ty+y)*16+tx+x]]] for y in range(m)])
    for a in [('000',2,2,4,2),('001',10,0,2,2),('001',2,0,2,2),('005',0,2,2,2),('026',0,0,4,2),('090',0,0,2,2),('090',4,0,2,2),('090',8,2,4,2),('091',8,0,4,2),('091',12,2,2,2),('091',14,0,1,2),('092',3,0,4,2),('092',15,0,1,2),('015',0,0,8,4),('015',8,0,8,4)]: z(*a)
    C=collections.defaultdict(collections.Counter); R=collections.defaultdict(set)
    W={'spr000','spr001','spr005','spr026','spr090','spr091','spr092','spr015'}
    for f in sorted(glob.glob('cache/*.pkl')):
        for k,(r,n) in pickle.load(open(f,'rb')).items():
            for x in k[1:]:
                if x[3] in W: C[(x[3],x[4]//2*2,x[5]//2*2)][os.path.basename(f)[:-4]]+=n
    for k in sorted(C): print(k,dict(C[k].most_common(6)))
    for b in W:
        for t,k in enumerate(BOEGEN[b][2]):
            e=I.get(k)
            if e and t in(0,32,42,10,60): print(b,t%16,t//16,{x:(str(v)[:160]) for x,v in e.items() if x!='px'})
