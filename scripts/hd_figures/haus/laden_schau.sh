#!/bin/zsh
# laden_schau.sh ORDNER : baut den Zwischenstand und malt die drei Raeume
cd "${0:h}"; ./einbau.sh $1/la.bin || exit 1
python3 schau.py $1/n111.png $1/la.bin 111 1 37 31 62; python3 schau.py $1/n121.png $1/la.bin 121 1 35 31 60; python3 schau.py $1/n122.png $1/la.bin 122 3 35 29 60
