#!/bin/bash
# dorf1_alles.sh [Programme...]: baut die genannten Programme, setzt alles nach aus/dorf1.shapes.bin zusammen, Kontaktblatt aus/dorf1/ergebnis.png
cd "$(dirname "$0")"; for p in "$@"; do ./bau.sh $p | grep -v Byte; python3 dorf1_roh.py aus/dorf1/$p.png $p; done
python3 einbau.py aus/dorf1.shapes.bin dorf1a dorf1b dorf1c
python3 dorf1_blatt.py aus/dorf1/ergebnis.png aus/dorf1.shapes.bin 30:2 32:1 34:2 35:1 74:2 bc:2 bb:3 2f:1 3d:2 3c:1 2a:2 2c:2 78:2 75:2 31:1 65:1 e9:2 28:6 29:6 0b:6
