# HD-Kacheln erstellen und prüfen

Ein Durchlauf umfasst eine zusammenhängende Kachelfamilie, etwa einen Weg mit seinen Kurven und den angrenzenden Boden. Arbeite mit eigenen oder zur Bearbeitung freigegebenen Vorlagen. Der Ablauf verwendet lokale Bilder, JSON und Markdown und funktioniert unabhängig von der Bild-KI oder dem Modell für die Prüfung.

## Start und Fortschritt

Öffne eine KI-Sitzung mit Zugriff auf das lokale Projekt und sende denselben Auftrag bei jeder Wiederaufnahme:

> Lies `moonpearl/docs/diorama/HD-Kachelworkflow.md` und setze die HD-Kachelarbeit am gespeicherten Stand fort. Ermittle selbst aus den Übergabedateien und lokalen Belegen, welche Charge als Nächstes dran ist. Führe den nächsten möglichen Schritt aus und aktualisiere danach die Übergabedatei. Zeige mir zum Schluss den aktuellen Fortschritt und den nächsten Schritt.

Für die KI gilt folgende Reihenfolge:

1. Rufe die Statusübersicht auf und lies die offenen Übergabedateien. Setze zuerst eine Charge mit Status `in Prüfung` fort, dann `in Arbeit`, dann `geplant`. Bei gleichem Status verwende die alphabetische Reihenfolge der Dateinamen. Ist eine Charge blockiert, halte das konkrete Hindernis fest und prüfe, ob die nächste offene Charge bearbeitbar ist.
2. Gibt es keine offene Charge, suche in `git status --short`, den jüngsten Grafik-Commits, dem aktuellen Paketmanifest und den neuesten lokalen QA-Berichten nach einem belegten offenen Schritt. Lege aus der Vorlage selbst eine Charge dafür an. Ein Commit oder ein vorhandenes APK allein belegt keine Sichtprüfung. Ist kein offener Schritt ableitbar, melde den letzten belegten Stand und den konkreten fehlenden Befund.
3. Nutze übergebene Bilddateien und Prüfergebnisse der aktuellen Revision weiter. Halte den nächsten Schritt, benötigte Eingaben und entstehende Dateien jeweils in der Übergabedatei fest. Zeige den Status nach dem Arbeitsschritt erneut an.

Die Statusübersicht kannst du jederzeit im Terminal aus dem Workspace-Ordner aufrufen:

```sh
python3 moonpearl/scripts/hd_tile_status.py
```

Aus `moonpearl/` lautet der Befehl `python3 scripts/hd_tile_status.py`. Die erste Zeile zeigt zum Beispiel `2 von 5 Kachelchargen abgenommen.` Darunter stehen die Zustände und die nächsten Schritte der offenen Chargen. Der Nenner umfasst die angelegten Übergabedateien in `docs/diorama/hd-batches/`. Lege alle geplanten Chargen vorab an, wenn du den Fortschritt für einen festgelegten Umfang zählen willst. Editiere in jeder Datei die Zeile `- **Status** – geplant` und verwende genau einen der Werte `geplant`, `in Arbeit`, `in Prüfung` oder `abgenommen`.

## 1. Auftrag und Referenzen festhalten

Kopiere [HD-Kachelcharge-Vorlage.md](HD-Kachelcharge-Vorlage.md) nach `docs/diorama/hd-batches/<charge>.md`. Lege Bilder, Layouts und Prüfbelege unter `build/hd-batches/<charge>/` ab. Verwende in der Übergabedatei Pfade relativ zu `moonpearl/`. Der Build-Ordner ist lokal und wird von Git ignoriert. Für einen Wechsel auf einen anderen Rechner braucht die nächste KI auch die dort referenzierten Arbeitsdateien oder Zugriff auf denselben Arbeitsordner.

Trage Kachel-IDs, Maße, tatsächliche Nachbarn und deren Spiegelung ein. Halte pro Übergang fest, was an der Naht durchlaufen muss, etwa die obere Wegkante oder eine Wandlinie. Speichere eine repräsentative Anordnung und eine bereits abgenommene Stilreferenz, falls vorhanden. Lege für die Spielprüfung einen reproduzierbaren Kamerapunkt und eine kurze Strecke fest.

## 2. Zusammenhängend in HD bearbeiten

Bearbeite die Familie als zusammenhängende Vorlage mit einem festen Raster. Plane umliegende Kontextkacheln ein, damit die Übergänge sichtbar bleiben. Halte Eingabe, Prompt, Ausgabedatei und verfügbare Modellparameter fest. Speichere jede neue Version in einem eigenen Ordner, beispielsweise `build/hd-batches/weg/rev-02/`.

> Bearbeite die markierte Kachelfamilie nach der beigefügten Stilreferenz. Halte Raster, Blickrichtung, Licht, Materialfarben, Transparenz und die Position der durchlaufenden Konturen ein. Belasse die markierten Kontextfelder in ihrer Position. Liefere das zusammenhängende Bild in den angegebenen Abmessungen.

Lege den Entwurf über die Rastervorlage und prüfe Ankerpunkte, Außenkonturen und Alpha. Bei versetzten Konturen korrigiere den betroffenen Bereich gemeinsam mit seinen Nachbarn. Exportiere danach die vorgesehenen Zellen an festen Rastergrenzen als RGBA-PNGs. Das 4×-Raster ergibt 32 × 32 px für eine 8 × 8-Vorlage oder 64 × 64 px für einen 16 × 16-Block. Übernimm die vorgesehenen Zuordnungen im Paketmanifest.

## 3. Paket und Kachelnähte prüfen

Führe die Befehle aus `moonpearl/` aus. `$batch` steht für den lokalen Revisionsordner. Verwende bei `--pack` das vollständige Kandidatenpaket mit `manifest.json`.

```sh
batch=build/hd-batches/weg/rev-02
python3 scripts/hd_validate_pack.py --pack "$batch/pack" --json-out "$batch/pack-check.json"
python3 scripts/hd_tile_preview.py "$batch/wegkurve.json" --out "$batch/wegkurve.png"
```

Der Paketvalidator prüft unter anderem PNG-Format, Maße, Alpha und Selbstwiederholung. Für Übergänge zwischen unterschiedlichen Kacheln legst du pro Prüfanordnung ein JSON-Raster an. Die Pfade in diesem Raster beziehen sich auf die JSON-Datei. Hier ist ein 2 × 2-Beispiel:

```json
{
  "tile_size": 64,
  "rows": [
    [{"file": "tiles/weg.png"}, {"file": "tiles/kurve.png", "flip_x": true}],
    [{"file": "tiles/boden.png"}, {"file": "tiles/weg.png", "flip_y": true}]
  ]
}
```

Ein leeres Feld kann als `null` eingetragen werden. Die Vorschau setzt die PNGs ohne Skalierung, Zwischenraum oder Filter zusammen. Prüfe jede betroffene Kontaktkante in der vorgesehenen Orientierung. Nimm bei Ecken mindestens die vier angrenzenden Felder zusammen und bei Wiederholungen ein 3 × 3-Raster. Prüfe in Spielgröße und vergrößert, ob die vorgesehenen Konturen auf demselben HD-Pixel zusammentreffen, Alpha-Lücken sichtbar sind oder Licht und Farbe an der Kante springen. Bewerte nur die geplanten durchlaufenden Merkmale auf exakte Ausrichtung. Halte Auffälligkeiten mit Kachel-IDs, Seite und Bildkoordinate fest.

## 4. In der Spielansicht abnehmen

Verwende dieselbe Szene und denselben Kamerapunkt für Ausgangs- und Kandidatenbild. Prüfe zuerst im Stand und dann entlang der aufgezeichneten Strecke in den vorgesehenen Skalierungsmodi. Achte auf Linien beim Scrollen, Ebenen und Verdeckungen sowie bei animierten Kacheln auf alle betroffenen Zustände. Ist eine Linie in der ungefilterten Vorschau sichtbar, prüfe zuerst Bild, Raster und Tile-Zuordnung. Tritt sie nur im Spiel auf, prüfe zuerst die tatsächlich verwendete Zuordnung, Darstellung und Filterung. Speichere die relevanten Prüfbelege und die Anzeigeeinstellungen.

Die Charge ist **abgenommen**, wenn das Paket gültig ist, die geplanten Kontakte in der Vorschau stimmen und im Spiel keine sichtbaren Lücken, Kontursprünge oder flackernden Nähte auftreten. Texturdetails, die nur vergrößert auffallen und keine geplante Kontur unterbrechen, können als Restpunkte erfasst werden. Ist eine Pflichtprüfung ausstehend oder fehlgeschlagen, bleibt die Charge offen. Wiederhole nach einer Korrektur die Prüfungen für die neue Revision einschließlich der von der Änderung betroffenen Nachbarn.

## Bildentwurf und Prüfung aufteilen

Für eigene Kacheldesigns kann eine Sitzung mit Bildwerkzeug den Bildentwurf direkt erzeugen. Lege den Entwurf bei der zugehörigen Revision ab. Die lokale Sitzung übernimmt anschließend Rasterprüfung, Zuschnitt, Vorschau und Paketprüfung. Für diese wiederholbaren Schritte bleiben dieselben Werkzeuge zuständig, auch wenn du die KI wechselst.

Wenn du eine zweite Sichtprüfung willst, übergib ihr die Kontaktvorschauen, die betroffenen Kachel-IDs und vorhandene Spielaufnahmen als Paket. Antigravity bietet sich an, wenn dein Emulator dort bereits eingerichtet ist. Claude kann dieselben Belege als unabhängige Sichtprüfung übernehmen. Verwende pro Charge eine dieser Alternativen und halte das Ergebnis in derselben Übergabedatei fest.

## KI wechseln oder unterbrechen

Aktualisiere nach jedem vorbereiteten, erzeugten oder geprüften Zwischenschritt die Übergabedatei. Halte aktuelle Revision, Status je Prüfung, Belegpfade und einen konkreten nächsten Schritt fest. So findet eine andere KI auch bei einem abrupten Sitzungsende den letzten belegten Stand. Übernimm Prüfergebnisse nur für die dort genannte Revision. Aktualisiere die Übergabedatei auch, wenn Bildbearbeitung, Sichtprüfung oder Emulator in der aktuellen Sitzung fehlen, und fahre mit den verfügbaren Prüfungen fort.

Verwende beim Wechsel denselben Prompt aus [Start und Fortschritt](#start-und-fortschritt).

## Formenbibliotheken: Innenräume und Figuren

Räume (Modul 7) und alle Figuren brauchen keine Einträge je Kachel. `tiles/rooms/shapes.bin` und `sprites/shapes.bin` enthalten jede 8x8-Kachel des Spiels einmal als 32x32 Palettenindizes; im Manifest stehen sie unter `room_shapes` und `sprite_shapes` (jeweils nur `file`).

- Texel: R = Farbe A + 16 * Farbe B (je 1..15), G = Mischung, B = Helligkeit (128 = unverändert), A = Deckung. Räume: 0 leer, 255 deckend, 129 bis 253 lässt den Boden des Raums mit dem Anteil (255 − A) / 127 durchscheinen. A = 254 in den ersten 1 bis 6 Texeln kennzeichnet die Bodenart (`HdShapeGround` in `hd_shape_store.h`). Hat die eigene Ebene keinen Boden, wird auf der anderen gesucht. Kacheln der Bodenart 1 bekommen im Shader weiche Helligkeitsflecken gegen die Wiederholung. Eine glatte Kontur darf die Ecke eines sichtbaren Pixels aussparen (darunter liegt das Spielbild); durchsichtige Pixel bleiben leer. Figuren: weiche Deckung.
- Schlüssel: FNV-1a-64 über die 64 Farbindizes. Räume nehmen die kleinste der vier Spiegelungen, Figuren die Kachel, wie sie im VRAM steht.
- Packen: `python3 scripts/hd_pack_shapes.py --out sprites/shapes.bin basis/hd.bin link/hd.bin`. Spätere Dateien ersetzen Kacheln früherer. Gleiche Kacheln und Kacheln, deren Indizes alle um 8 höher liegen, werden einmal gespeichert. Aufbau der Datei: `hd_shape_store.h`.
- Erkannt wird der Inhalt im VRAM, gefärbt mit der aktuellen Palette. Animationen, Türen, Schalter und andere Paletten funktionieren daher von selbst.
- Gegenstände zum Heben und Schieben liegen als Kachel im Raum oder auf der Oberwelt und bewegen sich als Figur. Beide müssen dieselbe Zeichnung haben: nach Änderungen `scripts/hd_figures/haus/gleich.sh` ausführen.
- Unbekannte Kacheln bleiben klassisch. In Links Haus (0x104) gehen die gemalten Kacheln vor. Eigene Link-Grafiken (ZSPR) stehen nicht in der Bibliothek und bleiben klassisch.
- Die Bibliotheken bleiben gepackt im Speicher. Entpackt sind nur die Kacheln im VRAM und zuletzt benutzte: 512 Zellen für Räume (2 MiB), 1024 für Figuren (4 MiB). HUD, größter Atlas und Zellen zusammen müssen in `max_total_decoded_bytes` passen (`python3 scripts/hd_validate_pack.py` zeigt den Stand).
