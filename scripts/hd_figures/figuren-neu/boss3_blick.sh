#!/bin/bash
# boss3_blick.sh: alle Fledermausposen, oben Original, unten neu
cd "$(dirname "$0")"; for o in "" orig; do python3 boss3_schau.py aus/boss3/f1$o.png fmaus,flucht $o 2; python3 boss3_schau.py aus/boss3/f2$o.png feuer $o 2; done
cd aus/boss3; ffmpeg -v error -y -i f1orig.png -i f1.png -i f2orig.png -i f2.png -filter_complex "[0]pad=2000:ih[a];[1]pad=2000:ih[b];[2]pad=2000:ih[c];[3]pad=2000:ih[d];[a][b][c][d]vstack=4" f.png; file f.png
