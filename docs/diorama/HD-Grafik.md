# Moon Pearl – Arbeitsplan für HD-Grafik und HD-Figuren

Ausgangspunkt ist **Moon Pearl Diorama 0.3.0-hd.diorama-preview**. Ziel ist das komplette **A Link to the Past** auf Android in moderner, einheitlicher HD-Grafik auf Basis von **Tile-IDs, HD-HUD, OpenGL-ES-Beleuchtung und Original-Sprite-Sheets** (statt einzelner umgebauter Raumbilder). Die ersten Vergleiche entstehen im Android-Emulator. Das Pixel 10a dient später zur Abnahme von Darstellung, Bedienung und Leistung.

[HD-Umsetzungsplan](HD-Umsetzungsplan.md) · [Diorama-Basis (0.2.0)](Umsetzungsplan.md) · [Diorama-Testszenen](Tasks.md#5-qualität-und-leistung) · [Messprotokoll](#messprotokoll) · [Workflow starten](#workflow-starten)

**Modellwahl.** Luna (`gpt-6-luna`) für Routineprüfungen und Protokolle, Terra (`gpt-6.1-terra`) für Bild- und UI-Prüfungen, Sol (`gpt-6.2-sol`) für Code und Tests, Astra (`gpt-6.3-astra`) für komplexe Änderungen am Renderer. Die Klammern am Ende der Aufgaben steuern Modell und Denkstufe des Workflows.

## 1. Vergleich im Android-Emulator aufbauen

- [x] Die Android-Bildausgabe prüfen und protokollieren, wo interne Spielauflösung, Fenstergröße, OpenGL-Zeichenfläche und sichtbarer Bildausschnitt bestimmt werden. Eine abschaltbare Diagnose für diese Werte, den Filter und die Bildzeit ergänzen. (Sol, niedrig) <!-- hd:baseline-diagnostic build -->
- [x] Im Emulator in Kapitel 2 am Ostpalast und in Kapitel 8 am Skelettwald je einen festen Spielstand, Kamerapunkt und eine kurze Laufstrecke sichern. API-Level, Bildschirmgröße, Seitenverhältnis und Grafik-Backend im Messprotokoll festhalten. (Terra, niedrig) <!-- hd:baseline-scenes game -->
- [x] Scharfe Pixel, xBR und Diorama 0.2.0 bei gleicher Szene im Querformat vergleichen. Zwei unterschiedlich große Emulator-Konfigurationen nutzen. Ausschnitt, Proportionen, Sichtbarkeit der Herzen und Flimmern in Bewegung dokumentieren. (Terra, niedrig) <!-- hd:baseline-render game -->

## 2. Android-Skalierung und Bedienung

- [x] Berechnung für Einpassen, Pixelgenau und Ausfüllen abdecken. Bei zu kleiner Zeichenfläche Pixelgenau durch Einpassen ersetzen. Zentrierung, Beschnitt und nicht ganzzahlige Verhältnisse mit automatisierten Tests prüfen. (Sol, mittel) <!-- hd:scaling-modes build -->
- [x] Die aktuelle Zeichenfläche bei Start, Größenänderung und Rückkehr in die App auswerten. Bei einem Formatwechsel, der einen Neustart erfordert, die laufende Szene im vorhandenen Format einpassen. (Sol, mittel) <!-- hd:scaling-lifecycle build -->
- [x] Im Emulator kleines Telefon und größeres Layout vergleichen. Herzleiste, touchbasierte Steuerung, Pausenmenü, große Schrift und Wiederaufnahme prüfen. Bildschirmfüllung und vorhandene Filteroptionen bei diesem Vergleich einbeziehen. (Terra, niedrig) <!-- hd:scaling-ui emulator -->
- [x] Eine lokale Android-Vorabversion der Skalierung erzeugen. Das [Messprotokoll](#messprotokoll) und Hinweise zu geprüften Emulator-Konfigurationen im Laufbericht festhalten. (Luna, niedrig) <!-- hd:scaling-preview preview -->

## 3. Diorama HD abstimmen

- [x] Scharfe Pixel, Sharp Bilinear, xBR, OmniScale und Diorama 0.2.0 als Referenz vergleichen. Bei Diorama zuerst Lichtschein und Miniatureffekt auf 0 % setzen und anschließend einzeln anheben. (Terra, niedrig) <!-- hd:diorama-reference game -->
- [x] Direkte Skalierung sowie 2×- und 4×-Zwischenstufen bei identischer Ausgabegröße vergleichen. Jede Zwischenstufe genau einmal auf die Zeichenfläche skalieren. (Sol, mittel) <!-- hd:diorama-scaling game -->
- [x] Eine schwache Schärfung mit Begrenzung auf benachbarte Helligkeitswerte bei Bedarf erproben. Helle Säume, Doppelkonturen, Flimmern und schwer lesbare Umlaute in Bewegung prüfen. (Sol, mittel) <!-- hd:diorama-sharpen game -->
- [x] Volle und reduzierte Effektauflösung im Emulator nach Bildqualität, Bildzeit und Speicherverbrauch vergleichen. Zwischenspeicher bei Größenänderungen erneuern. Die Performance-Messung am Pixel für später vormerken. (Sol, mittel) <!-- hd:diorama-effects game -->
- [x] Die bevorzugte Kombination als optionales Profil „Diorama HD“ in **Einstellungen → Anzeige** und **Pausenmenü → Bild** anbieten. Alle fünf vorhandenen Regler, gespeicherten Werte und eigene Shader beim Profilwechsel prüfen. (Sol, niedrig) <!-- hd:diorama-profile build -->
- [x] **Abnahme:** Bodenmuster und Figuren mit der Referenz aus Etappe 1 vergleichen. Schrift, Herzen und dunkle Durchgänge prüfen. Die gewählte Einstellung samt Vergleichsaufnahmen dokumentieren. (Terra, niedrig) <!-- hd:diorama-review game -->
- [x] Eine lokale Diorama-HD-Vorabversion samt bekannten Einschränkungen für einen späteren Test auf dem Pixel 10a erstellen. (Luna, niedrig) <!-- hd:diorama-preview preview -->

## 4. Asset-Export & Tile-Katalog aus `zelda3_assets.dat`

[HD-Kachelworkflow für neue Chargen und KI-Wechsel](HD-Kachelworkflow.md)

Ziel ist eine reproduzierbare Arbeitsgrundlage: Statt fertige Szenenbilder zu zerschneiden, werden die echten SNES-Kacheln (`kBgGfx`, `kMap16ToMap8`), Link-Frames, Sprite-Sheets (`kSprGfx`) und HUD-/Schriftdaten mit ihren aktiven Paletten als saubere RGBA-PNGs im `4×`-Raster (`32×32` pro `8×8`-Tile bzw. `64×64` pro `16×16`-Block) samt JSON-Index exportierbar und prüfbar gemacht.

- [x] Einen reproduzierbaren Python-Exporter für `zelda3_assets.dat` entwickeln, der Hintergrund-Tilesets (`kBgGfx`, `kMap16ToMap8`), Links Sprite-Sheet, die häufigsten Gegner-/Prop-Sheets (`kSprGfx`) sowie HUD-Icons und Dialogschrift (DE/EN) mit Szenenpaletten in 1× und als bearbeitbare 4×-Rastervorlagen (PNG + JSON-Metadaten) ausgibt und die Export-Pfade dokumentiert. (Sol, mittel) <!-- hd:tiles-extract build -->
- [x] Das gemeinsame HD-Paketformat (`4×`, RGBA-PNG + JSON-Manifest) samt automatisiertem Raster-, Abmessungs-, Alpha-Saum- und 3×3-Nahtvalidator festlegen und mit einem ersten technischen Test-Tileset (Start-Haus-Boden/Wände und Oberwelt-Gras/Weg) absichern; bei fehlerhaftem oder unvollständigem Paket fällt das Spiel vollständig auf die bisherige Grafik zurück. (Sol, mittel) <!-- hd:tiles-pilot-pack build -->

## 5. HD-HUD, Schrift & Menüs in Ausgabeauflösung

- [x] Dialogschrift inkl. deutscher Umlaute (`ä, ö, ü, ß`), Satzzeichen und Zahlen sowie Dialograhmen in Ausgabeauflösung über OpenGL ES rendern und vor Miniatur-Unschärfe sowie Überstrahlung schützen; Umlaute und lange deutsche Dialoge im Emulator prüfen. (Sol, mittel) <!-- hd:hud-font game -->
- [x] Herzen, Rubine, Schlüssel, Bomben, Pfeile, Item-Boxen und Kartenanzeigen als gestochen scharfes 4×-HUD-Set umsetzen und sowohl mit „Diorama HD“ als auch mit „Scharfe Pixel“ im Pausen- und Spielbetrieb testen. (Terra, niedrig) <!-- hd:hud-icons game -->

## 6. Tile-ID-Renderer & Diorama-HD-Beleuchtung

- [x] Im nativen Renderer (`zelda3`-Patch + OpenGL ES) die gerenderten `BG1`/`BG2`-Kacheln deterministisch über Kachel-ID (`kBgGfx` / `VRAM` / `Map16` + Paletten-Kontext, Flip und Priorität) dem geladenen 4×-HD-Tileset zuordnen; fehlende Kacheln zeichnen weiter das Original-Tile ohne Lücken. (Astra, hoch) <!-- hd:tile-lookup game -->
- [x] HD-Kacheln im Diorama-Pfad vor doppelter xBR-Glättung schützen und mit einer gemeinsamen Beleuchtungsstufe kombinieren (weiche Kontakt- und Schlagschatten an Wänden, Bäumen und Props, dezentes Lampen-/Fackellicht, optionales Material-Shading). (Astra, hoch) <!-- hd:tile-lighting game -->
- [x] Animierte Hintergrundkacheln (Wasserwellen, Blumen, Fackeln) sowie dynamische Raum-Props (Vasen, Truhen, Büsche, Schalter) direkt über ihre Tile-/Zustands-ID im HD-Renderer synchronisieren und in Bewegung testen. (Sol, mittel) <!-- hd:tile-animations game -->
- [x] **Abnahme der Tile-Pilotbereiche:** Start-Haus plus weitere Innenräume sowie Oberwelt am Ostpalast und Skelettwald bei Kamerafahrten in vier Richtungen auf nahtlose Übergänge, exakte Kollision, Ebenenpriorität, Speichern/Zurückspulen und flüssige Bildzeit prüfen. (Terra, niedrig) <!-- hd:tile-pilot-review game -->

## 7. HD-Link & häufige Figuren über Original-Sprite-Sheets

- [x] Einheitliches 4×-HD-Sprite-Sheet für Link direkt am Original-OAM-/Tile-Index-Layout (`player_oam.c` / `zelda3_assets.dat`) einbinden, inklusive automatischer Tunika-/Schild-Anpassung und lückenlosem Rückfall auf die bisherige Grafik (inkl. ZSPR) für nicht abgedeckte Posen. (Astra, hoch) <!-- hd:sprites-link-core game -->
- [x] Korrekte PPU-/OAM-Verdeckung (Bäume, Türrahmen, Dächer), Höhenwechsel (Treppen, Brücken, Eintauchen ins Wasser) und genau einen sauberen Bodenschatten für HD-Sprites in Haus, Ostpalast, Skelettwald und Wasserbereichen verifizieren. (Terra, niedrig) <!-- hd:sprites-occlusion game -->
- [x] Häufigste wiederkehrende Sprites (Soldaten, Herzen/Rubine, Vasen-/Buscheffekte, Dorfbewohner) über dasselbe Sprite-ID-System anbinden und mit mehreren Figuren gleichzeitig sowie in Gesprächen testen. (Sol, mittel) <!-- hd:sprites-common game -->

## 8. Bedienung, Android-Vorabversion & Pixel 10a

- [x] Getrennte Schalter für „HD-Welt (Tilesets)“ und „HD-Figuren“ in **Einstellungen → Anzeige** und **Pausenmenü → Bild** sauber synchronisieren (standardmäßig sicher abschaltbar, DE/EN/PT-Texte, SDL- und ZSPR-Rückfall getestet). (Sol, niedrig) <!-- hd:hd-settings build -->
- [x] Deutsche, englische und portugiesische Menüs sowie schmale Fenster ab 320 dp, Querformat und 140 % Schriftgröße im Emulator prüfen. Aktive Grafikoptionen und den Weg zurück zur bisherigen Ansicht erkennbar machen. (Terra, niedrig) <!-- hd:android-ui emulator -->
- [x] Die [Diorama-Testszenen](Tasks.md#5-qualität-und-leistung) mit denselben Spielständen und mehreren Android-Bildgrößen wiederholen (Speichern, Neustart, Zurückspulen, Filterwechsel, Dialoge, Inventar). (Terra, niedrig) <!-- hd:android-regression game -->
- [x] Eine lokale HD-Vorabversion mit SHA-256, abgedeckten Tilesets/Sprites und Laufbericht erstellen. Installation und Start im Emulator prüfen. (Luna, niedrig) <!-- hd:android-preview preview -->

### Später auf dem Pixel 10a

- [ ] Die Vorabversion auf dem Pixel installieren und dieselben Szenen bei normaler Spielgröße prüfen. Touch, Pausenmenü, Spielstände und Grafikoptionen testen. (selbst am Gerät) <!-- hd:pixel-install manual -->
- [ ] Je Profil nach kurzer Aufwärmphase zehn Minuten spielen. 60 FPS als Ziel verwenden und Bildzeit, Speicherbedarf, Erwärmung und auffällige Ruckler erfassen. (selbst am Gerät) <!-- hd:pixel-performance manual -->

## Messprotokoll

Pro Emulator-Konfiguration oder Android-Gerät eine Kopie verwenden. Unbekannte Werte als „unbekannt“ markieren. Schärfe im Stand, Flimmern beim Scrollen, sichtbare Bildränder und Lesbarkeit getrennt beurteilen.

| Umgebung | Eintrag |
|---|---|
| Emulator oder Gerät, API-Level, App-Build | Android-Emulator · offen |
| Fenster, Auflösung und Bildwiederholrate | offen |
| Grafik-Backend und Geräteprofil | offen |
| Spielstand und Strecke | Kapitel 2, Ostpalast, Treppe abwärts |
| Testdauer, Stromversorgung, Erwärmung | offen |

| Variante | Fenster und Zeichenfläche in px | Spielgröße und Bildausschnitt in px | Filter und Werte | FPS, Bildzeit im 95. Perzentil, Speicher, Ladezeit | Beobachtung und Bilddatei |
|---|---|---|---|---|---|
| Diorama 0.2.0 | | | | | |
| Einpassen oder Pixelgenau | | | | | |
| Diorama HD | | | | | |
| HD-HUD & Tile-ID-Welt | | | | | |
| HD-Link & Sprites | | | | | |

**Auswertung:** Gewählte Variante, verbleende Fehler und nächste Änderung eintragen.

## Workflow starten

Vorausgesetzt sind Python 3, eine angemeldete Codex-CLI und die Android-Buildumgebung des Projekts. Der Workflow sucht Codex im `PATH` und auf macOS auch in der VS-Code-Erweiterung. Mit `--codex` kannst du den Programmpfad direkt angeben. Einmalig ein Android-Emulatorprofil im Android Studio Device Manager anlegen. Mit `--avd` startet und beendet der Workflow dieses Profil bei Bedarf. Einen bereits laufenden Emulator kannst du mit `--emulator emulator-5554` auswählen.

```sh
python3 scripts/hd_workflow.py --plan
python3 scripts/hd_workflow.py --avd MoonPearlQA --assets ../zelda3_assets.dat
```

`--plan` zeigt die Reihenfolge und Modellwahl ohne Modellaufrufe. Verwende bei `--avd` den Namen deines Emulatorprofils. `--assets` verweist auf eigene lokale Spieldaten und wird nur für Spielszenen benötigt, wenn sie in der Preview-App noch fehlen. Du kannst sie auch über die App im Emulator importieren.

Der Workflow arbeitet im aktuellen Entwicklungscheckout in der Reihenfolge der Checkliste. Den abschließenden Gradle-Build und die Unit-Tests führt der Runner außerhalb der Codex-Sandbox aus. Ein Häkchen setzt er erst nach erfolgreicher Prüfung. Bei Szenen- und UI-Aufgaben stellt der Runner den laufenden Emulator bereit. Codex führt die jeweilige Prüfung aus und legt eine Aufnahme ab. Laufberichte, Prüfaufnahmen, APKs und Prüfsummen liegen unter `build/hd-workflow/`. Die **Moon Pearl HD Preview** hat eine eigene App-ID und eigene Spieldaten. Installationen, Commits, Pushes und Veröffentlichungen auf externen Zielen erfolgen separat.

Mit `--max-tasks 1` kannst du einen Schritt einzeln ausführen. `--token-budget 100000` setzt eine Schwelle für ungecachte Input-Tokens plus Output-Tokens eines Aufrufs. Der Runner weist gecachte Input-Tokens separat aus. Die Schwelle wird nach jeder Aufgabe geprüft, sodass der letzte Schritt sie überschreiten kann. Bei einem Fehler bleiben der aktuelle Arbeitsstand und die Protokolle erhalten. Ein neuer Aufruf setzt beim ersten offenen Automatikpunkt fort. Die späteren Geräteabnahmen kannst du direkt hier abhaken.

## Einstiegspunkte im Code

- Formatwahl und Spielstart über [AspectRatio.kt](../../app/src/main/java/io/github/doutorraposo/moonpearl/AspectRatio.kt) und [GameActivity.kt](../../app/src/main/java/io/github/doutorraposo/moonpearl/GameActivity.kt).
- Fenstergröße und Beschnitt in der [OpenGL-Ausgabe](../../external/zelda3/src/opengl.c) und im [Android-Patch](../../patches/zelda3/0007-opengl-es-output.patch).
- Filtervergleich mit dem [Diorama-Preset](../../app/src/main/assets/shaders/diorama/diorama.glslp) und dem [Lichtfilter](../../app/src/main/assets/shaders/diorama/lighting.glsl).
- Asset-Aufbau und Grafiktabellen in [compile_resources.py](../../external/zelda3/assets/compile_resources.py), [sprite_sheets.py](../../external/zelda3/assets/sprite_sheets.py) und [load_gfx.c](../../external/zelda3/src/load_gfx.c).
- Figurenvorschau in [LinkSprites.kt](../../app/src/main/java/io/github/doutorraposo/moonpearl/LinkSprites.kt), Posen in [player_oam.c](../../external/zelda3/src/player_oam.c) sowie Ebenen und Verdeckung in [ppu.c](../../external/zelda3/snes/ppu.c). Native Änderungen im Ordner [patches/zelda3](../../patches/zelda3) pflegen.
