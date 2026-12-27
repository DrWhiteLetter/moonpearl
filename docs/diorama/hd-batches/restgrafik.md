# HD-Kachelcharge Restgrafik

- **Ziel und Umfang** – Schrift und Rahmen im Inventar, Dungeonkarte, Kreisblende, Triforce und gedrehter Kristall, dazu Raumwechsel und Licht gespiegelter Figuren. Zweiter Teil: Titel, Dateiauswahl, Vorgeschichte, Abspann, Sondergebiete, Sterbeszene, Spiegel, Strudel und alle Kacheln, die erst nach einem Ereignis erscheinen
- **Revision** – Belege unter `build/hd-batches/restgrafik/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner

## Umsetzung

| Teil | Änderung |
|---|---|
| Inventar, Dungeonkarte | 562 geglättete Formen aus `formen_rest.py`, mit `mische.py` an `tiles/rooms/shapes.bin` angehängt. Die Textebene wird jetzt auch über den Kachelinhalt gefunden, siehe Patch 0032. Sie umfasst 384 Kacheln, die Karte dazu die Hintergrundkacheln 0x300 bis 0x37f |
| Triforce, Kristall | Das Spiel berechnet ein Bild mit 64 × 64 Punkten. `hd_sprite_layer.c` glättet es zur Laufzeit, solange der Videospeicher dasselbe enthält |
| Kreisblende | Landschaft und Räume bleiben dabei in HD, der Rand kommt als weicher Ring aus `hd_hud_icons.c` |
| Raumwechsel | Bei dunklem Bild werden alle Formen auf einmal geladen, sonst 128 statt 64 je Bild |
| Licht der Figuren | `figuren-glatt/licht.py`: Licht von oben statt von oben links, dadurch passen gespiegelte und ungespiegelte Kacheln zusammen. Ändert nur die Helligkeit, 8.996 von 13.406 Einträgen. Link bleibt unverändert |

Figuren neu bauen: `zusammen.py`, dann `licht.py`, beide in `build/hd-batches/figuren-glatt/`, dann `python3 scripts/hd_pack_shapes.py --out app/src/main/assets/hd-pack/sprites/shapes.bin build/hd-batches/figuren-glatt/hd-licht.bin`.

## Prüfstand

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | 49.435.392 von 50.331.648 Byte |
| Validatortests, native Tests, Unit-Tests, App-Bau | bestanden | preview.70 (Code 394) |
| Inventar und Dungeonkarte | bestanden | `vorher-nachher.png`: links preview.69, rechts neu, gleicher Maßstab. `spiel/menue.png`, 60 Bilder je Sekunde. Die erste Fassung glättete nur die Rahmen, die Buchstaben fehlten |
| Kreisblende, erster Raum danach | bestanden | `spiel/triforce-kreis.png`, `spiel/raumwechsel.png`, Figuren sind ab dem ersten sichtbaren Bild HD |
| Triforce im Vorspann | bestanden | `spiel/titel.png` |
| Licht der Figuren | bestanden | `figuren-glatt/licht.png`, links vorher, rechts nachher. Form, Farbe und Deckung sind unverändert |
| Weitere Kapitel | bestanden | Kapitel 1, 3, 7, 9 und 12 mit der Endfassung gestartet, 2, 4, 5, 6, 8 und 10 mit der Fassung davor. Kein Absturz durch diese Charge |

Kapitel 7 stürzte zuerst ab: Der Spielstand im Emulator war seit dem 15.12. nur halb kopiert. Die App kopiert solche Dateien jetzt neu.

## Zweiter Teil (preview.71, Code 395)

| Teil | Änderung |
|---|---|
| Titel, Dateiauswahl, Vorgeschichte, Abspann, Sondergebiete, Triforce-Raum | Fehlende Formen aus `formen_front.py`, mit `mische.py` übernommen. Jetzt 5.212 Raum- und 13.417 Figurenformen. Menüschrift, Schild „MAP“ und Anhänger haben glatte Außenränder |
| Textfeld | Folgt dem Bildlauf der Textebene und überschreibt Zeilen an Ort und Stelle. Patch 0033 |
| App-Start mitten im Spiel | Das erste Bild wartet, bis die Grafiken geladen sind |
| Statusanzeige | Bleibt in der Sterbeszene und bei „Sichern und beenden“ in HD und erscheint nicht mehr doppelt. Patch 0034 |
| Stockwerksanzeige („2F“) | War klassisch, nutzt jetzt die Formen der Textebene |
| Spiegel und Strudel | Das Aufblenden in Weiß und Blau wirkt auch auf HD-Kacheln (`HdTile_GetPaletteEffect`) |
| Todesberg | Klippenränder aus der Formenbibliothek haben die Farben der gezeichneten Klippen, die Wolken sind reinweiß. Eigene Bilder für 596 und 924, 1648 neu, Sand in 540 angeglichen |
| Ereigniskacheln | 136 neue Einträge aus `ereigniskacheln.py`, siehe unten |
| Einzelne Kanten | `stufen.py`: Stamm 94/95, Schatten 1914, weiße Blume 225/226, Wurzeln 967/968. `blume.py`: violette Blume 54 der Dunkelwelt |
| Rote und olivgrüne Bäume | `kronen.py` gleicht Kronen und Wurzeln an den Kachelgrenzen an, 16 rote und 16 olivgrüne Kacheln |
| Exporter | `K_AUX_TILESETS` kennt jetzt die Themen 37 und 41 |

### Ereigniskacheln

Bisher waren nur Kacheln erfasst, die auf der unveränderten Karte liegen. Es fehlten der gesprengte Wetterhahn, sich öffnende Türen, Grabsteine, das abgelassene Wasser am Damm, die geöffneten Eingänge von Dunkelpalast, Skelettwald, Sumpf und Ganons Turm sowie Löcher unter Felsen, Büschen und Pflöcken.

`ereignisdump.c` baut alle Gebiete mit gesetzten Ereignissen auf, `ereignis.py` vergleicht sie mit dem Paket. Dazu kommen die Nummern, die der Spielcode direkt setzt. `ereigniskacheln.py` übernimmt Viertel, die im selben Gebiet schon gezeichnet sind. Den Rest zeichnet es glatt nach dem Original, in den mittleren HD-Farben des Gebiets.

Der Speicher ist damit fast ausgeschöpft: 50.289.168 von 50.331.648 Byte. Beide Gruppen belegen einen Atlas von 49 × 49 Plätzen. Weitere Kacheln passen nur noch, solange dieser reicht.

### Prüfstand zweiter Teil

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | 4.488 Geländeeinträge, 50.289.168 Byte |
| 24 Validatortests, 7 Exportertests, fünf native Tests, Unit-Tests, App-Bau | bestanden | Endfassung |
| Ereigniskacheln im Vergleich | bestanden | `ereignis-hell.png`, `ereignis-dunkel.png`: links Original, rechts HD. Die Blätter zeigen für 2328 und 2330 noch einen verworfenen Entwurf, im Paket liegen die bisherigen Bilder |
| Ereigniskacheln im Spiel | bestanden | `spiel/wetterhahn.png`, `ganons-turm.png`, `schildkroetenfels.png`, `sumpf.png`, `palast-dunkel.png`, dazu Skelettwald und Damm. Türen, Grabsteine und Löcher nur im Vergleichsblatt |
| Spiegel, Strudel, Sterbeszene, Sichern, Siegespose, Sturz zu Ganon | bestanden | `spiel/ganon.png` |
| Rote und olivgrüne Bäume | bestanden | `kronen.png`, je links vorher, rechts nachher. `spiel/baum.png`: olivgrün im Spiel, dafür in die Karte gesetzt |
| Bildrate | bestanden | 59 bis 60 Bilder je Sekunde draußen, im Raum, im Inventar und auf der Karte |

Die Spielprüfung lief auf dem Emulator. Nach den Aufnahmen der Ereigniskacheln wurden 2328 und 2330 auf den alten Stand zurückgesetzt.

## Restpunkte

| Fall | Beobachtung |
|---|---|
| Spiegel | Beim Weltwechsel steht das Bild am hellsten Punkt etwa 0,3 Sekunden, bis die Kacheln der anderen Welt geladen sind |
| Nicht geprüft | Echtes Gerät, gedrehter Kristall im Spiel (nutzt denselben Weg wie das Triforce), Klippen in 31, 32, 39 und 40 nur in der zusammengesetzten Vorschau |
