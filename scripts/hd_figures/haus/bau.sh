#!/bin/zsh
# bau.sh NAME ... : uebersetzt und malt NAME.cpp -> aus/*.f32
cd "${0:h}"; [ aus/fit.dylib -nt fit.c ] || clang -O2 -shared -o aus/fit.dylib fit.c
for n in "$@"; do clang++ -std=c++17 -O2 -o aus/$n.x $n.cpp && aus/$n.x aus || exit 1; done
