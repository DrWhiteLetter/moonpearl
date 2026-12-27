import sys;sys.path.insert(0,'.')
import teile
from filter import *
for a in sys.argv[1:]:
    b,y=a.split('.');T=BOEGEN['spr'+b][2];y=int(y);R=range(8)
    for half in (0,1):
        print('%s row %d: '%(b,y)+' '.join('%-16d'%(x*2) for x in range(half*4,half*4+4)))
        for v in range(16):
            print('%2d '%v+' '.join(''.join('.123456789abcdef'[T[(y+v//8)*16+x*2+u//8][v%8*8+u%8]] for u in range(16)) for x in range(half*4,half*4+4)))
