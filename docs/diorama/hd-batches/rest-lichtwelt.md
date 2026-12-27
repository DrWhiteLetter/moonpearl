# HD-Kachelcharge Rest der Lichtwelt

- **Ziel und Umfang** – Noch klassische Kacheln in den Gebieten 34 (Hexenhaus), 20 (Friedhof), 19 (Kirche), 37 (Krater) und 18 (Klippenkante) der Lichtwelt (103 Kacheln), dazu Bäume und Klippenschatten in 39 (41 Kacheln), olivgrüne Fassungen der roten Bäume für 22 und 39 (16) und der Sand um die Krater in 37 (10 geändert)
- **Revision** – `rev-03`, Belege unter `build/hd-batches/rest-lichtwelt/rev-03/`, Kacheln und Vorschauen unter `rev-01/` und `rev-02/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner, vom Nutzer am 26.12.2026 abgenommen

## Eingaben und Ausgabe

| Feld | Eintrag |
|---|---|
| Vorlagen und Kachel-IDs | Originalgrafik. 34: 233–235, 237–239, 243–247, 539, 1065–1068, 1477, 1478, 1481, 1482, 1517–1524, 1526, 1528. 20: 883, 890–892, 895–897, 908–914. 19: 826–831, 833–836, 838–843, 845–852, 854–868, 869–876, 879–882, 886–889, dazu 883, 890–892, 895–897. 37: 2796–2798. 18: 2421 |
| Raster, Platzierung und Stilreferenz | 64 × 64 px je 16 × 16-Block. Stil: fertige Bäume 20, 28, 126, 174, Steinblock 877, Pfosten 761 |
| Bildauftrag, Modell und verfügbare Parameter | Kein Bildmodell. `rev-01/rest.py <test.dylib> [--apply]`, reine Rechnung, wiederholbar. Gebäude, Grabsteine, Mauern, Tröge: Original geglättet, HD-Farben, Licht von links oben. Rote Bäume: fertige grüne Bäume umgefärbt. Kleiner Baum: großer HD-Baum verkleinert. 1526, 1528, 2421: fertige Viertel |
| Kandidatenpaket und Vergleichsbilder | `app/src/main/assets/hd-pack/`. Vorschauen in `kontakte/`, Original jeweils mit Endung `-original.png` |
| Spielstand oder Einstieg, Kamerapunkt und Laufstrecke | Kapitel 2 (3920/1579), Cheat „durch Wände gehen“. Punkte: 34 Haus (1240/2215), 34 Tröge (1250/2420), 20 West (2160/1330), 20 Ost (2440/1270), 19 Kirche (1888/1130), 19 Tor (1888/1280), 37 Krater (2640/2130), 18 Kante (1500/1070), 32 Haus (130/2440), 39 Bäume (3730/2420), 39 Osten (3880/2290), 22 Baum (3340/1340), 38 Schatten (3300/2360) |
| Build, Anzeigegröße und Skalierungsmodi | preview.54 (Code 378), Emulator, Einpassen, Ganzzahlig, Füllen |

## Kontaktfälle

| Fall | Kacheln, Kanten und Spiegelung | Erwarteter Verlauf | Layout und Vorschau |
|---|---|---|---|
| 01 | Hexenhaus an Tür, Zaun, Bank und Schatten | Dachbretter, Umriss und Ziegel laufen durch | `kontakte/34-haus.png`, `32-haus.png`, `2-haus.png` |
| 02 | 1526 untereinander an fertigen Trittsteinen, 1528 an Klippe 364 | Steine gleich, Graskante läuft durch | `kontakte/34-haus.png` |
| 03 | 1065–1068, 1477–1482 an Gras | Boden ohne Farbsprung | `kontakte/34-baum.png`, `34-troege.png` |
| 04 | Grabsteine, Mauer 883, Säule 890/895, Tor, Weg 912 | Umrisse geschlossen, Boden wie Wiese | `kontakte/20-friedhof-west.png`, `20-friedhof-ost.png`, `19-tor.png` |
| 05 | Kirche 826–868 an Weg und Bäumen | Dach, Fenster und Treppe geschlossen | `kontakte/19-kirche.png` |
| 06 | 869–889 an fertigen Wurzelspitzen | Krone rund, Wurzeln laufen weiter | `kontakte/19-kirche.png`, `22-baum.png`, `39-baum.png` |
| 07 | 2796–2798 zwischen fertigen Kraterseiten | Mulde und Sand schließen an | `kontakte/37-krater.png` |
| 08 | 2421 an Klippe 562 und 206 | Graskante läuft durch | `kontakte/18-kante.png`, `10-kante.png` |

## Prüfstand rev-03: im Spiel

APK `rev-03/Moon-Pearl-HD-0.3.0-hd.preview.54.apk` auf dem Emulator. Kacheln wie rev-02. Neu ist nur eine Regel im Renderer: `HdTile_FillsBackdrop` füllt durchsichtige Stellen jetzt bei jeder HD-Kachel der Lichtwelt. Vorher galt das nur für eine feste Liste, darum standen dunkelgrüne Rechtecke um rote Bäume, Säulen und Kirche. Ausnahme Todesberg siehe `todesberg.md`.

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Native Tests und Validatortests | bestanden | dazu Prüfung der Füllregel |
| Spielansicht im Stand | bestanden | `spiel/Fit`, `spiel/Integer`, `spiel/Fill`, je 12 Punkte. Klassisch waren nur noch Hexenhütte in 22 und Steintor in 38, beide jetzt in `todesberg` |
| Spielansicht in Bewegung | bestanden | `strecke.mp4` je Modus, dieselben Wege |
| Gebietswechsel mit Patch 0028 | bestanden | `kamera/`, 13 Wechsel in Einpassen, alle Kameras liegen danach im Gebiet |

Nicht geprüft: echtes Gerät, Dunkelwelt.

## Prüfstand rev-02: Bäume in 39, Sand in 37

Kacheln aus `rev-02/rest2.py`. Neu: 1571, 1572, 1599, 1601–1633, 1635–1639. Geändert: 199, 204, 485, 542, 599, 1919, 1921, 2796–2798.

Die Baumkacheln 869–876, 879–882 und 886–889 haben im Original in 19 eine rote, in 22 und 39 eine olivgrüne Palette. `rev-01` zeigte sie überall rot. Jetzt gibt es dafür die Einträge 24000 + n. `HdTile_DesertVariant` wählt sie in den Gebieten 0x16 und 0x27 nach dem gleichen Verfahren wie die Wüstenfassungen.

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `pack-check.json`, 1.961 Einträge, 37.437.440 von 50.331.648 Byte |
| Native Tests und Validatortests | bestanden | `native-test.log`, neu mit Prüfung der 16 olivgrünen Fassungen. 599 ist aus dem Test der Laufzeitkorrektur entfernt, weil die Kachel jetzt fertig im Paket liegt |
| Bestandsvergleich | bestanden | Genau 41 Kacheln neu und 10 geändert, dazu die 16 Fassungen |
| Kontaktfälle in der PNG-Vorschau | bestanden | `kontakte/39-baeume.png`, `39-ganz.png`, `22-baum.png`, `19-kirche.png`, `37-krater.png`, `38-schatten.png` |
| Andere Orte der geänderten Sandkacheln | bestanden | `kontakte/sand-andere-1.png` bis `-5.png`: 96 Ausschnitte aus 25 Gebieten, links vorher, rechts nachher. Die dunklen Rechtecke an Klippenfüßen sind auch dort weg |
| Spielansicht im Stand | siehe rev-03 | |
| Spielansicht in Bewegung | siehe rev-03 | |

## Prüfstand rev-01

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `pack-check.json`, 1.904 Einträge, 36.503.552 von 50.331.648 Byte |
| Native Tests und Validatortests | bestanden | `native-test.log`; `python3 -m unittest test_hd_validate_pack` in `scripts/`, 23 Tests |
| Bestandsvergleich | bestanden | Nur die 103 Kacheln neu. Zusätzlich finden 3496, 3497, 3500, 3501, 3504 und 3505 jetzt ein HD-Bild, weil sie dieselben Zeichen haben. Sie kommen in keiner der 128 Karten vor |
| Kontaktfälle in der PNG-Vorschau | bestanden | Alle Vorschauen in `kontakte/` angesehen |
| Spielansicht im Stand | siehe rev-03 | |
| Spielansicht in Bewegung | siehe rev-03 | |

## Befunde und Restpunkte

| Fall oder Bildkoordinate | Beobachtung | Auswirkung und nächste Aktion |
|---|---|---|
| Krater in 37, Sandrechtecke | Sand von 485, 542, 1921, 1919, 199, 204, 599 und 2796 war dunkler als 198 | Behoben in rev-02. 489 und 383 enthalten keinen Sand und sind unverändert |
| Rote und olivgrüne Bäume | Leichte Helligkeitsstufen in der Krone an Kachelgrenzen | Behoben in `restgrafik` mit `kronen.py` |
| Gebiet 39 | Kronen halb rot, halb oliv | Behoben in rev-02, im Original sind dort alle Bäume olivgrün |
| Gebiet 38, 1573–1598 | Steintor war noch klassisch | In `todesberg` gezeichnet |
| `hd_tile_layer.h` | Kommentar zu `HdTile_DesertVariant` nannte nur die Wüste | Ergänzt |
| 1481, 1482 und Kacheln neben Gras | Halme aus der Wiesenkachel wie überall | Kein Fehler |
| Übrige Lichtwelt | 344 Kacheln an 2.026 Stellen sind noch klassisch, vor allem 3, 5–7 und 11–14 (Todesberg), dazu 0, 1, 8, 9, 10, 16, 17, 22, 24, 25, 32, 33, 38, 40, 41, 53 | Weiter in `todesberg` |
