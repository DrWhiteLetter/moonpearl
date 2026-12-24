# HD-Kachelcharge Trockene Wiese in Gebiet 15

- **Ziel und Umfang** – Die letzten 47 klassischen Blöcke (28 IDs) in Gebiet 15 der Lichtwelt: Ränder der trockenen Wiese, Holztreppe und Klippenstücke. Dazu ein gemeinsamer Ton für die vorhandenen Wiesenkacheln, das Ostufer 724, 725 und zwei auffällige Nachbarn (371, 732).
- **Revision** – `rev-01`, nicht committet, baut auf `a5a1527` auf. Belege unter `build/hd-batches/wiese-15/rev-01/`, Paket unter `app/src/main/assets/hd-pack/`.
- **Status** – abgenommen
- **Nächster Schritt** – Keiner in dieser Charge. Änderungen committen, sobald gewünscht. Restpunkte stehen unten.

## Eingaben und Ausgabe

| Feld | Eintrag |
|---|---|
| Vorlagen und Kachel-IDs | `rev-01/vorlagen/`. Neu (28): 230, 388, 389, 546, 734, 738, 739, 741, 754, 755, 764, 765, 771, 789–796, 798–803, 810. Bestand geändert (19): Wiese 737, 742–744, 748–750, 753, 756, 757, 770, 773–775, 780, Ufer 724, 725, 732, Grasrand 371. |
| Raster, Platzierung und Stilreferenz | Map16-Block 64 × 64 px. Stilreferenz: Wiese 742 (RGB 161/156/95), Klippen 773 und 355. |
| Bildauftrag, Modell und verfügbare Parameter | Ohne Bild-KI, gezeichnet mit `rev-01/wiese.py <test.dylib> --apply`. |
| Kandidatenpaket und Vergleichsbilder | `app/src/main/assets/hd-pack/` (1.482 Einträge), `rev-01/kontakte/`, Ausgangslage `rev-01/vorlagen/gebiet-15-vorher.png` |
| Spielstand oder Einstieg, Kamerapunkt und Laufstrecke | Kapitel 2, Cheat „durch Wände gehen“, Anlauf `spiel/hin15.py`, Strecke `spiel/tour16.py`: 3810/900, 3890/870, 3930/950, 3990/900, 3930/720, 3890/790 |
| Build, Anzeigegröße und Skalierungsmodi | `rev-01/Moon-Pearl-HD-0.3.0-hd.preview.34.apk` (Versionscode 358), AVD `MoonPearlQA` mit `-gpu host`, 2400 × 1080, Modi Einpassen, Ganzzahlig, Füllen |

## Umsetzung

- Neue Kacheln folgen der geglätteten Kontur des Originals. 734, 738, 754 und 755 übernehmen Viertel vorhandener HD-Kacheln mit denselben Map8-Wörtern.
- Wo das Original Wiese zeigt, liegen die vorhandenen Wiesenkacheln jetzt auf dem Ton von 742. Halme und Schatten bleiben. Der Ausgangsstand liegt in `vorlagen/bestand_*.png`.
- 770 war bisher nur die Spiegelung von 1930 und hat jetzt einen eigenen Eintrag. Daher 29 neue Einträge bei 28 neuen Kacheln.
- 371 übernimmt den oberen Rand von 350, 724, 725 und 732 bekommen wie 718 weniger dunkles Wasser.
- Die Kacheln stehen in `IsPrebalanced` (`hd_tile_layer.c`).

## Kontaktfälle

| Fall | Kacheln, Kanten und Spiegelung | Verlauf | Vorschau |
|---|---|---|---|
| 01 | Wiesenkacheln untereinander, ohne sichtbare Quadrate | bestanden | `kontakte/wiese-15.png` |
| 02 | Klippenkante und Schatten 790–803 an Wiese, Sand und Klippen | bestanden | `kontakte/wiese-15.png` |
| 03 | Treppe 388, 389, 754, 755 an Wiese und Fels | bestanden | `kontakte/wiese-15.png` |
| 04 | Ostufer 724, 725 unter 718, Felsspitze 732 | bestanden | `kontakte/wiese-15.png` |
| 05 | Dieselben Kacheln in 23, 30, 60 und 63 | bestanden | `kontakte/nachbar-*.png`, Lücken grau |

## Prüfstand dieser Revision

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `rev-01/pack-check.json`, 1.482 Einträge, 29.589.504 von 33.554.432 Byte |
| Native Kacheltests, Validator-Tests, Android-Unit-Tests | bestanden | `rev-01/native-test.log`, 22 Validator-Tests, `rev-01/build.log` |
| Unveränderter Bestand | bestanden | Vergleich aller 3.752 Map16-Typen: geändert nur die 19 genannten und ihre Varianten 1634 und 1871, neu die 28 IDs und ihre Varianten 1357, 1361, 1832, 1920 |
| Spielansicht im Stand | bestanden | `rev-01/spiel/Fit/01-…png` bis `06-…png` |
| Spielansicht in Bewegung | bestanden | `rev-01/spiel/Fit/strecke.mp4`, `folge.png` |
| Animationszustände | entfällt | Keine animierten Kacheln in dieser Charge |
| Skalierungsmodi | bestanden | `rev-01/spiel/Integer/`, `rev-01/spiel/Fill/` |

## Befunde und Restpunkte

| Fall oder Bildkoordinate | Beobachtung | Auswirkung und nächste Aktion |
|---|---|---|
| Wiese in 23, 30, 60, 63 | Nur als PNG-Vorschau geprüft. Wiesenkacheln außerhalb dieser Charge weichen dort noch leicht im Ton ab. | Bei den Chargen dieser Gebiete angleichen. |
| Gebiete 23 und 30 | Exporter kennt ihre Zusatzblätter (Themen 41 und 37) nicht. | Vor einer Charge `K_AUX_TILESETS` in `scripts/hd_export_assets.py` ergänzen. |
| Speichergrenze des Pakets | War mit 32 MiB fast erreicht, dazu höchstens 2.048 Einträge. | Auf 48 MiB und 3.072 Einträge angehoben, Belege unter `build/hd-limits/`. Es ist Platz für 1.266 weitere Kachelbilder. |
| Echtes Gerät | Nicht getestet. | Offen, kein bekannter Fehler. |
