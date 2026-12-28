"""rest.py PAKET plan_a [plan_b ...] : Zeilen aus aus/paket_PAKET.txt, die noch kein Plan belegt (Reihenfolge wie im Paket)"""
from haus import *
P=sys.argv[1]; Z=[z.split() for z in open(H/f'aus/paket_{P}.txt')]; G=set()
for p in sys.argv[2:]: G|=set(kacheln(importlib.import_module(p),False)[0])
R=[z for z in Z if int(z[0],16) not in G]
for z in R: print(*z[1:])
print(f'{len(Z)-len(R)} von {len(Z)} erledigt')
