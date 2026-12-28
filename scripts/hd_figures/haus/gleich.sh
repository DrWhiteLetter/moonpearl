#!/bin/zsh
# gleich.sh : Gegenstaende, die das Spiel beim Heben oder Schieben von Kachel auf Figur umschaltet, bekommen fuer beides dieselbe Zeichnung.
# Vorher noetig: ./einbau.sh aus/t.bin und ../figuren-neu/bau.sh aller Gruppen (macht ../figuren-neu/alles.sh). Schreibt ../figuren-neu/aus/shapes.bin und die Oberweltkacheln im Pack.
set -e; cd "${0:h}"
python3 krug.py --figur; python3 krug.py --haus; python3 gleich.py figuren
../figuren-neu/zusammen.sh aus/shapes.bin
python3 gleich.py kacheln "$PWD/../figuren-neu/aus/shapes.bin"; python3 grab_offen.py "$PWD/../figuren-neu/aus/shapes.bin"
