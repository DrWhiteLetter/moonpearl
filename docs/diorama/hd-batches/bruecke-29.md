# HD-Kachelcharge Holzbrücke in Gebiet 29

- **Ziel und Umfang** – Holzbrücke in Gebiet 29 der Lichtwelt mit Pfosten im Wasser und Baumkante daneben, dazu die übrigen klassischen Kacheln des Gebiets und von Gebiet 26 sowie Steinweg, großer Steinblock und Kronenspitzen unter der Klippe
- **Revision** – `rev-04`, Belege unter `build/hd-batches/bruecke-29/rev-04/`, Steinweg unter `rev-03/`, Gebiet 26 unter `rev-02/`, Brücke selbst unter `rev-01/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner, vom Nutzer am 26.12.2026 abgenommen. Offen für eigene Arbeiten: klassische Kacheln an der Hütte in 34.

## Eingaben und Ausgabe

| Feld | Eintrag |
|---|---|
| Vorlagen und Kachel-IDs | Originalgrafik von Gebiet 29. Brücke 1291–1310, Pfosten 1287, 1288, 1313–1316, Baumkante 1094, 1096, 1098, 1100, 1290, Gras 271. Zusammen 32 Kacheln, 25 davon aus dem Nebenbefund in `restgebiete-qa`. |
| Raster, Platzierung und Stilreferenz | 64 × 64 px je 16 × 16-Block. Brücke bei Block 14–22/11–15. Stil: fertige Pfosten 761, Baum 154–156, Klippe 292 und 295 |
| Bildauftrag, Modell und verfügbare Parameter | Kein Bildmodell. `rev-01/bruecke.py <test.dylib> [--apply]`, reine Rechnung, wiederholbar |
| Kandidatenpaket und Vergleichsbilder | `app/src/main/assets/hd-pack/`, vorher `kontakte/vorher.png`, nachher `kontakte/bruecke.png`, Original `kontakte/bruecke-original.png` |
| Spielstand oder Einstieg, Kamerapunkt und Laufstrecke | Kapitel 2 (3920/1579), Cheat „durch Wände gehen“, Strecke `spiel/tour30.py` |
| Build, Anzeigegröße und Skalierungsmodi | `Moon-Pearl-HD-0.3.0-hd.preview.48.apk` (Versionscode 372), AVD `MoonPearlQA`, 2400 × 1080, Einpassen, Ganzzahlig, Füllen |

## Kontaktfälle

| Fall | Kacheln, Kanten und Spiegelung | Erwarteter Verlauf | Layout und Vorschau |
|---|---|---|---|
| 01 | 1291–1303 untereinander, 1297 in 7 × 2 Wiederholung | Fugen, Geländer und Maserung laufen ohne Bruch durch | `kontakte/bruecke.png` |
| 02 | 1291, 1296, 1299, 1304 und rechts 1295, 1298, 1303, 1310 an Klippe 295/292, Weg 159/380 und Gras | Umriss geschlossen, Klippe läuft unter der Brücke weiter | `kontakte/bruecke.png` |
| 03 | 1305–1309 an Wasser 1311 | Unterseite endet gerade über dem Ufersaum | `kontakte/bruecke.png` |
| 04 | 1287, 1288, 1313–1316 an Wasser 717, 761, 783 | Pfosten und Wasser wie bei 761 | `kontakte/pfosten.png` |
| 05 | 1094–1100, 1290 zwischen Klippe 301 und Baum 20, 28, 78, 175 | Krone rund, Klippe dahinter durchgehend | `kontakte/bruecke.png`, `gebiet-26.png` |

## Kartenstreifen am Gebietsrand

**Ursache.** Beim Wechsel aus einem großen in ein kleines Gebiet setzt `OverworldScrollTransition` (`external/zelda3/src/overworld.c`) die Kamera nur in Laufrichtung. Quer dazu bleibt sie stehen und kann außerhalb des neuen Gebiets liegen. `OverworldCameraBoundaryCheck` hält nur bei genau erreichter Grenze an und holt sie nicht zurück. Die Hintergrundkarte ist 512 Pixel breit und wiederholt sich, darum steht links der rechte Gebietsrand. Zusätzlich wird in `ConfigurePpuSideSpace` (`zelda_rtl.c`) `extra_left` negativ, und `UintMin` in `PpuSetExtraSideSpace` macht daraus die volle Breitbildseite von 96 Pixeln. Der Streifen verschwindet, sobald die Kamera die Grenze erreicht.

**Belege** unter `build/hd-batches/bruecke-29/rev-04/streifen/`:

- Gebiet 17: Kamera x=456, Grenze 512. Der Bildvergleich in „Ganzzahlig“ trifft den rechten Rand von 17 mit deutlichem Abstand am besten (`spiel/Integer/06-…` gegen `07-…`).
- 54 → 46 ohne Cheat: Kamera x=2988, Grenze 3072. `1-46-stand-3114-3040.png` zeigt 180 Pixel Streifen, `3-46-rechts-3208-2944.png` keinen mehr.
- 57 → 58 ohne Cheat: Kamera y=3539, Grenze 3584. 45 Pixel am oberen Rand, wegen ähnlichem Boden kaum zu sehen (`5-58-stand-1040-3637.png`).
- 24 → 17 ist laut Kartendaten ohne Cheat gesperrt. `wege.py` und `wege.txt` listen die rechnerisch begehbaren Stellen: 54 → 46, 57 → 58, 61 → 60, schwimmend 27 → 26, 28 → 29, 35 → 34, dazu dieselben sechs in der Schattenwelt. Im Spiel geprüft sind nur 54 → 46 und 57 → 58.

**Behoben nach der Abnahme** mit `patches/zelda3/0028-camera-into-small-area.patch`: Die Kamera wandert während des Wechsels in das neue Gebiet. Links bleibt der Streifen nur während des Scrollens (etwa 0,5 s) sichtbar. Belege unter `build/hd-batches/rest-lichtwelt/rev-03/kamera/`.

**Ansatz.** Nach dem Wechsel die Kamera quer zur Laufrichtung in das neue Gebiet ziehen, samt Scrollgrenzen und Kartennachladen, und negative Seitenbreiten auf 0 begrenzen. Nur die Begrenzung allein reicht nicht: Der Streifen im mittleren 256-Pixel-Bild bliebe. Umsetzung als eigener Patch in `patches/zelda3/`.

## Prüfstand rev-04: Steinblock und Kronenspitzen

8 Kacheln aus `rev-04/block.py`. Steinblock 877, 878, 884, 885 neu gerechnet; bisher war nur 877 eingetragen, die anderen drei kamen aus der automatischen Spiegelung. Jetzt hat jedes Viertel ein eigenes Bild, damit das Licht überall von links oben kommt. Kronenspitzen 989, 990, 1527, 2470 aus fertigen Vierteln von 930, 931, 991 und 227. Der Sonderfall für 877 in `HdTile_BalanceGround` ist entfernt. Belege unter `build/hd-batches/bruecke-29/rev-04/`.

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `pack-check.json`, 1.801 Einträge, 34.816.000 von 50.331.648 Byte |
| Native Tests und Validatortests | bestanden | `native-test.log`; `python3 -m unittest test_hd_validate_pack` in `scripts/`. 877, 989 und 2470 stehen in der Liste der fertigen Kacheln |
| Bestandsvergleich | bestanden | Nur die 8 Kacheln neu oder verändert |
| Kontaktfälle in der PNG-Vorschau | bestanden | `kontakte/block.png`, `block-27.png`, `krone-10.png`, `krone-17.png`, `krone-17-ost.png`, `krone-24.png`, `krone-34.png`, `krone-41.png` |
| Spielansicht im Stand | bestanden | `Moon-Pearl-HD-0.3.0-hd.preview.51.apk` (Versionscode 375), je 8 Aufnahmen in `spiel/Fit/`, `spiel/Integer/`, `spiel/Fill/` |
| Spielansicht in Bewegung | bestanden | `strecke.mp4` und `folge.png` je Modus, Strecke `spiel/tour33.py` |

## Prüfstand rev-03: Steinweg am Schloss

9 neue Kacheln aus `rev-03/steinweg.py`: Weg 1250 (57 Stellen in 28 und 36), Platz um den Busch 1238–1240 und 1243–1247. Kopfsteine neu gerechnet, Platten am Busch aus 1197. Die Einträge gab es schon, sie zeigten auf `ow_grass.png`; der Sonderfall mit den Löchern in `HdTile_BalanceGround` ist entfernt. Belege unter `build/hd-batches/bruecke-29/rev-03/`.

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `pack-check.json`, 1.794 Einträge, 34.701.312 von 50.331.648 Byte |
| Native Tests und Validatortests | bestanden | `native-test.log`; `python3 -m unittest test_hd_validate_pack` in `scripts/`. Die Zählung der Löcher ist entfallen, 1238, 1246 und 1250 stehen in der Liste der fertigen Kacheln |
| Bestandsvergleich | bestanden | Nur die 9 Kacheln verändert |
| Kontaktfälle in der PNG-Vorschau | bestanden | `kontakte/weg.png`, `platz.png`, `ecke.png`, `bruecke.png` |
| Spielansicht im Stand | bestanden | `Moon-Pearl-HD-0.3.0-hd.preview.50.apk` (Versionscode 374), je 5 Aufnahmen in `spiel/Fit/`, `spiel/Integer/`, `spiel/Fill/` |
| Spielansicht in Bewegung | bestanden | `strecke.mp4` und `folge.png` je Modus, Strecke `spiel/tour32.py` |

## Prüfstand rev-02: Gebiet 26

9 neue Kacheln aus `rev-02/gebiet26.py`: rechte Baumkante 1095, 1097, 1099, 1101 und Wurzeln am Klippenrand 981, 1092, 1093. 981 liegt auch in 10, 17, 24, 34 und 41 am Klippenrand, deshalb kamen die Nachbarn 982 und 1070 dazu. 983 ist das Spiegelbild von 981 und wird im Spiel automatisch gespiegelt. Belege unter `build/hd-batches/bruecke-29/rev-02/`.

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `pack-check.json`, 1.794 Einträge, 34.701.312 von 50.331.648 Byte |
| Native Tests und Validatortests | bestanden | `native-test.log`; `python3 -m unittest test_hd_validate_pack` in `scripts/` |
| Bestandsvergleich | bestanden | 9 Kacheln und die Spiegelung 983 neu, keine vorhandene Kachel verändert |
| Kontaktfälle in der PNG-Vorschau | bestanden | `kontakte/west.png`, `ost.png`, `rand-10.png`, `rand-17.png`, `rand-24.png`, `rand-34.png`, `rand-41.png` |
| Spielansicht im Stand | bestanden | `Moon-Pearl-HD-0.3.0-hd.preview.49.apk` (Versionscode 373), je 3 Aufnahmen in `spiel/Fit/`, `spiel/Integer/`, `spiel/Fill/` aus 26 und 34 |
| Spielansicht in Bewegung | bestanden | `strecke.mp4` und `folge.png` je Modus, Strecke `spiel/tour27.py` |

## Prüfstand rev-01: Gebiet 29

Alle Belege liegen unter `build/hd-batches/bruecke-29/rev-01/`.

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `pack-check.json`, 1.785 Einträge, 34.553.856 von 50.331.648 Byte |
| Native Tests und Validatortests | bestanden | `native-test.log`; `python3 -m unittest test_hd_validate_pack` in `scripts/` |
| Bestandsvergleich | bestanden | 32 Kacheln neu, keine vorhandene Kachel verändert |
| Kontaktfälle in der PNG-Vorschau | bestanden | Fall 01 bis 05: `kontakte/bruecke.png`, `pfosten.png`, `gebiet-26.png`, `gebiet-29.png` |
| Spielansicht im Stand | bestanden | Einpassen: 5 Aufnahmen in `spiel/Fit/`. Ganzzahlig und Füllen: je 3 Aufnahmen in `spiel/Integer/` und `spiel/Fill/` |
| Spielansicht in Bewegung | bestanden | `strecke.mp4` und Einzelbilder `folge.png` je Modus, keine Lücke und kein Kontursprung in den Einzelbildern. 61 Bilder/s am Startpunkt gemessen |

## Befunde und Restpunkte

| Fall oder Bildkoordinate | Beobachtung | Auswirkung und nächste Aktion |
|---|---|---|
| Fall 02, 1310 | Der automatisch gewählte Spender zeigte eine helle Zacke in der Klippe | Behoben: Viertel aus 295 |
| Fall 05, 1094–1100 | Automatisch gewählte Viertel passten in Farbe und Umriss nicht zusammen | Behoben: Klippe aus 292, Laub und Umriss in `rand()` neu gezeichnet. Der Umriss ist etwas glatter und kräftiger als beim Rest der Krone |
| Gebiet 26, 1094–1100 bei (1072/1984) | Im Spiel geprüft: Krone, Umriss und Klippe laufen durch, im Stand und beim Scrollen, in allen drei Modi | Bestanden: `spiel/Fit-26/`, `spiel/Integer-26/`, `spiel/Fill-26/`, Strecke `spiel/tour26.py` |
| Gebiet 20, 271 bei (2400/1232) | Grasbüschel schließen an 218 an | Bestanden: `spiel/Fit-26/01-20-gras-2397-1287.png`. Die vier Stellen in 2 und 10 sind ebenfalls geprüft: `05-10-gras` und `06-02-gras` in `spiel/*-wurzeln/` |
| Gebiet 26, 1095–1101, 981, 1092, 1093 | Rechte Baumkante und Westrand waren noch klassisch | Behoben in rev-02 |
| Gebiete 10, 17, 24, 41, Kacheln 981, 982, 1070 | Im Spiel geprüft: Wurzeln und Klippenrand schließen an, im Stand und beim Scrollen, in allen drei Modi. Die Anzeige oben verdeckt im Stand einen Teil der Reihen | Bestanden: `spiel/Fit-wurzeln/`, `spiel/Integer-wurzeln/`, `spiel/Fill-wurzeln/`, Strecke `spiel/tour28.py` |
| Gebiete 10, 17, 24, 34, 41, Kacheln 989, 990, 1527, 2470 | Kronenspitzen direkt unter der Klippe sind noch klassisch, zusammen 13 Stellen. Sie fallen als dunkle, flache Flecken neben den HD-Kronen 930 und 931 auf | Behoben in rev-04 |
| Schloss 28 und 36, Kachel 1250, dazu 1238–1240 und 1243–1247 | Steinweg rechts der Brücke und Platz um den Busch am oberen Ende zeigen Originalgrafik: `HdTile_BalanceGround` schneidet dort Löcher ins HD-Gras. Als HD gezählt, daher in keiner Liste klassischer Kacheln. Weg unten an der Mauer entlang und rechts am Zaun hoch. Hinweis des Auftraggebers, Weg im Spiel bestätigt | Behoben in rev-03. Vorher: `build/hd-batches/bruecke-29/schloss-ansicht/schlossmauer.png` |
| Großer grüner Steinblock 877, 878, 884, 885 | Zeigt ebenfalls Originalgrafik durch Löcher im HD-Gras, 13 Stellen, unter anderem drei am Schloss. Eine Suche über alle 64 Gebiete der Lichtwelt fand keine weiteren Kacheln dieser Art | Behoben in rev-04. Vorher: `rev-03/spiel/Fit/03-weg-ecke-2393-2232.png`. Im Spiel gesehen: drei am Schloss und einer in 10, die übrigen Stellen und das Anheben sind nicht geprüft |
| Gebiet 17 von 24 aus bei (560/1536), Gebiet 46 von 54 aus bei x=3104–3136 | Links erscheint ein fremder Streifen. Er ist kein Nachbargebiet, sondern der rechte Rand desselben Gebiets, um 512 Pixel versetzt | Kein Kachelfehler, Ursache geklärt, später mit Patch 0028 behoben. Siehe „Kartenstreifen am Gebietsrand“ |
| Gerät | Nur im Emulator geprüft | Kein physisches Gerät getestet |
