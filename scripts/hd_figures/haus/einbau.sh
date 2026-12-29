#!/bin/zsh
# einbau.sh ZIEL.bin [plan ...] : alle Bilder der Haeuser, Dungeons und Hoehlen in die Bibliothek vor der Haeuser-Charge (aus/vorher.bin) einsetzen.
# Malt vorher: ./bau.sh $(ls *.cpp | sed s/.cpp//). Belegen zwei Plaene dieselbe Kachel, gewinnt der erste.
cd "${0:h}"; python3 haus.py $1 aus/vorher.bin plan_flaechen plan_moebel1 plan_moebel2 plan_wandteile plan_kueche plan_kueche_feuer plan_laden \
  plan_dmauer plan_mauern plan_hoehle6 plan_dinge plan_boeden_neu plan_dungeon4 plan_dungeon18 plan_dungeon14 plan_dungeon9 plan_schloss plan_dungeon13 "${@:2}"
python3 krug.py $1   # stehende Kruege = getragene Kruege
python3 stand.py $1  # Gegenstaende vor Mauern und Leisten
