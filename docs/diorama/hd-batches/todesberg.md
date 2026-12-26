# HD-Kachelcharge Todesberg und Rest der Lichtwelt

- **Ziel und Umfang** – Klassische Kacheln am Todesberg (3–7, 11–14), das Steintor in 38 und die übrigen klassischen Kacheln der Lichtwelt, zusammen 322 Kacheln. Dazu 18 starre HD-Himmelskacheln entfernt, der Himmel bleibt bewegte Originalgrafik
- **Revision** – `rev-01`, Belege unter `build/hd-batches/todesberg/rev-01/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner, vom Nutzer am 26.12.2026 abgenommen

## Eingaben und Ausgabe

| Feld | Eintrag |
|---|---|
| Vorlagen und Kachel-IDs | Originalgrafik, IDs in `neu.json`: 34, 66, 74, 87, 92, 93, 107, 109, 111, 112, 258, 259, 319, 320, 324, 325, 338, 356, 363, 367, 375, 378, 545, 547, 555–561, 571–574, 576–590, 592–595, 597, 598, 600–617, 622, 624–626, 632–655, 657–668, 670–679, 681, 682, 690–693, 811–819, 936–940, 942–961, 963–965, 967, 968, 1064, 1073, 1076, 1077, 1451–1476, 1479, 1480, 1483–1516, 1573–1598, 1643–1645, 1647–1653, 1655, 1844–1868, 2404–2420, 2471, 2472, 2826–2828, 3082, 3084, 3086 |
| Raster, Platzierung und Stilreferenz | 64 × 64 px je 16 × 16-Block. Stil: fertige Klippen, Häuser und Wege der Nachbarschaft |
| Bildauftrag, Modell und verfügbare Parameter | Kein Bildmodell. `berg.py <test.dylib> [--apply]`, reine Rechnung, wiederholbar. Je Viertel ein fertiges HD-Viertel mit gleicher Originalgrafik, sonst Original geglättet, HD-Farben, Licht von links oben |
| Kandidatenpaket und Vergleichsbilder | `app/src/main/assets/hd-pack/`. Vorschau je Gebiet in `kontakte/gebiet-NN.png` |
| Spielstand oder Einstieg, Kamerapunkt und Laufstrecke | Kapitel 2 (3920/1579), Cheat „durch Wände gehen“. 13 Brücke (2760/720), 13 Abgrund (2790/920), 11 Hütte (1690/950), 6 Vorsprünge (3250/390), 7 Plateau (3860/360), 10 Höhle (1420/600), 33 Laden (690/2350), 33 Dorftor (900/2480), 22 Hexenhütte (3280/1360), 53 Laden (2650/3270), 38 Steintor (3220/2420), 17 Waldeingang (910/1060) |
| Build, Anzeigegröße und Skalierungsmodi | `Moon-Pearl-HD-0.3.0-hd.preview.58.apk` (Code 382), Emulator, Einpassen, Ganzzahlig, Füllen |

## Prüfstand dieser Revision

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `pack-check.json`, 2.265 Geländeeinträge, 42.418.176 von 50.331.648 Byte |
| Native Tests und Validatortests | bestanden | `native-test.log`, 23 Validatortests |
| Bestandsvergleich | bestanden | Keine vorhandene Kachel geändert, 18 entfernt (siehe unten). 2438, 2829, 3492, 3494, 3524 und 3651 finden jetzt auch ein HD-Bild, kommen aber in keiner der 64 Karten der Lichtwelt vor |
| Paletten je Gebiet | bestanden | Keine der neuen Kacheln hat in verschiedenen Gebieten andere Farben |
| Deckung | bestanden | Alle neuen Kacheln sind vollständig deckend |
| Kontaktfälle in der PNG-Vorschau | bestanden | Szenen mit neuen Kacheln in `kontakte/` angesehen |
| Spielansicht im Stand | bestanden | `spiel/end/Fit`, `Integer`, `Fill`, Nachholläufe in `Fit-2` und `Fill-2`. Die Hexenhütte in 22 nur mit preview.56 in Einpassen (`spiel/Fit-ohne-Hoehle`), Kacheln seither unverändert |
| Spielansicht in Bewegung | bestanden | `strecke-*.mp4` in denselben Ordnern, stichprobenartig angesehen |

## Befunde und Restpunkte

| Fall oder Bildkoordinate | Beobachtung | Auswirkung und nächste Aktion |
|---|---|---|
| Himmel in 3, 5, 6, 7 | Die HD-Kacheln 272–277, 282, 287–291, 298–300, 328, 433, 434 waren starr gezeichnet, das Spiel animiert sie aber. Sie standen als weiße Blöcke und beige Reste zwischen bewegten Originalkacheln | Mit `himmel.py` aus dem Paket entfernt, ebenso die neuen 327 und 333. `HdTile_FillsBackdrop` füllt in 0x03, 0x05 und 0x07 nichts, damit die Himmelsebene sichtbar bleibt |
| 281, 283, 297, 306, 307, 326, 329, 330, 332, 340, 341, 343, 345, 346, 548 | Animierte Wolken- und Klippenränder | Bleiben klassisch wie der ganze Himmel. HD-Wolken brauchen eigene Animationsbilder, das wäre eine eigene Charge |
| 618–621, 623 | Animierte Sterne im Abgrund. Im Original liegt um sie ein dunkler Kasten, weil dort zwei Schwarztöne aneinanderstoßen | Sterne bleiben klassisch. `abgrund.py` gleicht den Abgrund in 35 neuen Kacheln an, der Kasten ist weg |
| Weiße Blumen 302, 303, 308 | Vorhandene HD-Kacheln, kantig gezeichnet und unbewegt | Nicht geändert |
| Prüfweg auf den Berg | Wer mit dem Cheat zu Fuß hineinläuft, behält die Wassergrafik im Speicher und sieht blaue Schnipsel im Himmel und statt der Sterne | Kein Fehler im normalen Spiel. Zum Prüfen erst eine Höhle betreten und verlassen, siehe `spiel/tour35.py` |
| Brücke in 13 | Um die Pflöcke liegt im Original ein grüner Rand | Bewusst dunkel gezeichnet. An fertigen Brückenkacheln daneben sind noch schmale grüne Fugen |
| Gebiet 40, Klippe bei (210/2780) | Fertige Kachel über 1648 endet links gerade | Vorhandene Kachel, nicht geändert |
| Übrige Lichtwelt | 40 animierte Kacheln (Himmel und Sterne) sind klassisch | Siehe oben |
| Nicht geprüft | Echtes Gerät, Dunkelwelt | |
