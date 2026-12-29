# Breites Bild ohne schwarze Ränder

Patch `0037-widescreen-stops-at-map-edge.patch`, Anzeige des Lichtkreises in `hd_hud_icons.c`.

- Die Kamera des Spiels bleibt 256 Pixel breit. Nur die Zeichnung wird verschoben (`ppu->viewShift`), so dass das breite Bild an der Grenze von Gebiet oder Raum stehen bleibt und Link bis an den Rand läuft.
- Beim Wechsel nach links oder rechts überschreibt das nächste Gebiet die Seite des alten, die noch zu sehen ist. Sie kommt so lange aus einer Kopie der Kachelkarte.
- In Räumen gibt es diese Kopie nicht: Beim Raumwechsel zur Seite ist ein Teil kurz schwarz.
- Grafikfehler links im gerasterten Übergang (Verlorene Wälder) behoben: Der Zeichner las vor dem Anfang der Tabelle.
- Weiter schwarz: Räume, die nur 256 Pixel breit sind, dunkle Räume mit Lampe und Sondergebiete (ab 0x80).
