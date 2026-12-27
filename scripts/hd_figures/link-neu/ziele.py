import sys; sys.path.insert(0,__import__('os').environ.get('HD_TMP','/tmp/hd_figures')+'/link')
from blocks import *
w,h,T=f.BOEGEN['link']
def px(b,vs=0): return [T[(b[1]+y//8)*16+b[0]+x//8][(y&7)*8+(x&7)] for y in range(16) for x in range(16)]
F,Rr,Bk=0,1.12,3.14
HY={(0,0):Rr,(2,0):F,(4,0):Bk,(6,0):F,(8,0):F,(10,0):F,(14,2):Rr,(0,10):F,(2,10):Bk,(4,10):F,(6,10):Rr,(8,10):Bk,(4,8):Rr,(6,8):F,(8,8):Bk,(14,8):F,(6,20):Rr,(8,20):Rr,(10,22):F,(12,22):Rr,(14,22):Bk,(0,40):F,(2,40):Rr,(4,40):Bk,(10,50):F,(8,52):Rr,(2,52):Bk,(14,0):F,
 (0,13):Rr,(3,13):F,(5,13):Rr,(7,13):Bk}
def koerper():
    D={}
    for k,us in use.items():
        if k[0]!='B': continue
        c={}
        for u in us:
            y=HY.get(u[5])
            if y is None: continue
            if y==Rr and (u[1]^u[2])&4: y=-Rr
            c[y]=c.get(y,0)+1
        if c: D[k[1]]=max(c,key=c.get)
    return D
if __name__=='__main__':
    K=koerper(); print(len(K),sorted(k[1] for k in use if k[0]=='B' and k[1] not in K),file=sys.stderr)
    for b,y in sorted(K.items()): print('B',f'B{b[0]}_{b[1]}',y,''.join('%x'%c for c in px(b)))
    for b,y in sorted(HY.items()): print('K',f'K{b[0]}_{b[1]}',.88 if y==Rr else y,''.join('%x'%c for c in px(b)))
