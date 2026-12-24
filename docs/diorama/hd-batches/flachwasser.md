# HD-Kachelcharge Flachwasser, Grasufer und offenes Tiefwasser

- **Ziel und Umfang** – Grasufer und Flachwasser der Teiche in den Gebieten 52 (Statuenwiese) und 59 (Ruine am Teich) der Lichtwelt. Dieselben Kacheln kommen auch in 15, 51 und 60 vor. Fels (2949–2966) und Ruine (3055–3081) gehören nicht dazu.
- **Revision** – `rev-02`: `rev-01` plus geglättetes Tiefwasser. Belege unter `build/hd-batches/flachwasser/rev-01/` und `rev-02/`, Paket unter `app/src/main/assets/hd-pack/`.
- **Status** – abgenommen
- **Nächster Schritt** – Keiner in dieser Charge. Restpunkte stehen unten.

## Eingaben und Ausgabe

| Feld | Eintrag |
|---|---|
| Vorlagen und Kachel-IDs | `rev-01/vorlagen/`, aus `zelda3_assets.dat` erzeugt. Neu (18): 712, 713, 723, 731, 745, 746, 747, 752, 899, 2819–2823, 2967–2970. Neu gezeichneter Flachwasserrand (8): 710, 722, 727, 729, 735, 751, 758, 1698. Farblich angeglichen (3): 711, 730, 733. |
| Raster, Platzierung und Stilreferenz | Map16-Block 64 × 64 px. Stilreferenz: Wiese 52, Halme 893 und 900, Flachwasserton RGB 94/155/199. |
| Bildauftrag, Modell und verfügbare Parameter | Ohne Bild-KI, gezeichnet mit `rev-01/ufer.py <test.dylib> --apply`. |
| Kandidatenpaket und Vergleichsbilder | `app/src/main/assets/hd-pack/` (1.370 Einträge), `rev-01/kontakte/`, Ausgangslage `rev-01/vorlagen/teich-*-vorher.png` |
| Spielstand oder Einstieg, Kamerapunkt und Laufstrecke | Kapitel 2, Cheat „durch Wände gehen“, über 2900/1700 und 2900/3000 nach 2400/3330 (`spiel/hin.py`). Strecke `spiel/tour9.py`: 2270/3350, 2140/3400, 2030/3330, 1880/3330, 1880/3500, 1880/3730, 1780/3770, 1850/3900, 1980/3810 |
| Build, Anzeigegröße und Skalierungsmodi | `rev-01/Moon-Pearl-HD-0.3.0-hd.preview.30.apk` (Versionscode 354), AVD `MoonPearlQA`, 2400 × 1080, Modi Einpassen, Ganzzahlig, Füllen |

## Umsetzung

- Jedes Ufer trifft die Blockkanten bei Pixel 28 oder 36, wie im Original. Ecken sind Kurven, die dort in die geraden Ufer übergehen.
- `BalanceShallows` in `hd_tile_layer.c` bringt 711, 730 und 733 auf den gemeinsamen Flachwasserton. Die gezeichneten Kacheln stehen in `IsPrebalanced`.
- Bei `ow_water_shallow` (711) ist `anim_kind: water` entfernt. Der Shader legt damit ein festes Glanzmuster je Block, das auf dem Flachwasser Rechtecke zeigte. Die vier Animationsbilder laufen weiter.

## Prüfstand rev-02 (Tiefwasser)

**Umsetzung:** `LevelOpenWater` bringt die offenen Wasserkacheln 710, 717, 722, 726, 727, 728, 729, 735, 740, 751, 758, 761 und 1698 auf RGB 56/123/172. Wellen, Ringe und der flache Rand bleiben. Der dunkle Hof um einzelne Pfosten (761) läuft zum Blockrand aus. Bei `ow_water` (717) ist `anim_kind: water` entfernt, die vier Animationsbilder bleiben. Der Glanzeffekt im Shader wird damit von keiner Kachel im Paket mehr genutzt.

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator, native Tests, 22 Validator-Tests, 83 Android-Unit-Tests | bestanden | `rev-02/pack-check.json`, `native-test.log`, `build.log`. `HdPackTest` und der native Test erwarten 717 jetzt ohne `anim_kind`. |
| Unveränderter Bestand | bestanden | Gegenüber `rev-01` weichen nur die genannten 13 IDs und die Varianten 3256, 3332, 3336, 3338 ab |
| PNG-Vorschau | bestanden | `rev-02/kontakte/see-51.png`, `teich-59.png`, `gebiet-15.png` |
| Spielansicht im Stand und in Bewegung | bestanden | Gebiete 51, 52, 53 und 59: `rev-02/spiel/Fit/` mit `strecke.mp4` und `folge.png` |
| Skalierungsmodi | bestanden | See in 51: `rev-02/spiel/Integer/`, `rev-02/spiel/Fill/` |

Geprüft mit `rev-02/Moon-Pearl-HD-0.3.0-hd.preview.31.apk` (Versionscode 355).

## Kontaktfälle rev-01

| Fall | Kacheln, Kanten und Spiegelung | Verlauf | Vorschau |
|---|---|---|---|
| 01 | Gerade Ufer 723, 2821, 746, 731 | bestanden | `kontakte/entwurf-52.png` |
| 02 | Außen- und Innenecken an geraden Ufern | bestanden | `kontakte/entwurf-59.png`, `entwurf-52.png`, `entwurf-51.png`, `entwurf-60.png` |
| 03 | Ufer an 711, 730, 733 und an den Tiefenkanten | bestanden | `kontakte/entwurf-59.png`, `gebiet-15.png` |
| 04 | 899 an Wiese 52 und hohem Gras | bestanden | `kontakte/entwurf-52.png` |

## Prüfstand rev-01

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-01/pack-check.json`, 1.370 Einträge, 27.131.904 von 33.554.432 Byte |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-01/native-test.log` (neu: `TestShallowWater`), 22 Validator-Tests, `rev-01/build.log` |
| Unveränderter Bestand | bestanden | Vergleich aller 3.752 Map16-Typen mit `c6ab94e`: nur die genannten 29 IDs und ihre fünf Varianten 2859, 3332, 3336, 3338, 3568 weichen ab |
| Spielansicht im Stand | bestanden | `rev-01/spiel/Fit/01-…png` bis `12-…png` |
| Spielansicht in Bewegung | bestanden | `spiel/Fit/strecke.mp4`, `strecke-teich-59.mp4`, `folge-teich-59.png`. In `strecke.mp4` stirbt Link ab etwa Sekunde 40 an Gegnern und wird wiederbelebt, danach geht die Strecke weiter. |
| Animationszustände (711) | bestanden | `spiel/Fit/folge-animation-59.png` |
| Skalierungsmodi | bestanden | `spiel/Integer/`, `spiel/Fill/`, jeweils vier Kamerapunkte und Video |

## Befunde und Restpunkte

| Fall oder Bildkoordinate | Beobachtung | Auswirkung und nächste Aktion |
|---|---|---|
| Tiefes Wasser 717 | Das Glanzmuster des Shaders endete an den Blockkanten und zeigte ein Punktraster. | In `rev-02` behoben. |
| Ruine in 59, Felsen in 51, 52 und 60 | Noch klassische Kacheln mit dunkelgrünem Rand. | In der Charge `ruine-felsen` ergänzt. |
| Gebiet 15 | Ufer und Flachwasser nur in der PNG-Vorschau geprüft. Wasserfall, Steine und einige Uferstücke sind noch klassisch. | Im Spiel prüfen, sobald die Flusskacheln an der Reihe sind. |
| Kleiner Teich in 60 | In `restgebiete-qa` im Spiel geprüft. | Erledigt. Echtes Gerät weiterhin offen. |
