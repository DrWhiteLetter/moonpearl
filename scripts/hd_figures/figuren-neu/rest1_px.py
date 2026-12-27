"""rest1_px.py BOGEN tx ty w h ...: Farbnummern und Palette"""
import sys
a=sys.argv[1:];sys.argv=['x']
from teile import *
I={e['px']:e for e in FORMEN}
for i in range(0,len(a),5):
    b,(tx,ty,w,h)=a[i],map(int,a[i+1:i+5]);B=BOEGEN['spr'+b][2];print(b,tx,ty)
    for k in range(w*h):
        e=I.get(B[(ty+k//w)*16+tx+k%w])
        if e and D.palette(e): print(k,[tuple(int(q) for q in c) for c in D.palette(e)[1:8] if c]);break
    for y in range(h*8): print(''.join('.' if not (v:=B[(ty+y//8)*16+tx+x//8][y%8*8+x%8]) else str(v) for x in range(w*8)))
