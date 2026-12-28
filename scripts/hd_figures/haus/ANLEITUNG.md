# Innenräume neu malen

Ziel: Häuser sehen aus wie frisch gezeichnete HD-Grafik, nicht wie geglättete Pixel. Stilvorlage: `flaechen.cpp` (Dielen, Wand, Teppich) und `moebel1.cpp` (Fass, Hocker, Tisch, Gedeck). Erst deren Vorschau ansehen, dann in genau diesem Stil weitermachen.

## Werkzeuge
- `./vorher.sh AUS.png RAUM x0 y0 x1 y1` Original, `python3 schau.py AUS.png PACK.bin RAUM x0 y0 x1 y1` neuer Stand (Raum hex, Kacheln 0..63).
- `worte.py RAUM x0 y0 x1 y1 [1]` Kachelnummern, Spiegelung (h, v) und Farbreihe (p). `asc.py` dazu die Pixel, `pal.py RAUM` Farben, `kat.py TH` Fundstellen aller Kacheln eines Satzes (Spalte 1 = Nummer, dann Anzahl, Raum, Ebene, x,y).
- `./bau.sh NAME` übersetzt `NAME.cpp` und malt nach `aus/`. `python3 haus.py ZIEL.bin aus/vorher.bin plan_flaechen plan_moebel1 plan_NAME` setzt ein und meldet `verschieden`, wenn zwei Stellen dieselbe Kachel mit anderem Bild belegen (die erste gewinnt).
- `haus.h`: 2D-Maler (`Bild` mit Funktion x,y in SNES-Punkten, `ramp`, `ton`, `auf`, `hell`, `maser`, `fbm`, `strich`) und 3D-Möbel (`Moebel` + `rendere`, Boden y = 0, `kipp` um .9). `Pkt.boden` = Anteil, mit dem der echte Boden durchscheint. `frei()` + `schattig()` = weicher Schatten auf Dielen, Teppich oder Stein. Deshalb nie einen dunklen Kasten um ein Möbel malen.

## Regeln
- Originalpixel nicht nachziehen, sondern das Ding neu entwerfen: echte Bauform, Material, Kanten, Beschläge, Licht. Lage, Größe, Grundfarben und Zweck bleiben erkennbar, damit das Spiel gleich funktioniert.
- Kacheln werden gespiegelt wiederverwendet (h, v). Was aus einer Hälfte und deren Spiegelbild besteht, exakt symmetrisch malen (`symm=true`, Rauschen mit fabsf(x)). Senkrecht gespiegelte Teile (Fenster und Tür unten) haben kein Licht von oben.
- Wiederholte Mittelstücke (Theke, Tisch, Regal) periodisch malen, Übergänge nahtlos.
- Wandstücke (Fenster, Tür, Leuchter) müssen am Rand genau an `wand()` anschließen: `wand.h` benutzen, nicht nachbauen.
- Farben nur aus der Farbreihe der jeweiligen Kachel. Ein Bild kann Kacheln verschiedener Farbreihen enthalten, dann je Kachel die richtigen Indizes nehmen. Kacheln, die auch in anderen Räumen vorkommen, dort in der Vorschau prüfen.
- Schlanke dunkle Kontur, klare Flächen, bei halber Größe gut lesbar. Jedes Ergebnis wirklich als Bild ansehen, mindestens zwei Verbesserungsrunden, ehrlich mit Original und Stilvorlage vergleichen.
- Nur eigene neue Dateien anlegen. `haus.h`, `haus.py`, `wand.h`, `flaechen.*`, `moebel1.*`, `app/`, `docs/` und Fremdes nicht ändern. Kein git, kein Emulator, kein Netz, nichts löschen, was du nicht angelegt hast, keine weiteren Agenten. Höchstens ein eigener Bau gleichzeitig, Befehle unter einer Minute. zsh: Muster quoten. Kein PIL/numpy; Python-Standardbibliothek, clang++, ffmpeg.
