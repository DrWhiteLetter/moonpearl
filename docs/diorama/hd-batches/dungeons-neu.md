# HD-Kachelcharge Dungeons und Höhlen neu gezeichnet

- **Ziel und Umfang** – alle Dungeons, Höhlen und das Schloss von innen neu gezeichnet statt geglättet, dazu alle Gegenstände zum Heben und Schieben mit gleichem Aussehen in Ruhe und Bewegung
- **Revision** – Bilder unter `build/hd-batches/dungeons-neu/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner

## Umsetzung

| Teil | Inhalt |
|---|---|
| Quellen | `scripts/hd_figures/haus/`, siehe `ANLEITUNG_DUNGEON.md`. Zusammen mit den Häusern 1783 gezeichnete Formen in `tiles/rooms/shapes.bin`, die Schlüssel sind unverändert |
| Boden unter Gegenständen | neue Bodenart 6 für bewegtes Wasser, Laufbänder und Zierstreifen (nur wenn sonst nichts passt). Hat die eigene Ebene keinen Boden, gilt der Boden der anderen Ebene. Auch Kacheln auf dem Subscreen lassen den Boden durchscheinen |
| Heben und Schieben | `gleich.sh`: Kachel und Figur stammen aus derselben Zeichnung |

## Gleiches Aussehen beim Anfassen

Das Spiel zeigt diese Dinge liegend als Kachel und bewegt als Figur. Vorher waren beide getrennt gezeichnet.

| Gegenstand | Gemeinsame Zeichnung |
|---|---|
| Krug (auch in Links Haus), Totenkopfkrug der Dunkelwelt | Figur, auf die Platte gesetzt |
| Schiebeblock samt Fall in die Grube, großer grauer Stein | Kachel |
| Busch, Stein, Schild, großer Fels der Lichtwelt, Grabstein | Kachel, auf die Farbreihe der Figur gebracht |
| Blume, Schädel, großer Fels der Dunkelwelt | Figur |
| Schwere Steine und Felsen, braune Büsche | wie die leichten, mit der Farbreihe des Spiels |

Dinge, die nur die Kachel wechseln, haben in beiden Zuständen dieselbe Bauform: Feuerschale aus und an, Hammerpflock, Truhe, Farbsperre. Das offene Königsgrab (Map16 3537 bis 3546) zeigte falsche Bilder und ist neu gezeichnet.

## Prüfung

- Alle 290 Räume in der Vorschau durchgesehen
- Fünf native Tests und die Python-Prüfungen bestanden
- Im Emulator Stichproben in 43 Räumen aller Dungeons und Höhlen
- Im Emulator gehoben: Krug, Totenkopfkrug, Krug in Links Haus, grauer Stein, Büsche, Steine, Felsen und Schilder in beiden Welten. Geschoben: Block und Königsgrab

## Nachbesserung

| Punkt | Ergebnis |
|---|---|
| Wiederholung auf Bodenflächen | Der Shader hellt Böden (Bodenart 1) in weichen, am Raum festen Flecken auf und ab (`floorLight` in `hd_tile_layer.c`). Gegenstände behalten ihre Farbe |
| Stufen an Gruben und Eislöchern | `TIEF` in den Plänen dunkelt den Rand zum Loch hin ab, die Stufen verschwinden im Schwarz |
| Schräge Mauer in Raum 113 | das untere Ziegelband läuft bis zur Kante |
| Risse in aufgebrochenen Platten | laufen am Kachelrand schmal aus |
| Olivbraune Wüstenbüsche | bleiben: so sind sie im Original, die frühere Orangefärbung war falsch |

## Bekannte Grenzen

- Das 16-Punkte-Muster der Böden ist abgeschwächt, aber bei genauem Hinsehen noch erkennbar
- Die Risskacheln wiederholen sich in einer Platte, deshalb können sie nicht nur an deren Außenrand auslaufen

## Fässer hintereinander

Ein Fass besteht aus Deckel, Mitte und Fuß. Steht eines vor einem anderen, lässt die Raumkarte den Fuß des hinteren weg, und in den Ecken
des vorderen Deckels schien bisher der Boden durch: Das hintere Fass wirkte abgeschnitten. `HdRoom_FindBehind` erkennt jetzt einen Deckel
unter einer Fassmitte und legt den fehlenden Fuß zwischen Deckel und Boden (`g_grounds`, ab Bit 8 der Spiegelung steht der Eintrag darunter;
im Shader `groundColor`). Steht das vordere Fass um ein halbes versetzt (Raum 0x11f), wird der Fuß gespiegelt.

Die Fußkachel trägt dafür die Marke `kHdShapeGround_Foot`: Deckung 254 im Texel 512, gesetzt über `FUSS` im Plan (`plan_moebel1.py`).
Ohne erkannten Fuß bleibt das bisherige Bild. Geprüft: alle 54 gestapelten Deckelkacheln der Raumdaten erkannt, keine falsche Stelle,
Räume ohne Fässer pixelgleich, Raumwechsel in 0x108, etwa 58 bis 59 Bilder je Sekunde.

## Stehende Dinge vor Mauer und Leiste

Statuen, Feuerschalen, Truhen und Fässer sind in HD schmaler als im Original. In den Lücken stand bisher der Boden, auch wo hinter dem Kopf
die Mauer weitergeht. `stand.py` (letzter Schritt von `einbau.sh`) markiert jetzt die Dinge (`kHdShapeGround_Stands`, Deckung 253) und die Mauern und
Leisten dahinter (`Row`/`Column`, Deckung 254 im Texel 513/514). `FindWall` nimmt für markierte Dinge die Mauer neben ihnen, sonst gilt die alte Regel.
Fässer hinter einem Teppich (Raum 0x11c) holen ihren Boden nicht mehr aus dem Teppich: Dessen Rand gehört nicht zum Ding.
Diese zweite Regel ändert über alle Räume drei Stellen (0xf5, 0x111, 0x11c).
