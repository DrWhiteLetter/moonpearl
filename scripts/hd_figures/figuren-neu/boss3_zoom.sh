#!/bin/bash
# boss3_zoom.sh: Schwertbild in drei Abschnitten nebeneinander
cd "$(dirname "$0")/aus/boss3"; ffmpeg -v error -y -i s.png -filter_complex "[0]crop=408:350:0:0[a];[0]crop=408:350:0:350[b];[0]crop=408:350:0:698[c];[a][b][c]hstack=3" s3.png
