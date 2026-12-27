# HD-Kachelcharge Figuren neu modellieren

- **Ziel und Umfang** – Alle Figuren außer Link neu entwerfen statt Originalpixel zu glätten: Personen, Wachen, Gegner, Bosse, Tiere, Fallen, Waffen und Gegenstände
- **Revision** – 3810 Kachelbilder, 7620 von 13417 Formen. Quellen unter `scripts/hd_figures/`, Belege unter `build/hd-batches/figuren-neu/` (nicht in Git)
- **Status** – abgenommen
- **Nächster Schritt** – keiner. Restpunkte siehe unten

## Umsetzung

Jede Figur ist ein kleines 3D-Modell in C++, gerendert mit `kern.h` und umgerechnet in Palettenindizes. Ein Plan ordnet die Bilder den Bogenkacheln zu.

| Namen | Inhalt |
|---|---|
| `zelda`, `wache`, `wachen2a`–`d` | Zelda und alle Wachen |
| `pers3a`–`c`, `pers4a`–`b`, `dorf1a`–`c`, `dorf2a`–`e` | Dorfbewohner, Händler, Priester, Onkel, Fee, Tiere, Diebe, Reisevogel, Schmiede |
| `wild1a`–`f`, `wild2a`–`i`, `wild2b022` | Gegner der Oberwelt |
| `dungeon1a`–`f`, `dungeon2a`–`l` | Gegner in Höhlen und Dungeons |
| `boss1a`–`e`, `boss2a`–`e`, `boss3a`–`c` | Bosse, Fledermäuse, Schwert vom Titelbild |
| `waffena`–`c`, `fallena`–`b` | Waffen, Gegenstände, Fallen, Schalter, Blöcke |

- `bau.sh NAME` rendert eine Gruppe, `zusammen.sh ZIEL` fügt alle in der richtigen Reihenfolge in `vorher-shapes.bin` ein. Die Reihenfolge zählt, weil sich Figuren einzelne Kacheln teilen und die erste Nennung gewinnt.
- Ein erneuter Lauf von `figuren-glatt` oder `figuren-fein` überschreibt diese Charge.

## Prüfstand

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Einbau | bestanden | 0 Fehler, gleiche Schlüsselmenge, Links Kacheln unverändert |
| Paketvalidator | bestanden | Speichergrenze eingehalten |
| Validatortests, Exporttests, native Tests, Unit-Tests, App-Bau | bestanden | preview.71 (Code 395) |
| Bildvergleich | bestanden | 150 Figuren einzeln angesehen: `uebersicht-neu.html`, `vorher-nachher-alle.png` |
| Spielansicht | bestanden | Kapitel 1 bis 12, `spiel-neu.png`. Gesehen: Zelda, Priester, Wache, Ritterstatue, Felswesen, Moblin, Ropa, Zirro, Pikit, Poe |

## Restpunkte

- Bosse, Dungeongegner und die meisten Dorfbewohner sind nur in zusammengesetzten Spielposen geprüft, nicht im laufenden Spiel. Unsicher zusammengesetzt: Lynel von der Seite, laufender Zora, Zauberer im Laden, Goriya seitlich.
- Blind: beim starken Drehen bleibt eine Kante an Kragen und Saum, weil das Spiel die Hälften überlappt. Wassergeist: feine Naht im fallenden Tropfen.
- Nicht neu gezeichnet: Effekte, Schrift, Ziffern, Karten, Umhang im Menü, Teile des Enterhakens und einige Kacheln ohne erkennbare Verwendung.
