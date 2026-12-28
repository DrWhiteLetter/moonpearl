"""worte.py RAUM x0 y0 x1 y1 [ebene]: nur Kachelworte"""
from haus import *
A=lade(); a=sys.argv; R=A[int(a[1],16)]; x0,y0,x1,y1=map(int,a[2:6]); L=R.bg1 if a[6:]==['1'] else R.bg2
print('     '+' '.join(f'{x:<7d}' for x in range(x0,x1)))
for y in range(y0,y1): print(f'{y:3d}  '+' '.join(f'{w&1023:03x}{"h" if w&0x4000 else "-"}{"v" if w&0x8000 else "-"}p{w>>10&7}' if any(R.kachel(w&1023)) else '.......' for w in L[y*64+x0:y*64+x1]))
