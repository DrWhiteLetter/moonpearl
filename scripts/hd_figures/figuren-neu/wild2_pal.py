import sys; sys.path[:0]=['../figuren-uebersicht','../figuren-glatt']
from filter import *
I={e['px']:e for e in FORMEN}
for a in sys.argv[1:]:
    b,x,y=a.split('.'); k=BOEGEN['spr'+b][2][int(y)*16+int(x)]; e=I.get(k)
    P=D.palette(e) if e else None
    print(a,' '.join('%d=%s'%(i,'%d,%d,%d'%tuple(int(v) for v in c)) for i,c in enumerate(P[:8]) if c and i) if P else P)
    print('\n'.join(''.join('.1234567'[c] if c<8 else '?' for c in k[r*8:r*8+8]) for r in range(8)))
