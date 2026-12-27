# ASCII einzelner 16er-Bloecke: BOGEN.x.y ...
import sys;sys.path.insert(0,'.')
import teile
from filter import *
A=sys.argv[1:]
for i in range(0,len(A),5):
    R=[a.split('.') for a in A[i:i+5]];print('   '+' '.join('%-16s'%'.'.join(r) for r in R))
    for v in range(16): print('%2d '%v+' '.join(''.join('.123456789abcdef'[BOEGEN['spr'+b][2][(int(y)+v//8)*16+int(x)+u//8][v%8*8+u%8]] for u in range(16)) for b,x,y in R))
