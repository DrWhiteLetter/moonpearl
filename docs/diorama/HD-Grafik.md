# Moon Pearl – Arbeitsplan für HD-Grafik und HD-Figuren

Ausgangspunkt ist **Moon Pearl Diorama 0.2.0**. Ziel ist eine optionale, schärfere und ruhige 2D-Darstellung auf Android-Telefonen und Tablets. Die ersten Vergleiche und Vorabversionen entstehen im Android-Emulator. Das Pixel 10a dient später zum Test von Darstellung, Touch-Bedienung und Leistung auf echter Hardware.

[Diorama-Basis](Umsetzungsplan.md) · [Diorama-Testszenen](Tasks.md#5-qualität-und-leistung) · [Messprotokoll](#messprotokoll) · [Workflow starten](#workflow-starten)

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

## 4. HD-Figuren mit einer Pose erproben

Diorama bearbeitet das zusammengesetzte Bild. Für eine HD-Figur muss der Renderer zusätzlich wissen, wo die Figur steht und welche Spielobjekte sie verdecken. Eine einzelne Pose genügt, um diesen Darstellungsweg vor dem Zeichnen ganzer Bewegungsabläufe zu prüfen.

### Stil und Dateiformat

- [ ] Eine eigene 2D-Testfigur von vorn, von der Seite und von hinten entwerfen. Zwei Detailstufen bei normaler Spielgröße in beiden Vergleichsszenen prüfen. Konturstärke, Palette und Schattenstufen für Figuren und Umgebung festhalten. (Sol, niedrig) <!-- hd:figures-style build -->
- [ ] Eine Standpose in 2× und 4× am gleichen Fußpunkt vergleichen. Bei der vorhandenen Vorschau mit 16 × 24 Spielpixeln entspricht das 32 × 48 bzw. 64 × 96 Bildpixeln. Die Figur belegt bei beiden Varianten dieselbe Spielfläche. (Terra, niedrig) <!-- hd:figures-resolution game -->
- [ ] Ein transparentes PNG und eine JSON-Beschreibung mit Formatversion, Maßstab, Bildausschnitten, Posen, Richtungen, Fußpunkten und gegebenenfalls separater Ausrüstung anlegen. Positionen in Spielpixeln und Bildausschnitte in PNG-Pixeln angeben. (Sol, niedrig) <!-- hd:figures-format build -->
- [ ] Größen- und Speichergrenzen, ungültige Maße, doppelte Kennungen, fehlende Bilder und unvollständige Aktionen automatisiert prüfen. Bei unklarer Zuordnung oder einem Ladefehler die vollständige Pose mit der bisherigen Grafik einschließlich ZSPR darstellen. (Sol, mittel) <!-- hd:figures-validation build -->

### Darstellung und Verdeckung

- [ ] Für die Standpose Körperteile, Ausrüstung, Schatten, Blickrichtung, Position und Zeichenpriorität protokollieren. In einer Diagnoseansicht sichtbare und verdeckte Bereiche markieren. (Sol, mittel) <!-- hd:figures-priority game -->
- [ ] Die ersetzten Teile beim Zeichnen auslassen und den Hintergrund darunter erhalten. Die HD-Pose in Bildschirmauflösung am Fußpunkt einfügen. Verdeckung durch Bäume, Türrahmen und andere Figuren testen. Der vorhandene Bodenschatten erscheint einmal. (Astra, hoch) <!-- hd:figures-occlusion game -->
- [ ] Bisherige Grafik, HD-Figur allein, Diorama allein und beide zusammen aus demselben Spielstand vergleichen. Die Welt wie bisher glätten, HD-Zeichnungen ohne erneute Glättung einfügen und Farben, Schatten und Miniatureffekt gemeinsam anwenden. Bei 0 %, 80 % und 100 % Kantenglättung nach Resten der ersetzten Figur suchen. (Astra, mittel) <!-- hd:figures-composition game -->
- [ ] **Abnahme der ersten Pose:** Die Figur bleibt beim Scrollen am richtigen Ort, wird in der richtigen Reihenfolge verdeckt und zeigt weder doppelte Konturen noch Löcher. Erst danach weitere Posen zeichnen. (Terra, niedrig) <!-- hd:figures-pose-review game -->

### Bewegung und Bedienung

- [ ] Einen vollständigen Gehzyklus in vier Richtungen ergänzen. Beim schnellen Richtungswechsel Fußpunkt, Spiegelung, Schatten, Ausrüstung und Animationstempo prüfen. Zeichenzeit, Integration und Korrekturen getrennt erfassen. (Sol, mittel) <!-- hd:figures-walk game -->
- [ ] Die Option „HD-Figuren“ in Anzeige und Pausenmenü synchronisieren, standardmäßig ausschalten und unabhängig vom Filter speichern. Neustart, Filterwechsel, Abschalten, SDL und fehlerhafte Pakete prüfen. Die gewählte ZSPR-Grafik muss bei der Rückkehr zur bisherigen Darstellung verfügbar sein. (Sol, niedrig) <!-- hd:figures-settings build -->
- [ ] Fehlende Aktionen im Spiel vollständig in der bisherigen Grafik zeigen und in den Versionshinweisen festhalten. (Sol, niedrig) <!-- hd:figures-fallback build -->
- [ ] Weitere Aktionen nach Aufwand priorisieren. Mit Laufen, Heben, Tragen, Angriff und Gegenständen beginnen. Danach Schwimmen, Springen, Trefferblinken, Verwandlungen und Kleidung prüfen. Einen Dorfbewohner und einen häufigen Gegner erproben, um Gespräche und mehrere Figuren zugleich zu testen. (Sol, mittel) <!-- hd:figures-actions game -->

#### Abnahme der HD-Figuren

- [ ] **Ostpalast:** Beim Scrollen bleiben die Füße auf derselben Stufe und feine Details wirken ruhig. (Terra, niedrig) <!-- hd:figures-palace game -->
- [ ] **Skelettwald:** Der Türrahmen verdeckt die Figur korrekt. Ein einzelner Schatten ist sichtbar. (Terra, niedrig) <!-- hd:figures-woods game -->
- [ ] **Wasser und Brücken:** Eintauchen und Höhenwechsel folgen der bisherigen Darstellung. (Terra, niedrig) <!-- hd:figures-water game -->
- [ ] **Dialog, Inventar und Karte:** Texte, Herzen und Symbole bleiben sichtbar. (Terra, niedrig) <!-- hd:figures-hud game -->
- [ ] **Speichern, Laden und Zurückspulen:** Auch bei einem Posenwechsel erscheint die richtige Pose ohne Nachbild. (Terra, niedrig) <!-- hd:figures-save game -->
- [ ] **HD aus oder fehlerhaft:** Bisherige Grafik und eigene ZSPR-Auswahl funktionieren. (Terra, niedrig) <!-- hd:figures-disabled game -->

- [ ] Nach den Figurentests eine lokale HD-Figuren-Vorabversion erstellen und die abgedeckten Aktionen festhalten. (Luna, niedrig) <!-- hd:figures-preview preview -->

## 5. HD-Spielwelt mit einem kleinen Bereich erproben

- [ ] Vor dem Ostpalast Boden, Steinkante und Treppe als zusammenhängende Testszene festlegen. Kacheln, Farbsätze, Spiegelungen, Ebenen und Animationen erfassen. Prüfen, ob dieselbe Speicherposition je nach Szene unterschiedliche Inhalte hat. Zuordnungen anhand von Bildinhalt, Kontext und Varianten testen. (Sol, mittel) <!-- hd:world-mapping game -->
- [ ] Eigene oder zur Bearbeitung bereitgestellte Grafiken für den Testbereich in 2× und 4× vergleichen. Eine 8 × 8 große Kachel entspricht dabei 16 × 16 bzw. 32 × 32 Bildpixeln. Perspektive, Farbkontrast und Größenverhältnisse mit den HD-Figuren abstimmen. (Terra, niedrig) <!-- hd:world-style game -->
- [ ] Paketversion, Maßstab, Bildausschnitte, Koordinaten und Grenzen möglichst mit den Figuren teilen. Die Paketoption „HD+“ bei einem geprüften Paket anbieten und HD-Figuren separat schaltbar halten. Fehlende Zuordnungen mit der bisherigen Grafik darstellen. Bei defekten Paketen, Speichermangel oder SDL auf die bisherige Darstellung zurückfallen. (Sol, mittel) <!-- hd:world-package build -->
- [ ] Bisherige und neue Flächen mit denselben Kamerakoordinaten zusammensetzen. Treppen unter Figuren, Türrahmen davor zeichnen. Verdeckung, Transparenz und Helligkeitswechsel prüfen. HD-Flächen vor zweiter Glättung schützen und gemeinsame Beleuchtung einmal anwenden. (Astra, hoch) <!-- hd:world-composition game -->
- [ ] **Abnahme vor dem Ausbau:** Kamerafahrten in vier Richtungen zeigen keine Fugen, doppelten Konturen oder zitternden Übergänge. Raumwechsel, Speichern, Laden und Zurückspulen liefern die erwarteten Grafiken. Beurteilen, ob die zusätzlichen Details bei normalem Sitzabstand sichtbar sind und welcher Aufwand für eine ganze Region entsteht. (Terra, niedrig) <!-- hd:world-review game -->
- [ ] Nach erfolgreicher Abnahme eine zusammenhängende Region ausbauen. Mit Wegen, Wiesen und Mauern beginnen, dann Bäume, Gebäude und Innenräume ergänzen. Wasser, Wetter, Animationen und wechselnde Paletten prüfen. Anzeigen und Schrift mit Zahlen, Umlauten, ß und langen Dialogen testen. Weltkarte, Zoom und Markierungen separat behandeln. (Sol, mittel) <!-- hd:world-expansion game -->

## 6. Android-Vorabversion prüfen

- [ ] Deutsche, englische und portugiesische Menüs sowie schmale Fenster ab 320 dp, Querformat und 140 % Schriftgröße im Emulator prüfen. Aktive Grafikoptionen und den Weg zurück zur bisherigen Ansicht im Menü erkennbar machen. (Terra, niedrig) <!-- hd:android-ui emulator -->
- [ ] Die [Diorama-Testszenen](Tasks.md#5-qualität-und-leistung) mit denselben Spielständen und mehreren Android-Bildgrößen wiederholen. Verhalten bei Speichern, Neustart, Zurückspulen und einem Filterwechsel kontrollieren. (Terra, niedrig) <!-- hd:android-regression game -->
- [ ] Eine lokale HD-Vorabversion mit SHA-256 und Laufbericht erstellen. Die Installation und den Start im Emulator prüfen. (Luna, niedrig) <!-- hd:android-preview preview -->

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
| HD-Figur | | | | | |
| HD-Spielwelt | | | | | |

**Auswertung:** Gewählte Variante, verbleibende Fehler und nächste Änderung eintragen.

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
- Figurenvorschau in [LinkSprites.kt](../../app/src/main/java/io/github/doutorraposo/moonpearl/LinkSprites.kt), Posen in [player_oam.c](../../external/zelda3/src/player_oam.c) sowie Ebenen und Verdeckung in [ppu.c](../../external/zelda3/snes/ppu.c). Native Änderungen im Ordner [patches/zelda3](../../patches/zelda3) pflegen.
