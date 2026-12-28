# HD-Figuren: Quellen der Modelle

Hieraus entsteht `app/src/main/assets/hd-pack/sprites/shapes.bin`. Kern ist `figuren-neu/`: jede Figur ist ein kleines 3D-Modell (`NAME.cpp`), ein Plan (`plan_NAME.py`) ordnet die Bilder den Bogenkacheln zu.

## Neu bauen

`zelda3_assets.dat` muss neben dem Ordner `moonpearl/` liegen.

    cd scripts/hd_figures/figuren-neu
    ./grundlage.sh        # holt den Ausgangsstand vorher-shapes.bin aus der Git-Historie
    ./alles.sh            # rendert alle Gruppen und schreibt aus/shapes.bin; vorher haus/ bauen (tragbare Gegenstände teilen sich die Zeichnung mit den Kacheln)

Eine einzelne Figur ändern: `NAME.cpp` bearbeiten, `./bau.sh NAME`, danach `./zusammen.sh ZIEL`. Die Reihenfolge der Namen in `zusammen.sh` zählt, weil sich Figuren einzelne Kacheln teilen.

`ANLEITUNG.md` erklärt Stil, Werkzeuge und Fallstricke.

## Nicht enthalten

`cache/` (aufgezeichnete Spielposen für `posen.py` und `teile.py`) und `figuren/werkzeug/obj.pickle` (Farbreihen aus dem Spiel) enthalten Spieldaten. Ohne sie funktioniert der Bau, nur die farbigen Vorschauen nicht. Sie entstehen mit `figuren-uebersicht/figurendump.c` und `teile.py cache`.

| Ordner | Inhalt |
|---|---|
| `figuren-neu/` | Modelle und Einbau aller Figuren außer Link |
| `eispanzer/` | Kholdstares Eispanzer und der Lichtkegel der Lampe (Hintergrundkacheln, braucht `HD_BUILD`) |
| `haus/` | Häuser, Dungeons und Höhlen (`tiles/rooms/shapes.bin`), eigene `ANLEITUNG.md` und `ANLEITUNG_DUNGEON.md`; `gleich.sh` hält tragbare und schiebbare Gegenstände in beiden Zuständen gleich; die Vorschau braucht den Raumauszug aus `HD_BUILD` |
| `link-neu/` | Links Modell, dazu die Liste seiner Kachelschlüssel |
| `figuren/`, `figuren-glatt/`, `figuren-fein/` | ältere Filterstufen; liefern den Ausgangsstand und Hilfsfunktionen |
| `figuren-uebersicht/`, `restgrafik/` | Übersicht aller Figuren, Mischen der Formenbibliothek |
