"""pal.py RAUM(hex): Farbreihen eines Raums"""
from haus import *
R=RAEUME[int(sys.argv[1],16)]
for p in sorted({w>>10&7 for L in(R.bg1,R.bg2) for w in L if any(R.kachel(w&1023))}): print(p,' '.join('%x:%02x%02x%02x'%(c,*R.farbe(p,c)) for c in range(1,16)))
