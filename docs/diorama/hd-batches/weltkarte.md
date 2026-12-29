# Weltkarte in HD

Stand: 29.12.2026, Preview 87. Gilt für die Karte auf X (Modul 14/7) und die Vogelkarte der Flöte (14/10).

## Warum die Orte stimmen

Die Karte ist kein eigenes Bild. Sie wird beim Öffnen aus den 64 Gebieten des Spiels zusammengesetzt, mit den Laderoutinen des Spiels und den Ereignissen des Spielstands (`WorldMap_FillHdGround`, `patches/zelda3/0039-world-map-in-hd.patch`). Ein Pixel der Karte entspricht immer derselben Stelle in der Welt, ohne die Verzerrung des Originals. Marker, Namen und Boden nutzen dieselbe Umrechnung (`HdWorld_Plan`).

| Angabe | Quelle |
|---|---|
| Link, Weltentor, Landeplätze der Flöte | Koordinaten des Spiels |
| Ziele | Regeln von `WorldMap_HandleSprites`, danach auf den nächsten Eingang bis 200 Pixel gerückt. Die Marker des Originals lagen bis zu 186 Pixel daneben. Nur das Master-Schwert hat keinen Eingang und behält seine Stelle |
| Namen | Dialoge und Schilder der deutschen Fassung. Landeplatz 5 heißt „Osten“, weil er weit südlich des Ost-Palasts liegt |

## Aufbau

- `hd_world_map.c`: Tafel, Namen, Marker, Ansicht (nah 1600 Pixel, fern die ganze Welt), Zeichnen
- `HdTile_WorldCells` wählt die HD-Kacheln nach denselben Regeln wie auf dem Bildschirm. Ohne HD-Kachel erscheint die Spielgrafik
- Das Bild (2048 × 2048) lebt nur, solange die Karte offen ist. Schlägt es fehl, erscheint die Karte des Originals

## Prüfung

| Prüfung | Ergebnis |
|---|---|
| `world-ground` | Boden gleich den Kacheln, durch die Link läuft: 11 Gebiete, 143360 Kacheln, keine Abweichung. Spielzustand danach unverändert |
| `world-markers` | In allen neun Abschnitten der Geschichte dieselben Zeichen, Farben und Kristallnummern wie im Original, jedes Ziel an einem Eingang |
| `hd_world_map_test` | Ansicht bleibt in der Welt, Marker auf ihrer Stelle, Texte in der Tafel, Überblendungen |
| Emulator | Licht- und Schattenwelt, nah, fern, Verschieben, Weltentor, Flug zu Ziel 2, „Bildschirm ausfüllen“ an und aus |

Harte Kanten zwischen Gebieten (Todesberg, Wüste) gibt es so auch im Spiel, dort wird an dieser Stelle umgeblendet.
