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

## Bekannte Grenzen

- Große Bodenflächen wiederholen sich sichtbar alle 16 Punkte
- Wo die Vorlage durchsichtige Pixel hat, bleiben Kanten leicht gestuft (Felsschale in a4, Schleier in 54, Grubenränder, Eisloch)
- Raum 113: an der schrägen Außenmauer sind die Ziegel leicht gestuft
- Aufgebrochene Bodenplatten enden gerade
- Die hellen Büsche der Wüste sind jetzt so olivbraun wie beim Tragen
