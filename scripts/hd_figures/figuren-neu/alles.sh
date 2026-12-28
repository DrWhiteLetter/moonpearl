#!/bin/bash
# Alle Gruppen rendern (4 gleichzeitig) und mit den Raumkacheln (../haus/aus/t.bin, siehe ../haus/ANLEITUNG_DUNGEON.md) nach aus/shapes.bin zusammensetzen
set -e; cd "$(dirname "$0")"; mkdir -p aus/wild2b022
baue() { mkdir -p "aus/$1"; clang++ -O3 -ffast-math -mcpu=native -std=c++17 -o "aus/$1.x" "$1.cpp" && "aus/$1.x" "aus/$1" >/dev/null || { echo "FEHLER $1"; exit 255; }; }
export -f baue; ls plan_*.py | sed 's/plan_//; s/\.py//' | while read n; do [ -f "$n.cpp" ] && echo "$n"; done | xargs -P 4 -I{} bash -c 'baue {}'
../haus/gleich.sh
