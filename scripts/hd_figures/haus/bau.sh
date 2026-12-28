#!/bin/zsh
# bau.sh NAME ... : uebersetzt und malt NAME.cpp -> aus/*.f32
cd "${0:h}"; [ aus/fitn.dylib -nt fitn.c ] || clang -O2 -shared -o aus/fitn.dylib fitn.c; [ aus/farben.json -nt farben.py ] || python3 farben.py; [ -f aus/kristall_maske.h ] || python3 kristall_maske.py
for n in "$@"; do clang++ -std=c++17 -O2 -o aus/$n.x $n.cpp && aus/$n.x aus || exit 1; done
