# Waffen und Schilde haben Kontakt zur Figur

Anlass: Bei den Wachen schwebten Schwert, Dreizack und Schild neben der Hand. Die Lage der Einzelteile kommt aus der Spiellogik
(`SpriteDraw_GuardSpear`, `kSoldier_Draw…` in `sprite_main.c`) und ist unverändert; geändert ist nur die Zeichnung.

## Geändert (`scripts/hd_figures/figuren-neu/`)
- `waffena.cpp`: Schwertkacheln (senkrecht, waagerecht) mit Faust um den Griff und Handgelenk bis zum Kachelrand.
- `wache.cpp`: `griff()` rechnet einen Bildpunkt des Körperblocks in die Handstellung um. Alle neun Haltungen (vorn, hinten, seitlich;
  Schritt und Ausfall) führen die Waffenhand an das Griffende. In der Seitenansicht liegt die ferne Hand am Schild.
  Der Arm wird bei Bedarf länger statt abzureißen.
- `wachen2a.cpp`: dasselbe für die Schweinewachen der Dunkelwelt; Dreizack und Knochenkeule reichen bis zum Kachelrand.
- `app/src/main/assets/hd-pack/sprites/shapes.bin`: 152 Formen ersetzt, Schlüssel und Anzahl (13417) gleich.

`zusammen.sh` liefert diese 152 Formen genauso. 20 andere Formen weichen im Paket schon vorher vom Ergebnis von `zusammen.sh` ab
(im Paket steht ein anderer Stand). Deshalb wurden nur die 152 Formen in das vorhandene Paket übernommen,
nicht die ganze Ausgabe von `zusammen.sh`.

## Bewusst gelassen
- Der Dreizack der menschlichen Wachen hat keine gemalte Faust: Die Kachel wird auch von den Speerwerfern mit eigener Handkachel benutzt.
- Schwertkämpfer mit Rossschweif (44): Von vorn liegen die einzelne Handkachel und die Faust am Schwert übereinander, sie wirken wie ein zweihändiger Griff.
- Speerwerfer (48): In einer Übergangspose steht der Speer frei neben dem Kopf, im Original ebenso.
- Ohne Auffälligkeit, nicht geändert: Moblin, Hinox, Goriya, Lynel, Stalfos-Ritter, Ganon, Agahnim, Onkel, Zelda, Kugelkettenwache,
  Bombenwerfer, Bogenschützen (nur Armhaltung aus `wache.cpp`), Messerwache, Armos-Ritter, Zwergenschmiede, Trinexx.

## Prüfung
Zusammengesetzte Posen aus dem Posenspeicher neben dem Original: die Wachentypen 3f und 41–4b mit allen dort vorhandenen Posen (außer acht der unveränderten Messerwache 4b),
Kugelkettenwache (6a) in einer Auswahl, übrige Figuren mit bis zu sechs Posen je Typ. Typ 6b fehlt im Posenspeicher. `hd_validate_pack.py` lief durch.
Im Spiel gesehen: blaue Wache (Raum 0x72) von vorn, hinten und seitlich, Schweinewachen in Gebiet 0x7b.

Bilder (Original | vorher | nachher): `build/hd-batches/figuren-waffen/`, Auswahl in `vorher-nachher.png`.

## Link: Falten, Strähnen und Zusatzkacheln

- `link-neu/link.cpp`: `falten` (Mütze, Bund, Ärmel, Tunika) und `straehnen` ändern nur Licht und Farbe, nicht den Abstand. Der Umriss aller 702 Kacheln ist dadurch unverändert.
- Neu im Modell statt aus der alten Filterstufe: gestreckter Schwertarm (Kachel 12,51), winziger Link am Ende des Sturzes (9,14), Körper zu Bild 272 (11,18). Die losen Hände des Sturzes (2,13 und 0,15) sind leer, das Modell hat eigene.
- Der alte Schwertarm nutzte Farbe 14; die ist in der roten Tunika grün.
- Zelda hat im Original keinen Bodenschatten (`CrystalMaiden_Draw` ruft `SpriteDraw_Shadow` nicht auf, `Priest_Draw` schon) und bleibt ohne.
