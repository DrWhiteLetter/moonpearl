#!/bin/bash
# Ausgangsstand (geglaettete Figuren, Commit "HD: finer outlines and soft shading for all figures except Link") aus Git holen
set -e; cd "$(dirname "$0")"; P=app/src/main/assets/hd-pack/sprites/shapes.bin
C=$(git log --format=%H --fixed-strings --grep='HD: finer outlines and soft shading for all figures except Link' -1 -- ":/$P"); git show "$C:$P" > vorher-shapes.bin; ls -la vorher-shapes.bin
