# HD-Kachelcharge Fluss in Gebiet 15

- **Ziel und Umfang** – Fluss in Gebiet 15 der Lichtwelt: beide Wasserfälle, Pfosten, Ufer in der Flussmitte und Zufluss oben rechts. Treppe, Klippen und trockene Wiese gehören nicht dazu.
- **Revision** – `rev-01`, baut auf `ruine-felsen` `rev-01` auf. Belege unter `build/hd-batches/fluss-15/rev-01/`, Paket unter `app/src/main/assets/hd-pack/`.
- **Status** – abgenommen
- **Nächster Schritt** – Keiner in dieser Charge. Restpunkte stehen unten.

## Eingaben und Ausgabe

| Feld | Eintrag |
|---|---|
| Vorlagen und Kachel-IDs | `rev-01/vorlagen/`, aus `zelda3_assets.dat` erzeugt (`klassik.py`). Wasserfälle, je drei Bilder (16): 694–697, 701–704, 708, 714–716, 786–788, 797. Pfosten, Ufer, Zufluss (19): 698, 699, 705–707, 762, 763, 767, 769, 772, 776–779, 781–785. Bestand geändert (6): 700, 718, 768, 804, 805, 806. |
| Raster, Platzierung und Stilreferenz | Map16-Block 64 × 64 px. Stilreferenz: Ufer 709 und 759, Pfosten 761, offenes Wasser RGB 56/123/172. |
| Bildauftrag, Modell und verfügbare Parameter | Ohne Bild-KI: `rev-01/klassik.py`, dann `rev-01/fluss.py <test.dylib> --apply`. |
| Kandidatenpaket und Vergleichsbilder | `app/src/main/assets/hd-pack/` (1.453 Einträge), `rev-01/kontakte/`, Ausgangslage `rev-01/vorlagen/gebiet-15-vorher.png` |
| Spielstand oder Einstieg, Kamerapunkt und Laufstrecke | Kapitel 2, Cheat „durch Wände gehen“, Anlauf `spiel/hin15.py`, Strecke `spiel/tour15.py`: 3790/930, 3790/850, 3740/780, 3700/690, 3700/590, 3890/570 |
| Build, Anzeigegröße und Skalierungsmodi | `rev-01/Moon-Pearl-HD-0.3.0-hd.preview.33.apk` (Versionscode 357), AVD `MoonPearlQA`, 2400 × 1080, Modi Einpassen, Ganzzahlig, Füllen |

## Umsetzung

- Ufer, Pfosten und Diagonalen bestehen aus Vierteln vorhandener HD-Kacheln mit denselben Map8-Wörtern.
- Die Wasserfälle folgen den drei Animationsbildern des Originals (Blätter 0x5a und 0x5b), `anim_period` 9 wie im Spiel.
- 700 und 706 zeigen dieselben vier Bilder wie das Flachwasser 711. Die alte 700 zeigte Wellenbögen statt glattem Wasser. Ihre Datei `ow_m16_0700.png` liegt unbenutzt im Paket.
- Bei 718, 768 und 804–806 sind nur dunkle oder abgesetzte Wassertöne an das offene Wasser angeglichen. Der Ausgangsstand liegt in `vorlagen/bestand_*.png`.
- Die Kacheln stehen in `IsPrebalanced` (`hd_tile_layer.c`).

## Kontaktfälle

| Fall | Kacheln, Kanten und Spiegelung | Verlauf | Vorschau |
|---|---|---|---|
| 01 | Oberer Wasserfall an Klippen 305, 347, 196, 301 und Ufer 709, 718 | bestanden | `kontakte/fluss-f0.png` bis `fluss-f2.png` |
| 02 | Unterer Wasserfall, Kante an offenem Wasser, Fuß an 717 | bestanden | `kontakte/fluss-f0.png` bis `fluss-f2.png` |
| 03 | Pfosten über Blockgrenzen und am Ufer | bestanden | `kontakte/gebiet-15.png` |
| 04 | Diagonales Ufer 767, 772 an 768 und Grasufer 769 | bestanden | `kontakte/gebiet-15.png` |
| 05 | Zufluss: Tiefenkante 699, 705 an 710, Flachwasser an 711 und Grasufer 707 | bestanden | `kontakte/gebiet-15.png` |

## Prüfstand dieser Revision

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-01/pack-check.json`, 1.453 Einträge, 29.114.368 von 33.554.432 Byte |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-01/native-test.log`, 22 Validator-Tests, `rev-01/build.log` |
| Unveränderter Bestand | bestanden | Vergleich aller 3.752 Map16-Typen: geändert nur die sechs genannten, neu die 35 IDs und ihre Varianten 1286 und 1289 |
| Spielansicht im Stand | bestanden | `rev-01/spiel/Fit/01-…png` bis `06-…png` |
| Spielansicht in Bewegung | bestanden | `rev-01/spiel/Fit/strecke.mp4`, `folge.png` |
| Animationszustände (Wasserfall) | bestanden | `rev-01/spiel/Fit/folge-animation.png` (unterer Fall) |
| Skalierungsmodi | bestanden | `rev-01/spiel/Integer/`, `rev-01/spiel/Fill/` |

## Befunde und Restpunkte

| Fall oder Bildkoordinate | Beobachtung | Auswirkung und nächste Aktion |
|---|---|---|
| Ostufer 724, 725 | Dunkler Uferstreifen beginnt unter 718 mit sichtbarer Kante. | In der Charge `wiese-15` behoben. |
| Übrige 47 Blöcke in 15 | Trockene Wiese, Treppe, Klippenstücke noch klassisch, Wiese mit sichtbaren Quadraten. | In der Charge `wiese-15` ergänzt. |
| Andere Gebiete, echtes Gerät | 718 und 804–806 kommen in vielen Gebieten vor, 804–808 zeigten in 55 dunkle Flecken mit Blockkanten. Kein Gerät getestet. | Behoben als R1 in `restgebiete-qa` `rev-02`. |
| Emulator | Beim Start ohne `-gpu host` rechnet er in Software und erreicht etwa 5 Bilder/s, auch mit Preview 32. | AVD mit `-gpu host` starten, dann 59–60 Bilder/s. |
