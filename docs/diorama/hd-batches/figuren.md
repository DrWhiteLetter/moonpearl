# HD-Kachelcharge Figuren

- **Ziel und Umfang** – Link in allen Posen, Waffen, Gegenstände, Gegner, Bosse, Personen und Effekte
- **Revision** – Belege unter `build/hd-batches/figuren/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner. Der Nutzer hat am 26.12.2026 festgelegt, dass geprüfte Chargen ohne Rückfrage abgenommen und lokal committet werden

## Eingaben und Ausgabe

| Feld | Eintrag |
|---|---|
| Vorlagen und Kachel-IDs | 103 Figurenbögen, Links Grafik und alle Kacheln, die beim Abspielen der 13 Referenzspielstände auftraten: 7.908 Formen |
| Raster, Platzierung und Stilreferenz | 32 × 32 px je 8 × 8-Form mit weichem Umriss |
| Farben | Gespeichert sind Farbindizes, eingefärbt wird mit der Spielpalette |
| Bildauftrag, Modell und verfügbare Parameter | Kein Bildmodell. Grundfassung mit `werkzeug/grund.py`, Regeln in `AUFTRAG.md` |

| Paket | Inhalt |
|---|---|
| `renderer` | Laden, Zuordnung, Einfärben, Verdeckung, Speicher |
| `grundpaket` | Alle Formen in der Grundfassung |
| `figuren-a` | Link, Schwert und Schild, Bögen 0 bis 7 und 94 bis 96 |
| `figuren-b` | Bögen 8 bis 39 |
| `figuren-c` | Bögen 40 bis 69 |
| `figuren-d` | Bögen 70 bis 93 und 97 bis 102, dazu Formen, die nur im Spiel auftreten |

Zusammenführen und packen: `python3 build/hd-batches/figuren/werkzeug/zusammen.py`, dann `python3 scripts/hd_pack_shapes.py --out app/src/main/assets/hd-pack/sprites/shapes.bin build/hd-batches/figuren/gesamt/hd.bin`.

## Änderungen am Programm

- **Figuren:** Die App erkennt jede Figurenkachel am Inhalt und färbt sie mit der aktuellen Palette. Neu sind `hd_shape_store` und Patch 0030, Einzelheiten in `renderer/NOTIZ.md`.
- **Räume:** Nutzen dasselbe Verfahren, `shapes.bin` ersetzt `shapes.png` und `shapes.keys`.
- **Speicher:** HUD und Figuren zählen jetzt in der Grenze von 48 MiB mit.
- **Nicht mehr genutzt:** `sprites/link/`, `sprites/common/` und `scripts/hd_generate_common_sprites.py` liegen noch im Projekt, die App liest sie nicht mehr.

## Prüfstand

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | 7.908 Formen, 47.862.528 von 50.331.648 Byte einschließlich HUD und Figuren |
| Native Tests, Unit-Tests, Validatortests und App-Bau | bestanden | preview.66 (Code 390) |
| Bildvergleich am Rechner | bestanden | 13 Spielstände, Stichprobe jedes 211. Bild mit einer Testbibliothek: 1 von 5.099.479 Figurenpixeln weicht ab |
| Spielansicht im Freien | bestanden | 12 von 13 Kapiteln mit Laufen und Schwertschlag, `spiel/kapitel/`. Kapitel 7 startet auf dem Emulator nicht |
| Spielansicht in Räumen | bestanden | Alle 132 Eingänge in Einpassen, je 6 in Ganzzahlig und Füllen, `spiel/` |
| Bildrate | bestanden | 60 Bilder je Sekunde im Emulator, draußen und in fünf Räumen |

## Befunde und Restpunkte

| Fall oder Bildkoordinate | Beobachtung | Auswirkung und nächste Aktion |
|---|---|---|
| Kapitel 7 im Emulator | Die Datei `saves/ref/Chapter 7` ist dort seit dem 15.12. abgeschnitten (196.608 Byte), auch preview.65 startet damit nicht | Kein Fehler dieser Charge. Datei bei Gelegenheit neu aufspielen |
| Triforce-Polygone, Mode 7, eigene Link-Grafik (ZSPR), Figuren auf dem Subscreen | Bleiben klassisch | Vom Spiel berechnet oder nicht in der Bibliothek |
| Raumwechsel | Kacheln können bis zu 8 Bilder lang klassisch sein | Verteilt die Rechenlast |
| Geteilte Kacheln | Rand passt nur bei der häufigsten Figur genau, zum Beispiel am rechten Skelettarm | In den Spielbildern nicht aufgefallen |
| Gespiegelte Figuren | Licht kommt von rechts | Bleibt so |
| Nicht geprüft | Echtes Gerät, Bosskämpfe im Emulator, Zeichenzeit der Grafikkarte auf einem Handy | Bosse liefen nur im Vergleich am Rechner, soweit die Spielstände sie enthalten |
