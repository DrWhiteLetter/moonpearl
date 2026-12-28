# HD-Kachelcharge Häuser neu gezeichnet

- **Ziel und Umfang** – alle Häuser und Läden (Räume f2–f5, 100–103, 106–111, 118, 11c, 11f, 121, 122) neu gezeichnet statt geglättet. Links Haus (104) hatte schon gemalte Kacheln
- **Revision** – Bilder unter `build/hd-batches/haeuser-neu/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner. Höhlen und Dungeons sind weiterhin geglättet

## Umsetzung

| Teil | Inhalt |
|---|---|
| Quellen | `scripts/hd_figures/haus/`: Flächen und Wandteile als Maler, Möbel als 3D-Modelle. Neu bauen: `./grundlage.sh`, `./bau.sh flaechen moebel1 moebel2 wandteile kueche laden`, `./einbau.sh ZIEL.bin` |
| Kacheln | 264 Formen in `tiles/rooms/shapes.bin`, dazu alle drei Phasen von Feuerschale, Kerze und Schmiedeglut. Die Schlüssel sind unverändert |
| Boden unter Möbeln | Möbel haben weiche Ränder und Schatten, durch die der Boden des Raums scheint (`HdRoom_FindGround` in `hd_tile_layer.c`). `boeden.txt` kennzeichnet dafür auch die Böden der Dungeons, erzeugt mit `boeden.py` |

Töpfe, Truhen, Feuerschalen, Türpfosten, Gruben und Treppen kommen auch in Dungeons vor und sind dort ebenfalls neu.

## Prüfung

- `alt.py`: in keinem dieser Räume liegt noch eine alte Kachel, alle Phasen geprüft
- Fünf native Tests und die Python-Prüfungen bestanden
- Im Emulator jedes Haus und Stichproben in Dungeons angesehen (1d, 9, 4, b, 15, 34, 2a, 73, bc, 49, 66, b4)

## Bekannte Grenzen

- Die Buchrücken wiederholen sich alle 8 Punkte, der Steinboden auf großen Flächen sichtbar
- Der Amboss ist symmetrisch, weil das Spiel seine Kacheln spiegelt
- Die große Truhe und die erloschenen Feuerschalen der Dungeons sind noch geglättet
