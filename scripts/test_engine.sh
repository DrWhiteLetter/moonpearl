#!/bin/sh
# Builds the patched engine for this computer and checks the wide picture with it.
# Usage: sh scripts/test_engine.sh path/to/zelda3_assets.dat
# The assets come from your own game and never belong into the repository.
cd "$(dirname "$0")/.." || exit 1
root=$PWD
[ -f "$1" ] || { echo "usage: sh scripts/test_engine.sh path/to/zelda3_assets.dat"; exit 2; }
assets=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
out=$(mktemp -d) || exit 1
mkdir -p "$out/engine" "$out/obj" "$out/saves"
git -C external/zelda3 archive HEAD | tar -x -C "$out/engine" || exit 1
ln -s "$root/external/zelda3/saves/ref" "$out/saves/ref"
for p in patches/zelda3/*.patch; do
  (cd "$out/engine" && git apply --ignore-whitespace "$root/$p") || { echo "FAIL  $p"; exit 1; }
done
cd "$out/engine" || exit 1
flags="-O1 -g -w -DSYSTEM_VOLUME_MIXER_AVAILABLE=0 -DMOONPEARL_HOST_TEST -I."
for f in ancilla attract dungeon ending hud load_gfx messaging misc nmi overlord overworld player player_oam \
         poly select_file sprite sprite_main tagalong tile_detect zelda_rtl spc_player util; do
  cc $flags -I"$root/app/src/main/cpp" -c "src/$f.c" -o "$out/obj/$f.o" || touch "$out/failed" &
done
for f in ppu dma dsp; do cc $flags -c "snes/$f.c" -o "$out/obj/$f.o" || touch "$out/failed" & done
wait
[ ! -e "$out/failed" ] || { echo "FAIL  build"; exit 1; }
cc $flags -I"$root/app/src/main/cpp" "$root/app/src/test/engine/widescreen_test.c" "$root/app/src/test/engine/engine_stubs.c" "$out"/obj/*.o \
  -lm -o "$out/widescreen_test" || exit 1
cd "$out" || exit 1
for t in drawing-rate tilemap load-while-changing dungeon-map map-fields world-ground world-markers game-over; do
  ./widescreen_test "$assets" $t || touch failed &
done
wait
[ ! -e failed ]
