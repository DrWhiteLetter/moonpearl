# HD-Kachelcharge Restgebiete, Prüfung im Spiel

- **Ziel und Umfang** – Übergänge, die in den abgenommenen Chargen nur als PNG-Vorschau geprüft oder als offen notiert waren: Gebiete 23, 30, 43, 44, 55, 60 und 63 der Lichtwelt.
- **Revision** – `rev-11`, behebt den Rest von R4 (Innenhof 30, Sandfläche 1927) und enthält `rev-05` (Büsche und Sandränder), `rev-06` (Klippenspitzen und Treppenseiten), `rev-07` (Treppenkopf und Sockel), `rev-08` (Einzelkacheln in 21, 23, 54, 55), `rev-09` (Wasser an der Brücke in 45) und `rev-10` (Wüste). Alle sieben bauen auf `7d07321` auf und sind gemeinsam committet. Dort sind R1 (`rev-02`), R2 (`rev-03`) und R3 (`rev-04`) enthalten. `rev-01` war die reine Prüfung. Belege unter `build/hd-batches/restgebiete-qa/`.
- **Status** – abgenommen
- **Nächster Schritt** – keiner, vom Nutzer am 25.12.2026 abgenommen. Nebenbefund für eine eigene Charge: 25 klassische Kacheln nördlich der Holzbrücke in 29.

## Eingaben und Ausgabe

| Feld | Eintrag |
|---|---|
| Vorlagen und Kachel-IDs | Geprüfte Familien: Wiese (`wiese-15`), Teiche und Ufer (`flachwasser`, `fluss-15`), Felsen 2949–2966 (`ruine-felsen`). Geändert in `rev-02`: 804–808, 928, 933, 1697. Neu in `rev-03`: 1932, 1933, 3040–3042. Neu in `rev-04`: 265, 268, 549, 1358–1360, 1387, 1840–1843, 1872–1874, 1917, 1918. Neu in `rev-05`: 1766, 1768, 1775, 1776, 1784–1786, 1801, 1834, 1877, 1883, 1892, 1901, 1903, 1904, 1906, 1909, 1910, 1912, 1913. Neu in `rev-06`: 1931, 1934–1938, 2486–2490. Neu in `rev-07`: 384, 385, 916–919. Neu in `rev-08`: 195, 203, 205, 214, 550, 551, 569, 680, 683, 853, 902, 923, 925, 927, 1285, 1317, 1839, 1869, 1870, 2484, 2485, 2491–2494, 3036–3039. Angeglichen in `rev-09`: 926, 1311, 1696. Angeglichen in `rev-08`: 536, 538, 552, 553. Angeglichen in `rev-06`: 907, 1346, 1642. Angeglichen in `rev-05`: 1764, 1765, 1797, 1799, 1800, 1812, 1825, 1829, 1882, 1884, 1911, 1916. In `rev-10`: 102 Wüstenfassungen mit ID 20000 + n, 41 neue Kacheln (904, 905, 1711–1715, 1717, 1718, 1819, 1824, 1828, 1835–1838, 1875, 1876, 1878–1881, 1885–1889, 1891, 1893–1900, 1902, 1905, 1907, 1908, 1914), dazu 766, 1343, 1832, 1890 als eigene Einträge mit unverändertem Bild. In `rev-11`: 37 neue Kacheln in 30 (1323, 1345, 1348–1350, 1352–1356, 1362–1366, 1370–1385, 1388, 1390, 1392, 1393, 1399, 1400; 1367–1369, 1386, 1387, 1389 und 1391 gab es schon), Boden angeglichen bei 1320–1322, 1330, 1333, 1335, 1337–1339, 1342, 1347, 1351, 1358, 1360, 1387, 1394, dazu 1927. |
| Kandidatenpaket und Vergleichsbilder | `app/src/main/assets/hd-pack/`. Gesichtete Vorschauen: `wiese-15/rev-01/kontakte/nachbar-23.png`, `-30`, `-60`, `-63`, `ruine-felsen/rev-01/kontakte/fels-55.png` |
| Spielstand oder Einstieg, Kamerapunkt und Laufstrecke | Kapitel 2 (3920/1579), Cheat „durch Wände gehen“. `rev-01/spiel/tour17.py` (Teil a und b), `tour18.py` (kurz für die Modi), `tour19.py` (Fels in 55). `start29.sh` schaltet den Cheat schon ein, ein zweiter Aufruf schaltet ihn wieder aus. |
| Build, Anzeigegröße und Skalierungsmodi | `build/hd-preview-36/Moon-Pearl-HD-0.3.0-hd.preview.36.apk` (Versionscode 360, gleiche Grafik und gleicher nativer Code wie Preview 35), AVD `MoonPearlQA` mit `-gpu host`, 2400 × 1080, Modi Einpassen, Ganzzahlig, Füllen |

## Kontaktfälle

| Fall | Kacheln, Kanten und Spiegelung | Verlauf | Beleg |
|---|---|---|---|
| 01 | Wiesenkacheln aus `wiese-15` untereinander in 23, 30, 60, 63 | bestanden | `spiel/Fit/01`, `02`, `04`, `09`, `10` |
| 02 | Kleiner Teich in 60 an Wiese und hohem Gras | bestanden | `spiel/Fit/11-60-teich-2128-3698.png` |
| 03 | Fels in 55 an Wiese | bestanden | `spiel/Fit/14-55-fels-…png`, `15-…png` |
| 04 | Gebiete 43 und 44, je ein Kamerapunkt | bestanden | `spiel/Fit/12-44-2483-2758.png`, `13-43-1799-2797.png` |
| 05 | Ufer 804–808 mit Nachbarn in 55 | bestanden in `rev-02` | R1, vorher `rev-01/kontakte/wasser-55-original-und-hd.png`, nachher `rev-02/kontakte/ufer-55.png` |
| 06 | Trockenes hohes Gras 1932, 1933, 3040–3042 an Wiese 737, 742, 743, 748, 749 in 55, 60, 62, 63 | bestanden in `rev-03` | R2, `rev-03/kontakte/gras-55.png`, `gras-60.png`, `gras-62.png`, `gras-63.png` |
| 07 | Klippenoberkanten, Schrägen und Endstücke an Wiese, Sand, Wasser und fertigen Klippen | bestanden in `rev-04` | R3, `rev-04/kontakte/klippe-*.png`, `rev-04/spiel/Fit/` |
| 08 | Trockene Büsche 1834 und Sandränder an Wiese, hohem Gras und Sand in 23, 47, 55, 60–63 | bestanden in `rev-05` | R4, `rev-05/kontakte/rand-*.png`, `rev-05/spiel/Fit/` |
| 09 | Klippenspitzen und Treppenseiten an Wiese, Sand und fertigen Klippen in 23, 47, 62, 63 | bestanden in `rev-06` | R4, `rev-06/kontakte/spitze-*.png`, `rev-06/spiel/Fit/` |
| 11 | Treppenkopf 384, 385 und Sockel 916–919 an Gras, Treppe, Klippe und Wasser in 21, 23, 54, 55, 62, 63 | bestanden in `rev-07` | R4, `rev-07/kontakte/sockel-*.png`, `rev-07/spiel/` |
| 12 | Einzelkacheln an Gras, Sand, Klippen, Bäumen und Wasser in 21, 23, 54, 55 | bestanden in `rev-08` | R4, `rev-08/kontakte/einzel-*.png`, `gebiet-*.png`, `rev-08/spiel/` |
| 13 | Innenhof 1345–1393 in 30 an Treppe, Klippen und Wiese, Sandfläche 1927 in 55, 60, 61, 63 | bestanden in `rev-11` | R4, `rev-11/kontakte/hof.png`, `rand-*.png`, `rev-11/spiel/` |
| 14 | Wasser und Pfosten 1696, 1311, 926 an Ufer 732, offenem Wasser und Brücke in 21, 29, 45 | bestanden in `rev-09` | R5, `rev-09/kontakte/wasser-*.png`, `rev-09/spiel/` |
| 10 | Sandränder, Büsche, Skelette, Klippenschatten und Höhlenkopf am orangen Wüstensand in 48, 49, 56, 57 | bestanden in `rev-10` | R6, `rev-10/kontakte/wueste-*.png`, `rev-10/spiel/` |

## Prüfstand rev-11

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-11/pack-check.json`, 1.753 Einträge, 34.029.568 von 50.331.648 Byte |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-11/native-test.log`, 23 Validator-Tests, `rev-11/build.log` |
| Unveränderter Bestand | bestanden | Vergleich aller 3.752 Map16-Typen mit `rev-10`: 37 neue und 17 angeglichene Kacheln, sonst nichts geändert |
| Kontaktvorschau | bestanden | `rev-11/kontakte/hof.png`, `gebiet-30.png`, `-31`, `-38`, `-39`, `-40`, `rand-55.png`, `-60`, `-61`, `-63` |
| Im Spiel, Stand | bestanden | `rev-11/spiel/Fit/01-…png` bis `10-…png`: fünfmal 30, dazu 38, 55, 63, 61, 60 |
| Im Spiel, Bewegung | bestanden | `rev-11/spiel/Fit/strecke.mp4`, `folge.png` |
| Skalierungsmodi | bestanden | Innenhof 30 und Sand in 55 in `rev-11/spiel/Integer/` und `rev-11/spiel/Fill/` |
| Nicht im Spiel gesehen | offen | Angeglichene Kacheln in 31, 39 und 40 (nur Vorschau), 48, 53 und 56 (weder Vorschau noch Spiel). Kein echtes Gerät. |

Erzeugt mit `rev-11/innenhof.py <test.dylib> --apply`, wiederholbar, weil es immer von `rev-11/vorlagen/` ausgeht. Angeschnittene Platten sind die Rosette 1338, begrenzt auf die Steinfläche des Originals. Gebäude und Säulenreste (1370–1384, 1323, 1399, 1400) sind aus dem Original vergrößert und geglättet, weil es kein HD-Vorbild gibt. Der Grasboden im ganzen Palastgebiet (30, 31, 38, 39) hat jetzt den Ton von 742, vorher mischten sich zwei Grüntöne. 1927 hat im Original dieselbe Sandgrafik wie 198 und nutzt nun dessen Bild. Testbuild `rev-11/Moon-Pearl-HD-0.3.0-hd.preview.47.apk` (Versionscode 371), Strecke `rev-11/spiel/tour29.py`.

## Prüfstand rev-10

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-10/pack-check.json`, 1.716 Einträge, 33.423.360 von 50.331.648 Byte |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-10/native-test.log`, 23 Validator-Tests, `rev-10/build.log`. Neu: `TestDesertVariants` und `TestAreaAtTile` |
| Unveränderter Bestand | bestanden | Vergleich aller 3.752 Map16-Typen mit `rev-09` ohne Gebietswahl: 41 neue Kacheln, die Bilder von 766, 1343, 1832 und 1890 sind pixelgleich, sonst nichts geändert |
| Im Spiel, Stand | bestanden | `rev-10/spiel/Fit/02-…png` bis `09-…png` für die Wüste, `01-47-…png` als Gegenprobe: Die Wiese bleibt olivgrün. Der letzte Halt (56 Süd) endete mit Game Over; dafür gilt `spiel/vor-kamera/Fit/10-56-sued-…png` mit denselben Kacheln |
| Im Spiel, Bewegung | bestanden | `rev-10/spiel/Fit/strecke.mp4`, `folge.png` mit dem Wechsel von 58 in die Wüste. Beide Gebiete behalten beim Scrollen ihren Boden, die Grenze ist kurz als gerade Linie zu sehen |
| Skalierungsmodi | bestanden | 57 und 48 in `rev-10/spiel/Integer/` und `rev-10/spiel/Fill/` |

Erzeugt mit `rev-10/wueste.py <test.dylib> --apply`: Wo das Original olivgrünen Boden zeigt, liegt der Sand von 1767 an gleicher Stelle, Schatten und Umrisse behalten ihre Helligkeit. Skelette und Höhlenkopf 1711–1715, 1717, 1718 sind teils aus dem Original vergrößert, weil es kein HD-Vorbild gibt.

Auswahl im Code (`hd_tile_layer.c`): `HdTile_DesertVariant` tauscht Kachel n gegen 20000 + n, wenn sie in 48, 49, 56 oder 57 liegt. Das Gebiet folgt aus der Weltposition der Kachel (`HdTile_AreaAtTile`), nicht aus der Gebietsnummer des Spiels: Diese springt schon zu Beginn des Scrollens um, in der ersten Runde wurden dadurch Ränder in 58 kurz orange (`spiel/vor-kamera/`). Die Kameraposition liefert der neue Patch `patches/zelda3/0027-android-hd-tile-camera.patch`. Im Manifest muss n vor 20000 + n stehen, weil der erste Eintrag die Kartenwörter erhält. IDs ab 10000 belegt Links Haus.

Testbuild `rev-10/Moon-Pearl-HD-0.3.0-hd.preview.46.apk` (Versionscode 370), Strecke `rev-10/spiel/tour28.py`. Bei deutscher Systemsprache scheitert das Anwenden der Patches in CMake, weil es die Git-Meldung „Applied patch“ erwartet. Dann mit `LC_ALL=C LANGUAGE=en` bauen.

## Prüfstand rev-09

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-09/pack-check.json`, 1.569 Einträge, 31.014.912 von 50.331.648 Byte |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-09/native-test.log`, 23 Validator-Tests, `rev-09/build.log` |
| Unveränderter Bestand | bestanden | Vergleich aller 3.752 Map16-Typen mit `rev-08`: nur 926, 1311 und 1696 geändert |
| Im Spiel, Stand | bestanden | `rev-09/spiel/Fit/01-…png` bis `04-…png`: 21, 29, zweimal 45 |
| Im Spiel, Bewegung | bestanden | `rev-09/spiel/Fit/strecke.mp4`, `folge.png` |
| Skalierungsmodi | bestanden | 29 und 45 in `rev-09/spiel/Integer/` und `rev-09/spiel/Fill/`. Die erste Runde in Füllen geriet bei 45 in das Sondergebiet unter der Brücke (`spiel/verworfen/`) und ist mit `tour27b.py` wiederholt |

Erzeugt mit `rev-09/wasser.py <test.dylib> --apply` aus fertigen HD-Vierteln: 1696 ist im Original offenes Wasser und nutzt 717, 1311 verbindet den Ufersaum 732 mit dem Pfosten 761, 926 den Pfosten 761 mit 717. Die Kacheln stehen in `IsPrebalanced` (`hd_tile_layer.c`). Testbuild `rev-09/Moon-Pearl-HD-0.3.0-hd.preview.44.apk` (Versionscode 368), Strecke `rev-09/spiel/tour27.py`.

## Prüfstand rev-08

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-08/pack-check.json`, 1.569 Einträge, 31.014.912 von 50.331.648 Byte |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-08/native-test.log`, 23 Validator-Tests, `rev-08/build.log` |
| Unveränderter Bestand | bestanden | Vergleich aller 3.752 Map16-Typen mit `rev-07`: 29 neue Kacheln, dazu 825, 832, 837 als automatische Spiegelbilder von 195, 203, 205; 4 angeglichene (536, 538, 552, 553), sonst nichts geändert |
| Im Spiel, Stand | bestanden | `rev-08/spiel/Fit/01-…png` bis `10-…png`: dreimal 23, dreimal 21, zweimal 55, zweimal 54 |
| Im Spiel, Bewegung | bestanden | `rev-08/spiel/Fit/strecke.mp4`, `folge.png` |
| Skalierungsmodi | bestanden | 23 (drei Punkte) in `rev-08/spiel/Integer/` und `rev-08/spiel/Fill/` |
| Nicht im Spiel gesehen | offen | Dieselben Kacheln in weiteren Gebieten, vor allem 569, 214 und der Grasschatten 536, 538. 22 und 40 nur als Vorschau `rev-08/kontakte/gebiet-22-0.png`, `gebiet-40-0.png` ganz geprüft. |

Erzeugt mit `rev-08/einzel.py <test.dylib> --apply`. Je Viertel sucht das Skript fertige HD-Viertel mit gleichem Zeichen und gleicher Palette und nimmt die Kombination mit dem kleinsten Farbsprung zu den Nachbarn (`rev-08/auswahl.txt`). 2485, 2491, 2493, 2494, 536 und 538 sind danach von Hand festgelegt. Sieben Viertel ohne Vorbild (in 203, 205 zweimal, 923, 1317, 1870, 3037) sowie die grünen Steine 550–553 und der Pflock 569 sind nach dem Original mit glatten Konturen gezeichnet. Die Kacheln stehen in `IsPrebalanced` (`hd_tile_layer.c`). Gebiete 21, 23, 54 und 55 enthalten damit keine klassische Karten-Kachel mehr. Testbuild `rev-08/Moon-Pearl-HD-0.3.0-hd.preview.43.apk` (Versionscode 367), Strecke `rev-08/spiel/tour26.py`.

## Prüfstand rev-07

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-07/pack-check.json`, 1.540 Einträge, 30.539.776 von 50.331.648 Byte |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-07/native-test.log`, 23 Validator-Tests, `rev-07/build.log` |
| Unveränderter Bestand | bestanden | Vergleich aller 3.752 Map16-Typen mit `rev-06`: 6 neue Kacheln, sonst nichts geändert |
| Im Spiel, Stand | bestanden | `rev-07/spiel/Fit/`: 23, 21, 63, 62, 54. 55 im Stand in `rev-07/spiel/Fill/07-55-…png`; der Fit-Halt `03-55` liegt noch in 47 und zeigt den Sockel nicht |
| Im Spiel, Bewegung | bestanden | `rev-07/spiel/Fit/strecke.mp4`, `folge.png`, darin auch 55 |
| Skalierungsmodi | bestanden | 63 in `rev-07/spiel/Integer/` und `rev-07/spiel/Fill/`, 55 zusätzlich in `Fill/` |
| Nicht im Spiel gesehen | offen | Dieselben Kacheln in 3, 7, 11, 18, 29, 41 und 53 |

Erzeugt mit `rev-07/sockel.py <test.dylib> --apply`. Der Treppenkopf besteht aus den fertigen HD-Vierteln von 364, 388 und 389. Der Sockel folgt den Formen des Originals mit geglätteten Konturen, in den Farben der grünen Felsen 2949–2966; das Wasser darunter stammt aus 732 und trägt einen weichen Schatten. Die Kacheln stehen in `IsPrebalanced` (`hd_tile_layer.c`). Gebiete 62 und 63 enthalten damit keine klassische Karten-Kachel mehr. Testbuild `rev-07/Moon-Pearl-HD-0.3.0-hd.preview.42.apk` (Versionscode 366), Strecke `rev-07/spiel/tour25.py`.

## Prüfstand rev-06

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-06/pack-check.json`, 1.534 Einträge, 30.441.472 von 50.331.648 Byte |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-06/native-test.log`, 23 Validator-Tests, `rev-06/build.log` |
| Unveränderter Bestand | bestanden | Vergleich aller 3.752 Map16-Typen mit `rev-05`: 11 neue Kacheln, 3 angeglichene (907, 1346, 1642), sonst nichts geändert |
| Im Spiel, Stand | bestanden | `rev-06/spiel/Fit/01-…png` bis `06-…png`: zweimal 23, 47, 63, 62, 61 |
| Im Spiel, Bewegung | bestanden | `rev-06/spiel/Fit/strecke.mp4`, `folge.png` |
| Skalierungsmodi | bestanden | 47 und 63 in `rev-06/spiel/Integer/` und `rev-06/spiel/Fill/` |
| Nicht im Spiel gesehen | offen | Die angeglichenen 907, 1346, 1642 kommen auch in 20, 38–40, 50, 53, 56 und 58 vor. |

Erzeugt mit `rev-06/spitzen.py <test.dylib> --apply` aus fertigen HD-Vierteln, meist gespiegelt von der anderen Klippenseite. Ausnahme: Das Viertel oben rechts von 2486 hat kein passendes HD-Vorbild und ist aus dem Original vergrößert, mit den Farben der Nachbarkacheln. Die Kacheln stehen in `IsPrebalanced` (`hd_tile_layer.c`). Testbuild `rev-06/Moon-Pearl-HD-0.3.0-hd.preview.41.apk` (Versionscode 365), Strecke `rev-06/spiel/tour24.py`.

## Prüfstand rev-05

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-05/pack-check.json`, 1.523 Einträge, 30.261.248 von 50.331.648 Byte |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-05/native-test.log`, 23 Validator-Tests, `rev-05/build.log` |
| Unveränderter Bestand | bestanden | Vergleich aller 3.752 Map16-Typen mit `rev-04`: 20 neue Kacheln, dazu 1890 als Spiegelbild (ein Block in 56), 12 angeglichene Ränder, sonst nichts geändert |
| Im Spiel, Stand | bestanden | `rev-05/spiel/Fit/01-…png` bis `08-…png`: 23, 47, 55, zweimal 63, 62, 61, 60 |
| Im Spiel, Bewegung | bestanden | `rev-05/spiel/Fit/strecke.mp4`, `folge-47-55-63.png`, `folge-62-60-57.png` |
| Skalierungsmodi | bestanden | 47 und 63 in `rev-05/spiel/Integer/` und `rev-05/spiel/Fill/` |
| Wüste | fehlgeschlagen | `rev-05/spiel/Fit/09-57-…png`, siehe R6. 48, 49 und 56 nur in der Vorschau. |

Erzeugt mit `rev-05/sandrand.py <test.dylib> --apply` aus den grünen HD-Gegenstücken mit denselben Zeichen, umgefärbt auf den Boden von 742. Die Kacheln stehen in `IsPrebalanced` (`hd_tile_layer.c`). Testbuild `rev-05/Moon-Pearl-HD-0.3.0-hd.preview.40.apk` (Versionscode 364), Strecke `rev-05/spiel/tour23.py`. Beim Start in 31 nicht zuerst nach Norden laufen, dort liegt die Tür des Ostpalasts.

## Prüfstand rev-04

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-04/pack-check.json`, 1.503 Einträge, 29.933.568 von 50.331.648 Byte |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-04/native-test.log`, 23 Validator-Tests, `rev-04/build.log` |
| Unveränderter Bestand | bestanden | Vergleich aller 3.752 Map16-Typen mit `rev-03`: neu nur die 16 Klippenkacheln, sonst nichts geändert |
| Kontaktvorschau | bestanden | `rev-04/kontakte/klippe-*.png`: 2, 23, 30, 46, 47, 50, 54, 55, 56, 59, 62, 63 |
| Klippen im Spiel, Stand | bestanden | `rev-04/spiel/Fit/01-…png` bis `10-…png`: 30, 23, 47, 55, 63, 62, 54, 46, 59, 50 |
| Klippen im Spiel, Bewegung | bestanden | `rev-04/spiel/Fit/strecke.mp4`; einzeln angesehen sind `folge-47-55-63.png` und `folge-62-54-46.png`. Link stirbt in 63 durch Gegner und wird wiederbelebt. |
| Skalierungsmodi | bestanden | 30 und 47 in `rev-04/spiel/Integer/` und `rev-04/spiel/Fill/` |
| Nicht im Spiel gesehen | offen | 2 und 56 (nur Vorschau), 31, 37 und 53 (weder Vorschau noch Spiel) |

Erzeugt mit `rev-04/klippen.py <test.dylib> --apply`. Die Kacheln stehen in `IsPrebalanced` (`hd_tile_layer.c`). Testbuild `rev-04/Moon-Pearl-HD-0.3.0-hd.preview.39.apk` (Versionscode 363), Strecke `rev-04/spiel/tour22.py`. Die Vorschau ergänzt fehlende Tilesets aus `kAuxTilesets`, damit lassen sich auch 23, 30 und 56 rechnen.

## Prüfstand rev-03

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-03/pack-check.json`, 1.487 Einträge, 29.671.424 von 50.331.648 Byte |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-03/native-test.log`, 23 Validator-Tests, `rev-03/build.log` |
| Unveränderter Bestand | bestanden | Vergleich aller 3.752 Map16-Typen mit `rev-02`: neu nur die fünf Graskacheln, sonst nichts geändert |
| Gras im Spiel, Stand | bestanden | `rev-03/spiel/Fit/01-…png` bis `06-…png`: 55, zweimal 63, 62, zweimal 60 |
| Gras im Spiel, Bewegung | bestanden | `rev-03/spiel/Fit/strecke.mp4`, `folge-55-63.png`, `folge-60.png` |
| Skalierungsmodi | bestanden | 55 und 63 in `rev-03/spiel/Integer/` und `rev-03/spiel/Fill/` |

Erzeugt mit `rev-03/gras.py <test.dylib> --apply`. Die Kacheln stehen in `IsPrebalanced` (`hd_tile_layer.c`). Testbuild `rev-03/Moon-Pearl-HD-0.3.0-hd.preview.38.apk` (Versionscode 362), Strecke `rev-03/spiel/tour21.py`.

## Prüfstand rev-02

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-02/pack-check.json`, 1.482 Einträge |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-02/native-test.log`, 23 Validator-Tests, `rev-02/build.log` |
| Unveränderter Bestand | bestanden | Vergleich aller 3.752 Map16-Typen: geändert nur 804–808, 928, 933 und 1697 |
| Ufer in der PNG-Vorschau | bestanden | `rev-02/kontakte/ufer-15.png`, `-18`, `-29`, `-35`, `-36`, `-45`, `-55`, `-61` |
| Ufer im Spiel, Stand | bestanden | `rev-02/spiel/Fit/01-…png` bis `07-…png`: 23, 15, 29, 35, 45 und zweimal 55 |
| Ufer im Spiel, Bewegung | bestanden | `rev-02/spiel/Fit/strecke.mp4`, `folge-35-45.png`, `folge-55.png` |
| Skalierungsmodi | bestanden | 55 in `rev-02/spiel/Integer/` und `rev-02/spiel/Fill/` |

Erzeugt mit `rev-02/saum.py <test.dylib> --apply`, Ausgangsstand in `rev-02/vorlagen/`. Die Kacheln stehen in `IsPrebalanced` (`hd_tile_layer.c`). Testbuild `rev-02/Moon-Pearl-HD-0.3.0-hd.preview.37.apk` (Versionscode 361), Strecke `rev-02/spiel/tour20.py`. In 21, 22, 27, 28 und weiteren Gebieten mit 805 und 807 nicht im Spiel geprüft.

## Prüfstand rev-01

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-01/pack-check.json`, 1.482 Einträge |
| Kontaktfälle in der PNG-Vorschau | fehlgeschlagen | R1 bis R4, rechnerische Kantenliste `kontakte/tonspruenge.txt` (enthält auch gewollte Schattenkanten) |
| Spielansicht im Stand | fehlgeschlagen | 15 Aufnahmen `rev-01/spiel/Fit/01-…png` bis `15-…png`, Befunde R1 bis R4 |
| Spielansicht in Bewegung | bestanden | Kein Flackern und keine Lücke gesehen: `spiel/Fit/strecke-a.mp4`, `strecke-b.mp4`, `strecke-fels-55.mp4`, `folge-23-senkrecht.png`, `folge-23-waagerecht.png`, `folge-55.png`, `folge-60.png`, `folge-63.png`. In `strecke-b.mp4` stirbt Link in 63 und wird wiederbelebt. |
| Skalierungsmodi | bestanden | Keine zusätzlichen Fehler in 23, 55, 60, 63: `spiel/Integer/`, `spiel/Fill/`. Die Befunde sind in allen Modi gleich. |
| Animationszustände | entfällt | Wasserfälle sind in `fluss-15` geprüft. |

## Befunde

| Fall und Weltkoordinate | Beobachtung | Auswirkung und nächste Aktion |
|---|---|---|
| R1 – **behoben in rev-02** | HD-Kacheln 804–808, 928, 933 und 1697 trugen dunkles Wasser (etwa 40/79/136), das an den hellen Nachbarn 767, 768, 921, 922, 772 abbrach (55 bei 3743/3364 und 3896/3504). | Wasser liegt jetzt auf dem gemeinsamen Ton 56/123/172, Wellen, Schaum und Fels sind unverändert. |
| R2 – **behoben in rev-03** | Das trockene hohe Gras 1932, 1933, 3040–3042 war klassisch und stand als dunkle Fläche in der HD-Wiese. | Aus HD-Vierteln von 742 und 748 zusammengesetzt, die dieselben Map8-Wörter haben. Auch in 62 verwendet. |
| R3 – **behoben in rev-04** | Klippenoberkanten 1359 und 1873 waren schwarze Streifen, die Schrägen 265 und 268 klassisch. | Aus HD-Vierteln mit gleichen Map8-Zeichen zusammengesetzt, dazu zwölf Endstücke derselben Klippen. Einzige Ausnahme: das obere rechte Sandviertel von 1840 stammt aus derselben Zeichnung mit anderer Palettennummer. Sand und brauner Schatten sind bei 265, 268, 1840, 1917, 1918 auf einen Ton gebracht. |
| R4 – Einzelkacheln, **behoben in rev-05 bis rev-11** | Büsche und Sandränder in `rev-05`, Klippenspitzen und Treppenseiten in `rev-06`, Treppenkopf und Sockel in `rev-07`, Einzelstücke und Grasschatten in `rev-08`, Innenhof 30 und Sandfläche 1927 in `rev-11`. | Erledigt. |
| R5 – Wasser neben der Brücke in 45 (2896/2816 bis 2864), **behoben in rev-09** | HD-Kacheln 1696, 1311 und 926 hatten dunkles Wasser mit Blockkanten. 1311 und 926 kommen auch in 29 vor, 926 dazu in 21. | Erledigt. Nebenbefund: Nördlich der Holzbrücke in 29 sind 25 Kacheln noch klassisch (1098, 1100, 1287, 1288, 1290–1310), das Wasser dort ist dunkler. |
| R6 – Sandränder in der Wüste 48, 49, 56, 57, **behoben in rev-10** | Das Spiel nutzt dort dieselben Randkacheln wie in der trockenen Wiese, der olivgrüne Boden stand als Kasten im orangen Sand. | Zweite Fassung mit orangem Boden, vom Code nach Gebiet gewählt. In den vier Gebieten liegt keine klassische Kartenkachel mehr. |
| Gebiete 23 und 30 | Exporter kennt ihre Zusatzblätter (Themen 41 und 37) nicht. | Für die Vorschau in `rev-04/klippen.py` umgangen, das die Tabelle aus `kAuxTilesets` ergänzt. `scripts/hd_export_assets.py` ist unverändert. |
| Fremder Kartenstreifen am linken Rand in 46 | Beim Übergang von 54 nach 46 steht kurz ein Klippenblock links neben der Gebietsgrenze, im Stand ist dort Schwarz. Ähnlich wie der Streifen in 29. | `rev-04/spiel/Fit/folge-62-54-46.png`, fünfte Reihe rechts. Ursache nicht untersucht. |
| Echtes Gerät | Nicht getestet. | Offen, kein bekannter Fehler. |
