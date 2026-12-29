#!/bin/sh
# Builds and runs all native host tests in app/src/test/cpp. Each test names its own
# compiler call in its first lines. Usage: sh scripts/test_native.sh
cd "$(dirname "$0")/.." || exit 1
out=$(mktemp -d) || exit 1
for t in app/src/test/cpp/*_test.c; do
  (
    n=$(basename "$t" .c)
    cmd=$(sed -n '1,16p' "$t" | grep '^//   ' | sed 's|^//||; s|\\$||' | tr '\n' ' ' | sed "s|/tmp/|$out/|g")
    if [ -n "$cmd" ] && eval "$cmd" >"$out/$n.log" 2>&1; then echo "ok    $n"
    else echo "FAIL  $n"; tail -n 5 "$out/$n.log" 2>/dev/null; touch "$out/failed"; fi
  ) &
done
wait
[ ! -e "$out/failed" ]
