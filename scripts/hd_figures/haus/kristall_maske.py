"""kristall_maske.py : erzeugt aus/kristall_maske.h (deckende Punkte des Eiskristalls, Raum de) aus dem eigenen Spielstand. Spieldaten, gehoert nicht in Git."""
from haus import *
import plan_hoehle6
r,l,x,y=next(e[1:5] for e in plan_hoehle6.PLAN if e[0].startswith('h6_kri')); R=RAEUME[r]; L=(None,R.bg1,R.bg2)[l]; Z=[]
for v in range(64):
    s=''
    for u in range(80):
        w=L[(y+v//8)*64+x+u//8]; k=R.kachel(w&1023); a,b=u%8,v%8
        if w&0x4000:a=7-a
        if w&0x8000:b=7-b
        s+='#' if k[b*8+a] else '.'
    Z.append(s)
(H/'aus/kristall_maske.h').write_text('static const char*KM[64]={\n'+''.join(f'"{s}",\n' for s in Z)+'};\n')
