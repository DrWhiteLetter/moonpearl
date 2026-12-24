# HD-Kachelcharge Ruine und grüne Felsen

- **Ziel und Umfang** – Ruine am Teich (Gebiet 59) und grüne Felsblöcke (Gebiete 51, 52, 55, 59, 60) der Lichtwelt, dazu drei Kacheln des Erdflecks in 51.
- **Revision** – `rev-01`, baut auf `flachwasser` `rev-02` auf. Belege unter `build/hd-batches/ruine-felsen/rev-01/`, Paket unter `app/src/main/assets/hd-pack/`.
- **Status** – abgenommen
- **Nächster Schritt** – Keiner in dieser Charge. Restpunkte stehen unten.

## Eingaben und Ausgabe

| Feld | Eintrag |
|---|---|
| Vorlagen und Kachel-IDs | `rev-01/vorlagen/`, aus `zelda3_assets.dat` erzeugt. Neu (48): Felsen 2949–2954, 2957, 2958, 2960–2966, 3035, 3083, 3085; Erdfleck 2955, 2956, 2959; Ruine 3055–3081. |
| Raster, Platzierung und Stilreferenz | Map16-Block 64 × 64 px. Stilreferenz: HD-Statuen 1659–1671, Farben je Originalton gemessen. |
| Bildauftrag, Modell und verfügbare Parameter | Ohne Bild-KI, gezeichnet mit `rev-01/stein.py <test.dylib> --apply`: Konturen der klassischen Karte geglättet, Stein mit weichem Verlauf und leichter Körnung. |
| Kandidatenpaket und Vergleichsbilder | `app/src/main/assets/hd-pack/` (1.418 Einträge), `rev-01/kontakte/`, Ausgangslage `rev-01/vorlagen/gebiet-*-vorher.png` |
| Spielstand oder Einstieg, Kamerapunkt und Laufstrecke | Kapitel 2, Cheat „durch Wände gehen“, Anlauf `spiel/hin.py`, Strecke `spiel/tour3r.py`: 2230/3270, 1890/3480, 1960/3740, 1990/3880, 2230/3790 |
| Build, Anzeigegröße und Skalierungsmodi | `rev-01/Moon-Pearl-HD-0.3.0-hd.preview.32.apk` (Versionscode 356), AVD `MoonPearlQA`, 2400 × 1080, Modi Einpassen, Ganzzahlig, Füllen |

Die Kacheln stehen in `IsPrebalanced` (`hd_tile_layer.c`), damit die Farbkorrektur beim Laden den Stein nicht verschiebt.

## Kontaktfälle

| Fall | Kacheln, Kanten und Spiegelung | Verlauf | Vorschau |
|---|---|---|---|
| 01 | Ruine: Mauerring, Tafel, Eingang, Stufen | bestanden | `kontakte/ruine-59.png` |
| 02 | Ruine an Ufer 713, 752 und tiefem Wasser 717 | bestanden | `kontakte/ruine-59.png` |
| 03 | Felsen in allen vorkommenden Umrissen an Wiese und hohem Gras | bestanden | `kontakte/felsen-51.png`, `felsen-52.png`, `felsen-60.png`, `fels-55.png` |
| 04 | Erdfleck 2955, 2956, 2959 an vorhandenen HD-Rändern | bestanden | `kontakte/felsen-51.png` |

## Prüfstand dieser Revision

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-01/pack-check.json`, 1.418 Einträge, 27.918.336 von 33.554.432 Byte |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-01/native-test.log`, 22 Validator-Tests, `rev-01/build.log` |
| Unveränderter Bestand | bestanden | Gegenüber `flachwasser` `rev-02` ist keine bereits belegte Kachel verändert. Neu belegt sind die 48 IDs und ihre Varianten 3555–3558 und 3560. |
| Spielansicht im Stand | bestanden | `rev-01/spiel/Fit/01-…png` bis `05-…png` (Gebiete 51, 52, 59, 60) |
| Spielansicht in Bewegung | bestanden | `rev-01/spiel/Fit/strecke.mp4`, `folge.png` |
| Skalierungsmodi | bestanden | Gebiete 51 und 59: `rev-01/spiel/Integer/`, `rev-01/spiel/Fill/` |

## Befunde und Restpunkte

| Fall oder Bildkoordinate | Beobachtung | Auswirkung und nächste Aktion |
|---|---|---|
| Kleiner achteckiger Block in 51 und 60 | Vorhandene HD-Kacheln, kräftigeres Türkis als Statuen und Felsen. | Bestand, bei Bedarf farblich angleichen. |
| Fels in 55, echtes Gerät | Nur in der PNG-Vorschau beziehungsweise nicht geprüft. | Offen, kein bekannter Fehler. |
| Trockenes Gras in 60 | Einzelne klassische Kacheln als dunklere Quadrate. | Außerhalb des Umfangs, eigene Charge. |
