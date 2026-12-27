#!/bin/bash
# bau.sh NAME: NAME.cpp uebersetzen, nach aus/NAME rendern, plan_NAME.py in aus/NAME.shapes.bin einsetzen
set -e; cd "$(dirname "$0")"; mkdir -p "aus/$1"
clang++ -O3 -ffast-math -mcpu=native -std=c++17 -o "aus/$1.x" "$1.cpp"; "aus/$1.x" "aus/$1"; python3 einbau.py "aus/$1.shapes.bin" "$1"
