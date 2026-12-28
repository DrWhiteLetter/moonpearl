#!/bin/zsh
# grundlage.sh : Bibliothek vor dieser Charge (letzter Stand der geglaetteten Raeume) aus Git nach aus/vorher.bin
set -e; cd "${0:h}"; mkdir -p aus; git show ac6a4b7:app/src/main/assets/hd-pack/tiles/rooms/shapes.bin > aus/vorher.bin; ls -la aus/vorher.bin
