# HD-Kachelcharge Innenräume

- **Ziel und Umfang** – Böden, Wände und Einrichtung aller Höhlen, Häuser und Dungeons
- **Revision** – Belege unter `build/hd-batches/innenraeume/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner, vom Nutzer am 26.12.2026 abgenommen. Häuser, Dungeons und Höhlen sind seitdem neu gezeichnet, siehe `haeuser-neu.md` und `dungeons-neu.md`

## Eingaben und Ausgabe

| Feld | Eintrag |
|---|---|
| Vorlagen und Kachel-IDs | 290 Räume, mit der echten Spiellogik aufgebaut (`werkzeug/raumdump.c`). 30 Raumnummern ohne gefundenen Zugang sind nicht enthalten |
| Raster, Platzierung und Stilreferenz | 32 × 32 px je 8 × 8-Form. 2.107 Formen, davon 1.689 in den Räumen zu sehen, der Rest für Zustände, Animationen und Reserve |
| Farben | Gespeichert sind Farbindizes. Die App färbt im Betrieb mit der Spielpalette ein, eine Form gilt für alle Farbfassungen |
| Bildauftrag, Modell und verfügbare Parameter | Kein Bildmodell. Grundfassung mit `werkzeug/grund.py`, Details je Paket mit `zeichne.py`, Regeln in `AUFTRAG.md` |

| Paket | Inhalt |
|---|---|
| `renderer` | Laden, Zuordnung über den Inhalt der Grafikdaten, Einfärben im Shader |
| `formen-a` | Grafikblätter 0 bis 10 |
| `formen-b` | Grafikblätter 11 bis 21 |
| `formen-c` | Grafikblätter 22 bis 32 |
| `formen-d` | Grafikblätter 33 bis 42 und Animationen, `zusatz.bin` zuletzt packen |
| `fehlend.bin` | 11 Formen, die nur im laufenden Spiel auftreten, in der Grundfassung |

Packen: `python3 werkzeug/packen.py app/src/main/assets/hd-pack/tiles/rooms/shapes.png formen-a/hd.bin formen-b/hd.bin formen-c/hd.bin formen-d/hd.bin formen-d/zusatz.bin fehlend.bin` (Pfade anpassen). Raumdaten liegen in `dump/`, Ort über die Umgebungsvariable `DUMP`.

## Änderungen am Programm

- **Raumformen:** Die App erkennt Kacheln am Inhalt der Grafikdaten und färbt sie im Shader mit der aktuellen Palette. Einzelheiten in `renderer/NOTIZ.md`, neu ist Patch 0029.
- **Entfernt:** Drei feste Kacheln für Fackel und Schalter in Dungeons. Sie lagen auch auf normalen Böden (grüne Punkte).

## Prüfstand

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | 2.107 Formen, 8.650.752 Byte. Mit dem größten Atlas 49.632.000 von 50.331.648 Byte |
| Native Tests, Unit-Tests und Validatortests | bestanden | Dazu Vergleich am Rechner: 13 Spielstände, rund 16.000 Bilder, Farben gleich dem Original |
| Kontaktfälle in der PNG-Vorschau | bestanden | Je Paket in `kontakte/` |
| Spielansicht im Stand | bestanden | Alle 132 Eingänge in Einpassen, je 27 in Ganzzahlig und Füllen, `spiel/` |
| Spielansicht in Bewegung | bestanden | `spiel/bewegung.mp4`: fünf Räume, Scrollen und Raumwechsel |
| Bildrate | bestanden | 60 Bilder je Sekunde im Emulator mit Grafikkarte, draußen und in fünf Räumen, gleich wie preview.64 (`spiel/fps.py`). Emulator dafür mit `-gpu host` starten |

## Befunde und Restpunkte

| Fall oder Bildkoordinate | Beobachtung | Auswirkung und nächste Aktion |
|---|---|---|
| Kreisblende, Inventar, Karte, gedrehter Kristall | Erledigt in `restgrafik.md` | – |
| Links Haus | Gemalter Stil, die übrigen Räume im Pixelstil | Bei Bedarf angleichen |
| HUD und Figuren | Nicht in der Grenze von 48 MiB mitgezählt, zusammen 50.987.008 Byte | War schon vorher so, vor weiteren Figuren klären |
| Eingang 117 (Raum 0x30) | Beim Direktsprung startet eine Textbox | Folge des Prüfwegs, kein Kachelfehler |
| Nicht geprüft | Echtes Gerät, tiefere Dungeonräume und Bossräume im Emulator, Darstellung ohne Diorama-Filter | Diese Räume liefen nur im Vergleich am Rechner, soweit die Spielstände sie enthalten |
