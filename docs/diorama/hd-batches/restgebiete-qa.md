# HD-Kachelcharge Restgebiete, Prüfung im Spiel

- **Ziel und Umfang** – Übergänge, die in den abgenommenen Chargen nur als PNG-Vorschau geprüft oder als offen notiert waren: Gebiete 23, 30, 43, 44, 55, 60 und 63 der Lichtwelt.
- **Revision** – `rev-04`, behebt R3 und enthält R1 (`rev-02`) und R2 (`rev-03`), lokal committet als Folgecommit von `6aede31`. `rev-01` war die reine Prüfung. Belege unter `build/hd-batches/restgebiete-qa/`.
- **Status** – in Prüfung
- **Nächster Schritt** – R4: zuerst die trockenen Büsche 1834 und die Graskanten der Sandflecken in 47, 55 und 63 als HD-Kacheln zeichnen, Kamerapunkte 63 (3890/3640, 3950/3930) und 47 (3950/2740). Danach die übrigen Einzelkacheln und R5.

## Eingaben und Ausgabe

| Feld | Eintrag |
|---|---|
| Vorlagen und Kachel-IDs | Geprüfte Familien: Wiese (`wiese-15`), Teiche und Ufer (`flachwasser`, `fluss-15`), Felsen 2949–2966 (`ruine-felsen`). Geändert in `rev-02`: 804–808, 928, 933, 1697. Neu in `rev-03`: 1932, 1933, 3040–3042. Neu in `rev-04`: 265, 268, 549, 1358–1360, 1387, 1840–1843, 1872–1874, 1917, 1918. |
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
| 08 | Wiese und Sand an noch klassischen Einzelkacheln | fehlgeschlagen | R4 |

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
| Charge insgesamt | offen | R4 und R5 stehen noch aus. |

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
| R4 – Einzelkacheln | Klassisch: grüner Sockel 916–919 (55, 63), Treppenkopf 384, 385 (23, 55), Pfosten 1317 und Eckstücke 2484–2494 (23), trockene Büsche 1834 (22 Blöcke, unter anderem 23, 62, 63; stehen im neuen hohen Gras als dunklere Quadrate), Innenhof 1345–1393 (30). HD mit Tonsprung: Grasschatten 536, 538 (23), Wiesenränder 1882, 1884, 1916 und 1927 (55, 60, 63). | Nach R1 bis R3 bearbeiten. |
| R5 – Wasser neben der Brücke in 45 (2896/2816 bis 2864) | HD-Kacheln 1696, 1311 und 926 haben dunkles Wasser mit Blockkanten. 1311 und 926 kommen auch in 29 vor, 926 dazu in 21. | Wie R1 angleichen. |
| Gebiete 23 und 30 | Exporter kennt ihre Zusatzblätter (Themen 41 und 37) nicht. | Für die Vorschau in `rev-04/klippen.py` umgangen, das die Tabelle aus `kAuxTilesets` ergänzt. `scripts/hd_export_assets.py` ist unverändert. |
| Fremder Kartenstreifen am linken Rand in 46 | Beim Übergang von 54 nach 46 steht kurz ein Klippenblock links neben der Gebietsgrenze, im Stand ist dort Schwarz. Ähnlich wie der Streifen in 29. | `rev-04/spiel/Fit/folge-62-54-46.png`, fünfte Reihe rechts. Ursache nicht untersucht. |
| Echtes Gerät | Nicht getestet. | Offen, kein bekannter Fehler. |
