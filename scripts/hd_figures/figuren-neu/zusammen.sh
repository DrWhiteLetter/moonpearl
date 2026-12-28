#!/bin/zsh
# Alle neu gezeichneten Figuren zusammenfuehren: zusammen.sh ZIEL
# Vorher: ../haus/krug.py --figur (nach bau.sh fallenb) und ../haus/gleich.py figuren
cd "${0:A:h}"
python3 einbau.py "$1" gleich zelda wache wachen2{a,b,c,d} pers3{a,b,c} boss4g wild1{a,b,c,d,e,f} wild2{a,b} wild2b022 wild2{c,d,e,f,g,h,i} dorf1{a,b,c} dorf2{a,b,c,d,e} dungeon1{a,b,c,d,e,f} dungeon2{a,b,c,d,e,f,g,h,i,j,k,l} boss1{a,b,c,d,e} boss2{a,b,c,d,e} waffen{a,b,c} fallen{a,b} pers4{a,b} boss3{a,b,c} boss4{a,b,c,d} altar rest1{a,b,c,d} rest2{a,b} effekte1{a,b,c,d}
