# HD-Kachelcharge Link neu

- **Ziel und Umfang** – Link als neu entworfene Figur statt geglätteter Originalpixel, in allen Posen, dazu Hasen-Link
- **Revision** – Belege unter `build/hd-batches/link-neu/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner

## Eingaben und Ausgabe

| Feld | Eintrag |
|---|---|
| Vorlagen und Kachel-IDs | Links Grafik, 702 Kacheln aus rund 40 Kopf- und 150 Körperblöcken |
| Raster | 32 × 32 px je 8 × 8-Form, Farbindizes wie in der Charge `figuren` |
| Modell | `modell.h`: 3D-Figur aus Abstandsfunktionen. Kein Bildmodell |
| Posen | `anpassen.cpp` stellt das Modell in jede Originalpose (Hände, Füße, Umriss). Ergebnis in `posen.json`, Handkorrekturen in `hand.json` |
| Rendern | `link.cpp`: Licht, Schatten, Umriss, Umrechnung in Palettenindizes |

Neu bauen: `python3 build/hd-batches/link-neu/bauen.py`, danach zusammenführen und packen wie in `figuren.md`. `zusammen.py` nimmt `link-neu/hd.bin` zuletzt.

## Gestaltung

- Blondes statt rosafarbenes Haar, Ledergurt mit Schnalle, Stulpen, Unterhemd, Stiefel mit Umschlag.
- Die Mütze nimmt die Farbe der Tunika an. Die blassgelbe Mütze der blauen Tunika war vom Haar nicht zu unterscheiden.
- Die Hände behalten Farbe 13, damit Kraft- und Titanhandschuh sichtbar bleiben.

## Prüfstand

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | 47.862.528 von 50.331.648 Byte, unverändert |
| Validatortests, Unit-Tests und App-Bau | bestanden | preview.67 (Code 391) |
| Alle Posen gegen das Original | bestanden | Kontaktblätter aus `bauen.py`, grüne, blaue und rote Tunika |
| Spielansicht | bestanden | 11 Kapitel mit Laufen, Schwerthiebe in vier Richtungen und Hase, `spiel/`. Die Kapitel liefen vor der Änderung der Mützenfarbe |

## Restpunkte

| Fall | Beobachtung |
|---|---|
| Skelett beim Stromschlag, Schwimmkörper, Wasser und Blitze | Bleiben in der bisherigen HD-Fassung |
| Tragen, Schwimmen, Stürzen, Liegen und Salto | Nur in den Kontaktblättern geprüft, nicht im Spiel |
| Kapitel 7 | Spielstand auf dem Emulator abgeschnitten, siehe `figuren.md` |
| Echtes Gerät | Nicht geprüft |
