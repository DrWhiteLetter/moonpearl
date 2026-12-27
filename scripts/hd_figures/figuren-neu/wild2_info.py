# Belegung meiner Boegen: Kachel leer/ohne Eintrag/doppelt in anderem Bogen
import sys; sys.path[:0]=['../figuren-uebersicht','../figuren-glatt']
from filter import *
I={e['px']:e for e in FORMEN}
W={}
for b in BOEGEN:
    for i,k in enumerate(BOEGEN[b][2]):
        if any(k): W.setdefault(k,[]).append((b,i%16,i//16))
for b in ['spr023','spr024','spr027','spr039','spr044','spr047','spr054']:
    print(b)
    T=BOEGEN[b][2]
    for ty in range(4):
        z=''
        for tx in range(16):
            k=T[ty*16+tx]; e=I.get(k)
            o=[x for x in W.get(k,[]) if x[0]!=b]
            z+=' .  ' if not any(k) else ' ?  ' if not e else ' '+(o[0][0][3:] if o else 'x  ')
        print(z)
