#!/bin/zsh
# rest1 bauen (2 gleichzeitig) und Kontaktblaetter schreiben
cd "${0:A:h}"
for n in rest1{a,b,c,d}; do echo $n; done | xargs -P 2 -I{} ./bau.sh {} 2>&1 | grep -iv byte
python3 einbau.py aus/rest1/zw.bin rest1{a,b,c,d} | grep -v Byte
python3 rest1_blatt.py aus/rest1/b1.png aus/rest1/zw.bin 0; python3 rest1_blatt.py aus/rest1/b2.png aus/rest1/zw.bin 1
