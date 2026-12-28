# HD-Kachelcharge Figuren neu modellieren

- **Ziel und Umfang** – Alle Figuren außer Link neu entwerfen statt Originalpixel zu glätten: Personen, Wachen, Gegner, Bosse, Tiere, Fallen, Waffen, Gegenstände und Effekte
- **Revision** – 4532 Kachelbilder, 9062 von 13417 Formen. Quellen unter `scripts/hd_figures/`, Belege unter `build/hd-batches/figuren-neu/` (nicht in Git)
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
| `boss4a`–`d`, `boss4g` | Angriffe der Bosse, Feuerkugeln, Ganons Schultern von hinten |
| `effekte1a`–`d` | Medaillons, Feuer, Explosionen, Funken, Rauch, Wasser, Strudel |
| `rest1a`–`d`, `rest2a`–`b` | König, Zelda und Jungfrauen im Abspann, Feenköniginnen, Masterschwert, Eisenkugeln, Enterhaken, Fundstücke, Baumkrone |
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
| Spielansicht | bestanden | Kapitel 1 bis 12, alle 13 Bosse, 62 Innenräume, Gegenstände und Medaillons, Abspann. Belege: `spiel-*.png` |

## Eispanzer und Lampenlicht

Kholdstares Eispanzer und der Lichtkegel der Lampe sind Hintergrundkacheln auf dem Subscreen. Ihr Rand folgte bisher den Originalpixeln. `patches/zelda3/0035-android-hd-shape-overhang.patch` lässt Umrisse dort in leere Pixel ragen, die Formen entstehen mit `scripts/hd_figures/eispanzer/`. Code, Patch und `tiles/rooms/shapes.bin` gehören zusammen.

## Restpunkte

- Nur in zusammengesetzten Posen geprüft: Feenköniginnen, Masterschwert im Sockel, Goriya mit offenem Maul, Wassergeist in allen Phasen, Vitreous-Blitz, Blinds Laser.
- Nicht neu gezeichnet, weil keine Verwendung gefunden wurde: 015.10.0–15.3, 029.4.0–9.1, 042.7.0, Teile von 053, 054, 060 und 082, 084.8.0, 084.10.0, 085 ab Spalte 12.
- Bewusst unverändert: Schrift, Karten und Rubinbeträge.
- Bebenblitze: Das Spiel setzt dieselben Teile mit bis zu 2 Punkten Versatz aneinander. Die Enden laufen deshalb schlank aus, ein leichter Knick bleibt an einzelnen Stößen wie im Original. `effekte1_ketten.py` zeigt alle Stöße.
- Der Eispanzer verschwindet beim Schmelzen ohne Ausblenden. Das ist das Verhalten des Originalspiels.

## Altarschrank im Sanktuarium neu gezeichnet

Der verschiebbare Schrein (spr071, `SageMantle`, 32×32) hatte in der ersten Fassung viele Beschläge der Vorlage verloren. Er ist jetzt
ein eigenes gemaltes Relief in `altar.cpp` / `plan_altar.py` statt eines 3D-Modells: Kartusche mit Krone und Edelstein, doppelte Schwingen
mit Blattstein, Kelch in der Mitte, Pfeiler mit Gurt, Sims, gefasste Jadefelder, Rosenstein und Sockel mit Füßen folgen Zug für Zug der Vorlage;
feine Ranken im Holz sind ergänzt. `zusammen.sh` setzt `altar` vor `rest1a–d` ein; die übrigen Bilder aus `rest1c` sind unverändert.
