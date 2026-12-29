# Hohes Gras an Link, Schild und Schädel

- **Hohes Gras:** Die Halme vor Link (Figurenkacheln 0xc8 bis 0xca, Farbreihe 1) nehmen die mittlere Farbe der gezeichneten Bodenkachel unter ihm an
  (`HdTile_GroundTone`, `HdSprite_GrassPalette`). Sie bekommen eine eigene Farbreihe 8 und werden im Regen mit dem Boden dunkler.
  Die Unterkante läuft in Büscheln aus. Drinnen und mit Originalgrafik bleibt alles wie bisher. Gegner bekommen im Spiel kein Gras gezeichnet.
- **Schild der Schattenwelt** (`dw_m16_0257`): eckiger Schatten entfernt, Pfahl unten gerade (`scripts/hd_figures/schild.py`). In der Hand sieht es gleich aus.
- **Hüpfender Schädel** (Stal): Der Unterkiefer war noch die geglättete Originalkachel und wirkte wie ein dunkler Hals. Neu gezeichnet mit
  `scripts/hd_figures/figuren-neu/kiefer.py` (nach `zusammen.sh` auf das Paket anwenden).

## Suche nach ähnlichen Fehlern

Alle Außenkacheln, die ringsum an Boden grenzen, am Rand mit den Nachbarn verglichen: nur das Schild fiel als Kasten auf.
In den aufgezeichneten Posen stehen alte neben neuen Figurenteilen nur noch bei Effekten (Feuerbälle, Magiekugeln).

Geprüft im Spiel: Gebiet 0x1b bei Sonne und Regen, 0x7b, Räume 1, 0x12, 0x71, 0x72, 0x11c; „Bildschirm ausfüllen“ an (0x1b, 0x7b, 1, 0x72) und aus.
