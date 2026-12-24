# HD-Kachelcharge Schlossmauern – Nachprüfung

- **Ziel und Umfang** – Vorhandene HD-Kacheln nach der jüngsten Korrektur von Mauerlinien und Schatten prüfen.
- **Revision** – `rev-06`: `rev-05` plus Korrekturen an Beckenschatten, Mauerecken und Beckenrand, nicht committet. Belege unter `build/hd-batches/schlossmauern-qa/rev-06/`, Paket unter `app/src/main/assets/hd-pack/`.
- **Status** – abgenommen
- **Nächster Schritt** – Keiner in dieser Charge. Änderungen committen, sobald gewünscht. Restpunkte stehen unter „Prüfstand rev-06“.

## Eingaben und Ausgabe

| Feld | Eintrag |
|---|---|
| Vorhandene QA-Aufnahmen | `build/qa-schloss/` |
| Lokaler Preview-Build | `build/qa-schloss/Moon-Pearl-HD-0.3.0-hd.preview.23.apk`. Das enthaltene `hd-pack` ist mit `ea8fac5` identisch, Prüfsumme stimmt. |
| Belege dieser Prüfung | `build/hd-batches/schlossmauern-qa/ea8fac5/kontakte/` und `…/ea8fac5/spiel/` |
| Einstieg | Kapitel 2 (Start am Ostpalast), Cheat „durch Wände gehen“, nach Westen zum Schloss (Gebiet `0x1b`) |
| Kamerapunkte (Link x/y) | 2476/1656, 2380/1790, 2230/1790, 1960/1640, 1800/1890, 1800/1990, 1790/2190, 2048/2170, 2180/2200 |
| Laufstrecken | `spiel/strecke-1.mp4` (Osthof, Fassade, Innenhof, Westmauer) und `spiel/strecke-2.mp4` (Westmauer, Südtor), abgelaufen mit `spiel/tour1.py` und `spiel/tour2.py` |
| Build und Anzeige | Preview 23, AVD `MoonPearlQA` mit Host-GPU, 2400 × 1080, 18:9, Shader `diorama-hd`, HD-Welt und HD-Figuren an, ca. 60 Bilder/s |

## Prüfstand rev-06

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-06/pack-check.json`, 1.352 Einträge |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-06/native-test.log`, `rev-06/build.log`, Validator-Tests am 24.12.2026 |
| Kontaktfälle in der PNG-Vorschau | bestanden | B6 bis B8 behoben: `rev-06/kontakte/schatten-*-spiel.png`, `bewuchs-spiel.png`, `innenecke-spiel.png`, `turm-*-spiel.png`, `oeffnung-*-spiel.png`. Alle Anordnungen ohne geänderte Kacheln sind pixelgleich mit `rev-05`. |
| Spielansicht im Stand | bestanden | `rev-06/spiel/01-…png` bis `05-…png` |
| Spielansicht in Bewegung | bestanden | Kein Flackern und keine Lücke: `rev-06/spiel/folge-becken-o.png`, `folge-becken-w.png`, `folge-beckenrand.png`, `strecke-restkanten.mp4` |
| Skalierungsmodi | bestanden | Einpassen (oben), Ganzzahlig `rev-06/spiel/Integer/`, Füllen `rev-06/spiel/Fill/`, jeweils Stand und Bewegung auf der Strecke von `tour8.py` |

Geprüft mit `rev-06/Moon-Pearl-HD-0.3.0-hd.preview.28.apk` (Versionscode 352), Anzeige wie oben. Pfade relativ zu `build/hd-batches/schlossmauern-qa/`.

**Umsetzung:** `ContextVariant` (vorher `ParapetEnd`) wählt nach dem Block darunter die Einträge 4135, 4208 und 4534. Sie nutzen die PNGs von 1135, 1208 und 1534, nur der Schatten läuft anders aus. `PaintCornerShade` ersetzt den gemalten Busch durch das Schattenprofil der geraden Mauer. `JoinWallTurn` übernimmt die obere Hälfte der Ecken von 1102 und 1181. `ComposeRearParapet` beendet die Brüstung auf der Linie der Ecken. `LiftOpeningCoping` hebt 1161 und 1162 um zwei Pixel. Die Südtor-Ecke 1560 ist mit `rev-06/suedtor.py` neu erzeugt. Quellstand und Manifest davor liegen als `rev-06/hd_tile_layer-rev-05.c` und `rev-06/manifest-rev-05.json` bei.

**Restpunkte:** Der Turmschatten auf dem Weg nördlich des Südtors (1533) beginnt mit einer geraden Oberkante. Mittelbau, Emblem und das geschlossene Tor sind nur im Modus Einpassen im Spiel geprüft. Klassische Vergleichsaufnahmen aus dem Spiel, die Gebiete 43 und 44 und ein echtes Gerät sind nicht geprüft.

## Prüfstand rev-05

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-05/pack-check.json`, 1.349 Terrain-Kacheln |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-05/native-test.log`, `rev-05/build.log`, Validator-Tests am 24.12.2026 |
| Kontaktfälle in der PNG-Vorschau | fehlgeschlagen | B2 behoben: `rev-05/kontakte/zoom-suedtor.png` (geschlossen), `zoom-offen.png`, `zoom-pfeiler.png`. Offen sind B6, B7, B8. |
| Spielansicht im Stand | fehlgeschlagen | B2 behoben: `rev-05/spiel/01-…png` bis `04-…png`, Tor geschlossen und offen. Offen sind B6, B7, B8. |
| Spielansicht in Bewegung | fehlgeschlagen | Kein Flackern und keine Lücke an Tor und Pfeilern: `rev-05/spiel/folge-tor-zu.png` (waagerecht), `folge-tor-offen.png` und `folge-pfeiler.png` (senkrecht), je acht Bilder, `strecke-tor-zu.mp4`, `strecke-tor-offen.mp4`. Offen sind B6, B7, B8. |

Geprüft mit `rev-05/Moon-Pearl-HD-0.3.0-hd.preview.27.apk` (Versionscode 351), Anzeige wie oben. Das geschlossene Tor wurde in Kapitel 2 über das Ereignis-Bit im Arbeitsspeicher hergestellt, nicht mit einem Spielstand vom Spielanfang. Pfade relativ zu `build/hd-batches/schlossmauern-qa/`.

**Umsetzung:** `rev-05/suedtor.py` setzt Mauerecken, Boden und Mauerwerk aus HD-Spendern zusammen (1106, 1108, 1111, 1113, 1121, 1122, 1168, 1173, 1174, 1204, 1205) und zeichnet Platte, Lampen, Laibung, Fallgitter und Pfeiler neu. Der Durchgang 3518–3523 ist der abgedunkelte Weg aus 1198, 1202 und 1557. `IsPrebalanced` nimmt die 27 Kacheln von der zweiten Laufzeitkorrektur aus. Die bisherigen 1.322 Manifesteinträge sind unverändert. Quellstand und Manifest davor liegen als `rev-05/hd_tile_layer-rev-04.c` und `rev-05/manifest-rev-04.json` bei.

## Prüfstand rev-04

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-04/pack-check.json`, 1.322 Terrain-Kacheln |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-04/native-test.log`, `rev-04/build.log`, Validator-Tests am 24.12.2026 |
| Kontaktfälle in der PNG-Vorschau | fehlgeschlagen | B3 behoben: `rev-04/kontakte/zoom-mittelbau.png`, `zoom-balkone.png`. Offen sind B2, B6, B7, B8. |
| Spielansicht im Stand | fehlgeschlagen | B3 behoben: `rev-04/spiel/01-…png` bis `03-…png`. Offen sind B2, B6, B7, B8. |
| Spielansicht in Bewegung | fehlgeschlagen | Kein Flackern und keine Lücke an Sockeln und Brüstung: `rev-04/spiel/folge-mittelbau.png` (waagerecht), `folge-balkon.png` (senkrecht, nur Sockel), je acht Bilder, `strecke-sockel.mp4`. Offen sind B2, B6, B7, B8. |

Geprüft mit `rev-04/Moon-Pearl-HD-0.3.0-hd.preview.26.apk` (Versionscode 350), Anzeige wie oben. Pfade relativ zu `build/hd-batches/schlossmauern-qa/`.

**Umsetzung:** `rev-04/sockel.py` setzt die Kacheln aus HD-Spendern zusammen: 1137 aus 1261, 1138 aus 1262, 1153 aus 1260, 1155 aus 1188, jeweils vor Boden 1136 mit neu gezogener Außenkontur, 1232 aus 1253 und 1233 aus 1254. `IsPrebalanced` (vorher `IsBalancedCorner`) nimmt sie von der zweiten Laufzeitkorrektur aus. `ParapetEnd` zeichnet die Wandblöcke 1111 und 1112 über 1117 als 1184 und über 1120 als 1253, damit die Zinnen links und rechts schließen. Das betrifft den Mittelbau und die beiden oberen Balkone. Die übrigen Paketkacheln sind unverändert. Quellstand und Manifest davor liegen als `rev-04/hd_tile_layer-rev-03.c` und `rev-04/manifest-rev-03.json` bei.

## Prüfstand rev-03

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-03/pack-check.json`, 1.316 Terrain-Kacheln |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-03/native-test.log`, `rev-03/build.log`, Validator-Tests am 24.12.2026 |
| Kontaktfälle in der PNG-Vorschau | fehlgeschlagen | B4 und B5 behoben: `rev-03/kontakte/zoom-becken.png`, `zoom-becken-s.png`, `zoom-becken-so.png`, `zoom-links.png`, `zoom-emblem.png`. Offen sind B2, B3, B6, B7. |
| Spielansicht im Stand | fehlgeschlagen | B4 und B5 behoben: `rev-03/spiel/01-…png` bis `06-…png`. Offen sind B2, B3, B6, B7. |
| Spielansicht in Bewegung | fehlgeschlagen | Kein Flackern und keine Lücke an den korrigierten Stellen: `rev-03/spiel/folge-becken.png`, `folge-kante.png` (Westseite), `folge-emblem.png` (je acht Bilder), `strecke-naehte.mp4`. Offen sind B2, B3, B6, B7. |

Geprüft mit `rev-03/Moon-Pearl-HD-0.3.0-hd.preview.25.apk` (Versionscode 349), Anzeige wie oben. Pfade relativ zu `build/hd-batches/schlossmauern-qa/`.

**Umsetzung:** `ComposeBasinCorner` baut 1207 und 1210 aus der geraden Wand (1134, 1167) auf und führt Kante und Konturen auf Gehrung an 1208 und 1209. Bei 1208, 1209 und 1534 reichen Pflaster und Wandkonturen jetzt bis an die Beckenkante. `BendInnerOutline` führt den Strich von 1166 und 1218 um zwei Pixel an 1122 und 1179 heran. `BalanceEmblem` setzt die acht Emblemkacheln auf die Farbe von 1136. Ein Vergleich aller geladenen Kacheln zeigt nur Änderungen an 1165, 1166, 1171, 1172, 1177, 1207–1210, 1218, 1235–1237, 1241 und 1534. Der Quellstand davor liegt als `rev-03/hd_tile_layer-rev-02.c` bei.

## Prüfstand rev-02

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-02/pack-check.json`, 1.316 Terrain-Kacheln |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-02/build.log`, native Tests am 24.12.2026 |
| Kontaktfälle in der PNG-Vorschau | fehlgeschlagen | B1 behoben: `rev-02/kontakte/zoom-ecken.png`, `aussen.png`, `zoom-mittelbau.png`. Sieben unbeteiligte Anordnungen sind pixelgleich mit `ea8fac5`. Offen sind B2 bis B5. |
| Spielansicht im Stand | fehlgeschlagen | B1 behoben: `rev-02/spiel/01-…png` bis `05-…png`. Offen sind B2 bis B5. |
| Spielansicht in Bewegung | fehlgeschlagen | An den neuen Ecken kein Flackern und keine Lücke gesehen: `rev-02/spiel/folge-no.png` (acht Bilder), `strecke-ecken.mp4`. Offen sind B2 bis B5. |

Geprüft mit `rev-02/Moon-Pearl-HD-0.3.0-hd.preview.24.apk` (Versionscode 348), Anzeige wie oben. Pfade relativ zu `build/hd-batches/schlossmauern-qa/`.

**Umsetzung:** `rev-02/ecken.py` setzt die Ecken aus den abgestimmten Kacheln 1102, 1139, 1144, 1178 und der Gegenseite 1181, 1217, 1219, 1220 zusammen, um einen halben Block versetzt. Neu gezeichnet ist nur der Mauerfuß (`0x1d34`, `0x1d7a`). `IsBalancedCorner` in `hd_tile_layer.c` nimmt die Ecken von der zweiten Laufzeitkorrektur aus. Das vorherige Manifest liegt als `rev-02/manifest-ea8fac5.json` bei.

## Prüfstand der Ausgangsrevision `ea8fac5`

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `build/hd-batches/schlossmauern-qa/ea8fac5/pack-check.json` |
| Native Kacheltests | bestanden | `hd_tile_layer_test` am 24.12.2026 mit aktuellem Quellstand |
| Kontaktfälle in der PNG-Vorschau | fehlgeschlagen | 8 Anordnungen unter `kontakte/`, B1 bis B4 |
| Spielansicht im Stand | fehlgeschlagen | `spiel/01-…png` bis `spiel/09-…png`, B1 bis B5 |
| Spielansicht in Bewegung | fehlgeschlagen | B1 bis B5 bleiben beim Scrollen sichtbar. Zusätzliche Fehler durch die Bewegung waren nicht zu sehen: `spiel/folge-*.png`, Stichprobe aus drei Folgen zu je acht Bildern, kein Flackern, keine aufreißenden Nähte. |

## Befunde

IDs sind Map16-Nummern. Positionen sind Gebiet (Spalte, Zeile) in 16er-Blöcken.

| Nr. | Kacheln und Ort | Beobachtung | Beleg |
|---|---|---|---|
| B1 – **behoben in rev-02** | 1103, 1104, 1107, 1109, 1110, 1114, 1115, 1124, Gegenseite 1222–1228 und 1231, dazu 1149 und 1234 am Mittelbau | Hatten keine HD-Kachel, Konturen und Farben sprangen. | vorher `kontakte/zoom-klein.png`, nachher `rev-02/kontakte/zoom-ecken.png` |
| B2 – **behoben in rev-05** | Südtor 1535–1540, 1542–1546, 1559–1565, Torpfeiler 1550, 1552, 1555 in Gebiet 35 und 36 | Keine HD-Kachel. Das ganze Tor stand klassisch zwischen HD-Mauern. Dazu fehlten 3518–3523 für den offenen Durchgang, die erst nach Zeldas Rettung geladen werden. | vorher `spiel/08-suedtor-2048-2170.png`, `spiel/09-tor-2180-2200.png`, nachher `rev-05/spiel/01-…png` bis `04-…png` |
| B3 – **behoben in rev-04** | Torsockel 1137, 1138 in Gebiet 27 und 28, dazu Wehrgang 1232, 1233 sowie Turmsockel 1153, 1155 | Keine HD-Kachel. Sockelkanten springen an der Blockoberkante, der Boden daneben ist etwas dunkler als 1136. | `spiel/zoom-B4-torsockel.png`, `spiel/04-klein-1960-1640.png` |
| B4 – **behoben in rev-03** | Obere Beckenecken 1207/1208 und 1209/1210, z. B. Gebiet 27 (12–13, 23) und (15–16, 23). Innenkante 1166/1122 und 1216/1218, z. B. Gebiet 27 (12, 28–29) und (16, 28–29) | Beckenrand: Farbe und Kontur springen an der senkrechten Blockgrenze. Innenkante: Der dunkle Strich endet an der waagerechten Blockgrenze und läuft versetzt und dünner weiter. | `kontakte/zoom-becken-oben.png`, `kontakte/zoom-links-boden.png`, `spiel/zoom-B1-becken-oben.png`, `spiel/zoom-B3-links-1166.png` |
| B5 – **behoben in rev-03** | Augen-Emblem 1165, 1171, 1172, 1177, 1235, 1236, 1237, 1241 um Gebiet 27/28, Zeilen 8–10 | Der Boden im Emblem ist heller als 1136, die Blöcke zeichnen sich als Rechtecke ab. Vermutung: Die IDs fehlen in `BalanceRampart`. | `spiel/folge-vertikal.png`, `spiel/04-klein-1960-1640.png` |
| B6 – **behoben in rev-06** | Beckenboden 1135 über 1136 und Streifen unter 1208 und 1534, z. B. Gebiet 35 (13–14, 4) und Gebiet 36 (17, 4) | Der Wandschatten endete mit einer geraden Kante an der Blockgrenze, weil die Korrektur den Nachbarblock nicht kannte. | vorher `rev-03/kontakte/zoom-becken-s.png`, nachher `rev-06/kontakte/schatten-s-spiel.png`, `schatten-so-spiel.png` |
| B7 – **behoben in rev-06** | Mauerecken über dem unteren Becken: Außenecke 1203, 1206, 1025, 1532, Innenecke 1204, 1205, 1529–1531, 1558 | Neben den Außenecken war der Mauerschatten als abgeschnittener Busch gemalt. An der Innenecke sprangen Steinfarbe und Unterkante der Brüstung. | vorher `rev-03/spiel/02-becken-o-2320-2112.png`, nachher `rev-06/kontakte/bewuchs-spiel.png`, `innenecke-spiel.png`, `bruestung-w-spiel.png` |
| B8 – **behoben in rev-06** | Beckenrand 1161, 1162 in Gebiet 27 und 28 | Die obere Mauerkante sprang an den Blockgrenzen neben der Öffnung um zwei Pixel. | vorher `rev-04/kontakte/zoom-balkone.png`, nachher `rev-06/kontakte/oeffnung-w-spiel.png` |

## Hinweise für die Fortsetzung

- `kontakte/render.py` erzeugt die Vorschauen aus den Paket-PNGs plus der Laufzeitkorrektur aus `hd_tile_layer.c`. Reine Paket-PNGs zeigen diese Korrekturen nicht. Die Liste aller Blöcke ohne HD-Kachel steht am Ende von `kontakte/render.log`.
- Sieben vorhandene Aufnahmen (`links`, `lang`, `tor`, `oben`, `klein`, `rechts`, `aus`) sind mit dem aktuellen Stand pixelgleich. `build/qa-schloss/becken.png` ist älter als die letzte Korrektur, dafür gilt `kontakte/becken-spiel.png`.
- Den Emulator mit `-gpu host` starten. Mit Software-Rendering lief das Spiel nur mit etwa 6 Bildern/s und taugte nicht für die Scrollprüfung.
- Bibliothek für `render.py`, aus `moonpearl/`: `cc -O2 -std=c11 -DHD_TILE_NO_GL -Iapp/src/main/cpp -dynamiclib app/src/main/cpp/hd_tile_layer.c build/qa-schloss/lookup.c -lm -o <test.dylib>`, danach `python3 …/kontakte/render.py <test.dylib>`.
- `spiel/steuerung.py` liest die Position über eine Speicheradresse (`A=`), die nach jedem Spielstart neu ermittelt werden muss. `rev-02/spiel/tour4.py` läuft die Ecken ab, `rev-03/spiel/tour5.py` die Nähte, `rev-04/spiel/tour6.py` die Sockel, `rev-05/spiel/tour7.py` Südtor und Pfeiler. `tour7.py` schaltet das Tor über Bit `0x20` in `save_ow_event_info[0x1b]` zu und auf, das wirkt beim nächsten Betreten des Gebiets. Beim Ablaufen neben den Türen bleiben, sonst betritt Link das Schloss. Vorher jeweils `tour3.py` starten.
- `spiel/flackern.py` ist wegen der 4,82-fachen Skalierung nicht aussagekräftig. Maßgeblich ist die Sichtprüfung der Einzelbildfolgen.
- `rev-06/spiel/tour8.py` läuft B6 bis B8 ab. Andere Skalierungsmodi über `ScalingMode = Integer` oder `Fill` unter `[Graphics]` in `zelda3.ini` der App einstellen, ohne Eintrag gilt `Fit`.
