# HD-Kachelcharge Himmel, Menüs und Restfehler

- **Ziel und Umfang** – Himmel, Wolken und Lava an beiden Todesbergen, Landschaft hinter dem Inventar, Weltkarte und kleine Fehler aus früheren Chargen
- **Revision** – Belege unter `build/hd-batches/himmel/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner

## Umsetzung

| Teil | Änderung |
|---|---|
| Himmel und Lava | Die Formenbibliothek der Räume gilt jetzt auch in 0x03, 0x05, 0x07, 0x43, 0x45 und 0x47. 935 neue Formen, geglättet aus der Spielgrafik. Animation und Farbwechsel laufen von selbst mit. Gemalte Kacheln gehen vor |
| Inventar | Die HD-Landschaft bleibt dahinter stehen |
| Weltkarte | Patch 0031 rundet Treppenstufen. Die Ecken werden einmal je Karte berechnet |
| Blumen 302, 303, 308 | Unscharfe Büschel neu gezeichnet |
| Brücke 310, 316, dazu 1038, 1217, 1219 | Grüne Linie am rechten Rand entfernt |
| Turmschatten 1533 | Beginnt weich. Neue Fassung 4533 unter dem hellen Weg |

Neu bauen: `bergdump.c` übersetzen und ausführen, dann `formen_berg.py berg.bin`, `mische.py`, `blumen.py` und `fugen.py`. Beim Bau der App `LC_ALL=C LANGUAGE=C` setzen, sonst scheitert die Patchprüfung.

## Prüfstand

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | 3.042 Raumformen, 47.862.528 von 50.331.648 Byte |
| Native Tests, Unit-Tests und Validatortests | bestanden | Neu: Formen nur an den Bergen, Lücken zeigen den Himmel, Schattenfassung |
| Heller Berg, Blumen, Brücke | bestanden | `spiel/end-himmel.png`, `spiel/end-blumen.png` |
| Dunkler Berg, Lava, Ganons Turm | bestanden | `spiel/dunkel/`, vor den letzten Änderungen an Karte und Inventar |
| Inventar, Karte, Schatten | bestanden | `spiel/inventar.png`, `spiel/karte.png`, `spiel/schatten.png` |
| Bildrate | bestanden | Emulator: Berg 60, Karte 57 bis 60, vorher 58 bis 59 |

## Restpunkte

| Fall | Beobachtung |
|---|---|
| Sterne im Abgrund von 13 | Berichtigt: Sie sind mit dieser Charge schon geglättet, 13 gehört zum großen Gebiet 5 |
| Triforce, gedrehter Kristall, Kreisblende, Dungeonkarte, Schrift und Rahmen im Inventar | Erledigt in `restgrafik.md` |
| Links Haus | Bleibt gemalt, weil es detaillierter ist als die übrigen Räume |
| Türkiser Block in 51 und 60 | Nichts zu tun, Farben seit `bruecke-29` angeglichen |
| Mit Cheat zu Fuß auf den Berg | Blaue Flächen in Himmel und Blumen, weil das Spiel dann die Wassergrafik behält. Erst eine Höhle betreten |
| Nicht geprüft | Echtes Gerät, Karte der Dunkelwelt, Ganzzahlig und Füllen |
