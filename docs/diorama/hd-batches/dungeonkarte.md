# Dungeonkarte in HD

Die Karte der Dungeons (Modul 14, Teil 3) im Stil des Item-Menüs: Kopf mit Name, Level,
Karte/Kompass/Großem Schlüssel, links die Stockwerke, rechts ein großer Plan statt der
zwei kleinen des Originals. Hinter ihr liegt das unscharfe letzte Bild der Szene.

- `hd_dungeon_map.c`: `HdMap_Build` legt Tafeln, Texte und Zeichen an (ohne OpenGL,
  im Test geprüft). Der Plan ist ein kleines Feldbild je Etage; der Shader zeichnet
  seine Kanten in jeder Größe scharf und gerundet.
- `hd_menu_kit.h`: Farben, Tafeln, Text und das Zeichnen, gemeinsam mit `hd_menu.c`.
- Patch 0038: `DungeonMap_FillHd` liest zur Laufzeit alle Etagen aus den Daten des
  eigenen Spiels. Im Repository liegen keine Grafiken des Originals.
- Hoch/Runter wechselt die Etage, auch bei nur zwei Etagen. Das Original läuft dahinter
  weiter und erscheint, wenn die HD-Karte nicht gezeichnet werden kann.
- Wie im Original: ohne Karte nur besuchte Räume, Boss nur mit Kompass und solange er
  lebt; Treppen und die große Truhe erst in besuchten Räumen.
- Etagen heißen „1. Stock“ und „1. Keller“; die Zahlen gleichen der Anzeige 1F/B1.
- Beim Auf- und Abblenden der Karten (auch der Weltkarte) bleiben HD-Statusanzeige und
  HD-Kacheln stehen; vorher sprangen sie dafür auf das Original (`SceneFadesForMap`).

Tests: `hd_dungeon_map_test.c` (Namen, Blenden, Etagenwahl, Layout, Bildschirme mit und
ohne „Bildschirm ausfüllen“), `map-fields` in `scripts/test_engine.sh` (alle 14 Dungeons
Feld für Feld gegen das Original).
