#!/bin/zsh
# einbau.sh ZIEL.bin : alle Hausbilder in die Bibliothek vor dieser Charge (aus/vorher.bin) einsetzen
cd "${0:h}"; python3 haus.py $1 aus/vorher.bin plan_flaechen plan_moebel1 plan_moebel2 plan_wandteile plan_kueche plan_kueche_feuer plan_laden
