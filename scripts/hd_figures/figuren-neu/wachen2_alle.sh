#!/bin/bash
cd "$(dirname "$0")"; N=wache; for x in a b c d e; do [ -d aus/wachen2$x ] && N="$N wachen2$x"; done; python3 einbau.py aus/wachen2.shapes.bin $N
