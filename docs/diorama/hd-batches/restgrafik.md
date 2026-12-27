# HD-Kachelcharge Restgrafik

- **Ziel und Umfang** – Schrift und Rahmen im Inventar, Dungeonkarte, Kreisblende, Triforce und gedrehter Kristall, dazu Raumwechsel und Licht gespiegelter Figuren
- **Revision** – Belege unter `build/hd-batches/restgrafik/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner

## Umsetzung

| Teil | Änderung |
|---|---|
| Inventar, Dungeonkarte | 340 geglättete Formen aus `formen_rest.py`, mit `mische.py` an `tiles/rooms/shapes.bin` angehängt. Die Textebene wird jetzt auch über den Kachelinhalt gefunden, siehe Patch 0032 |
| Triforce, Kristall | Das Spiel berechnet ein Bild mit 64 × 64 Punkten. `hd_sprite_layer.c` glättet es zur Laufzeit, solange der Videospeicher dasselbe enthält |
| Kreisblende | Landschaft und Räume bleiben dabei in HD, der Rand kommt als weicher Ring aus `hd_hud_icons.c` |
| Raumwechsel | Bei dunklem Bild werden alle Formen auf einmal geladen, sonst 128 statt 64 je Bild |
| Licht der Figuren | `figuren-glatt/licht.py`: Licht von oben statt von oben links, dadurch passen gespiegelte und ungespiegelte Kacheln zusammen. Ändert nur die Helligkeit, 8.996 von 13.406 Einträgen. Link bleibt unverändert |

Figuren neu bauen: `zusammen.py`, dann `licht.py`, beide in `build/hd-batches/figuren-glatt/`, dann `python3 scripts/hd_pack_shapes.py --out app/src/main/assets/hd-pack/sprites/shapes.bin build/hd-batches/figuren-glatt/hd-licht.bin`.

## Prüfstand

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | 48.911.104 von 50.331.648 Byte |
| Validatortests, native Tests, Unit-Tests, App-Bau | bestanden | preview.70 (Code 394) |
| Inventar und Dungeonkarte | bestanden | `spiel/menue.png`, `vorher-nachher.png`, 60 Bilder je Sekunde |
| Kreisblende, erster Raum danach | bestanden | `spiel/triforce-kreis.png`, `spiel/raumwechsel.png`, Figuren sind ab dem ersten sichtbaren Bild HD |
| Triforce im Vorspann | bestanden | `spiel/titel.png` |
| Licht der Figuren | bestanden | `figuren-glatt/licht.png`, links vorher, rechts nachher. Form, Farbe und Deckung sind unverändert |
| Weitere Kapitel | bestanden | Kapitel 2 bis 8 und 10 gestartet, kein Absturz durch diese Charge |

Kapitel 7 stürzte zuerst ab: Der Spielstand im Emulator war seit dem 15.12. nur halb kopiert. Die App kopiert solche Dateien jetzt neu.

## Restpunkte

| Fall | Beobachtung |
|---|---|
| Titelbild | Schriftzug, Schwert und Hintergrund bleiben klassisch |
| App-Start mitten im Spiel | Etwa eine Sekunde klassisch, bis die Grafiken geladen sind |
| Nicht geprüft | Echtes Gerät, gedrehter Kristall im Spiel (nutzt denselben Weg wie das Triforce), Gegner mit neuem Licht in Bewegung |
