# Dungeons und Höhlen neu malen

Zuerst `ANLEITUNG.md` lesen (Werkzeuge, Regeln), sie gilt auch hier. Stilvorlagen: `mauer.h` und `dmauer.cpp` (Standardmauer, Randstein, Pflaster), dazu die Häuser (`moebel*.cpp`, `kueche.cpp`, `laden.cpp`). Ansehen: `python3 schau.py ORT.png aus/t.bin 9 33 35 53 55`.

- Gesamtstand: `./bau.sh` für alle `*.cpp`, `python3 boeden.py`, `./einbau.sh aus/t.bin`. Zum Probieren nur einen Teil: `./bau.sh NAME`, dann `python3 haus.py aus/NAME.bin aus/t.bin plan_NAME` und `schau.py ... aus/NAME.bin RAUM x0 y0 x1 y1`.
- Dein Auftrag steht in `aus/paket_NAME.txt`: Schlüssel, Kachelnummer, Beispielraum, Ebene, x,y, Animationsphase, Farbreihe, Zahl der Kachelsätze. Kacheln außerhalb des Pakets, die zum selben Gegenstand gehören, darfst du mitmalen. `python3 rest.py NAME plan_NAME` listet, was noch fehlt.
- Plan: `PLAN=[(Bild, Raum, Ebene, x, y)]`; animierte Kacheln (1b0–1cf) mit `(Raum,Phase)` für alle drei Phasen; `AUS` lässt Kacheln aus. Bildnamen beginnen mit deinem Kürzel, sonst überschreibst du fremde Dateien in `aus/`.
- Böden kennzeichnet `boeden.txt` von selbst. Gegenstände, die auf dem Boden stehen, bekommen `frei()` + weichen Schatten statt eines gemalten Kastens. Gegenstände in der Wand schließen an `mauer(u,v)` aus `mauer.h` an.
- Erst zusammengehörige Bilder (ganze Tür, ganze Statue, ganzes Bodenmuster) erkennen, dann als Ganzes entwerfen. Nicht Kachel für Kachel. Gegenstand sofort erkennbar halten: Spieler müssen Schalter, Stacheln, Risse, Löcher, Türen und Schlösser wie bisher unterscheiden.
- Natur (Fels, Eis, Wurzeln, Knochen, Wasser) nicht glatt und plastikhaft: Struktur, Bruchkanten, Licht von oben, Tiefe. Wasser und Lava bleiben ruhig und nahtlos.
- Jede Form einmal in mindestens einem zweiten Raum prüfen, wenn sie in mehreren Sätzen steht.
- Farben: `haus.py` passt jede Kachel an bis zu vier Farbreihen zugleich an, in denen die Form vorkommt (`farben.py`, `fitn.c`). Eine graue Fundstelle ist deshalb unproblematisch; eigene Farb-Zusatzpläne sind nicht nötig.
- Kontaktbilder der fertigen Teile stehen nach dem Bau in `aus/*.png`.

## Gegenstände zum Heben und Schieben

Das Spiel zeigt sie liegend als Kachel und bewegt als Figur. Beide müssen dieselbe Zeichnung haben, sonst springt das Aussehen beim Anfassen.

- `./gleich.sh` stellt das her: Krug und Totenkopfkrug (`krug.py`), Schiebeblock, großer grauer Stein, Büsche, Steine, Schilder, Grabsteine (`gleich.py`), offenes Königsgrab (`grab_offen.py`).
- Prüfen: `gleich_tafel.py` (Oberwelt) und `gleich_dungeon.py` malen beide Zustände übereinander, `pruef_ereignis.py` sucht Oberweltkacheln, deren Bild nicht zur Vorlage passt.
- Dinge, die nur ihre Kachel wechseln (Fackel, Truhe, Pflock, Sperre), brauchen in beiden Zuständen dieselbe Bauform.
