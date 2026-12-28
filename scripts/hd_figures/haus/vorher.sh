#!/bin/zsh
# vorher.sh AUS.png RAUM x0 y0 x1 y1 : Originalgrafik des Ausschnitts (4-fach)
cd "${0:h}"; python3 - "$@" <<'P'
import sys; from haus import *; import vorschau
a=sys.argv; vorschau.raum(RAEUME[int(a[2],16)],None,a[1],False,tuple(map(int,a[3:7])))
P
