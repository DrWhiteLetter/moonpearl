# Breites Bild ohne schwarze Ränder

Patch `0037-widescreen-stops-at-map-edge.patch`, Anzeige des Lichtkreises in `hd_hud_icons.c`.

- Die Kamera des Spiels bleibt 256 Pixel breit. Nur die Zeichnung wird verschoben (`ppu->viewShift`), so dass das breite Bild an der Grenze von Gebiet oder Raum stehen bleibt und Link bis an den Rand läuft.
- Beim Wechsel nach links oder rechts überschreibt das nächste Gebiet die Seite des alten, die noch zu sehen ist. Sie kommt so lange aus einer Kopie der Kachelkarte.
- In Räumen gibt es diese Kopie nicht: Beim Raumwechsel zur Seite ist ein Teil kurz schwarz.
- Grafikfehler links im gerasterten Übergang (Verlorene Wälder) behoben: Der Zeichner las vor dem Anfang der Tabelle.
- Weiter schwarz: Räume, die nur 256 Pixel breit sind, dunkle Räume mit Lampe und Sondergebiete (ab 0x80).

## Nachbesserung nach dem Review

- Die Verschiebung wird einmal je Spielbild berechnet, nicht beim Zeichnen. Sonst fehlten bei Zeitraffer Gegner.
- Die Karte im Dungeon wird nie verschoben.
- Nach einem seitlichen Wechsel in ein kleines Gebiet wird dessen Kachelkarte einmal ganz neu geschrieben, damit nichts vom alten Gebiet übrig bleibt.
- Beim Laden eines Stands wird die gemerkte Kachelkarte verworfen.
- Ohne `ExtendScreen64` oder mit dem alten Zeichner bleiben alle Grenzen des Spiels wie im Original.

Die Verschiebung wirkt auch auf das Spiel: Gegner laden 16 Pixel früher, und die Grenzen, ab denen Gegner und Geschosse pausieren oder verschwinden, wandern mit dem Bild. Beim seitlichen Raumwechsel kann ein Teil des Bildes kurz schwarz sein, solange der nächste Raum noch nicht geladen ist.

Prüfung mit der echten Engine: `sh scripts/test_engine.sh Pfad/zu/zelda3_assets.dat`.

## Feste Figuren im Game-Over-Menü

Die Verschiebung nahm auch „GAME OVER“ und die Fee vor der Auswahl mit, wenn Link nahe am Rand starb. Beide stehen fest auf dem Bildschirm und rechnen die Verschiebung jetzt heraus (`ZeldaScreenToCameraX`, `patches/zelda3/0040-game-over-on-screen.patch`). Test: `game-over` in `scripts/test_engine.sh`.
