# lauf.sh SCRATCH: rechnen, Blatt und Seite bauen
S=$1; export FORMEN=$S/fz/shapes.bin
python3 alles.py $S/fz/shapes.bin $S/fz/a*.bin $S/fz/g*.bin $S/fz/n*.bin 2>&1 | tail -4 && python3 blatt.py $S/fz $S/fz/neu && (cd ../figuren-uebersicht; python3 seite.py $S/fz/neu; mv uebersicht.html ../figuren-fein/nachher.html; cp ../figuren-fein/vorher.html uebersicht.html)
