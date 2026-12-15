# Moon Pearl – Aufgaben für HD-Figuren

[Umsetzungsplan](HD-Figuren.md) · [Bestehende Diorama-Aufgaben](Tasks.md) · [HD-Grafik für die gesamte Spielwelt](HD-Grafik-Tasks.md)

## 1. Stilprobe

- [ ] Kapitel 2 vor dem Ostpalast und Kapitel 8 vor dem Skelettwald als feste Vergleichsszenen sichern. Zoom und Filterwerte festhalten.
- [ ] Eigenständige 2D-Testfigur von vorn, von der Seite und von hinten entwerfen.
- [ ] Zwei Varianten mit unterschiedlicher Detaildichte in Spielgröße nebeneinander prüfen.
- [ ] Konturstärke, Palette, Schattenstufen und Beispielansichten der gewählten Variante dokumentieren.

## 2. Figurensatz und Maßstab

- [ ] Dieselbe Standpose in 2× und 4× bei gleichem Fußpunkt und gleicher Bildschirmgröße vergleichen.
- [ ] PNG und JSON mit Maßstab, Posen, Richtungen, Ankerpunkten und Bildausschnitten anlegen.
- [ ] Automatisierte Tests für ungültige Maße, fehlende Bilder, doppelte Kennungen und unvollständige Aktionen ergänzen.
- [ ] Sicherstellen, dass ein fehlerhafter Satz die ausgewählte Original- oder ZSPR-Grafik erhält.

## 3. Erster Prototyp

- [ ] Körper, Ausrüstung, Schatten, Blickrichtung und Priorität für die Standpose protokollieren.
- [ ] Sichtbare und verdeckte Bereiche in einer Diagnoseansicht kennzeichnen.
- [ ] Testfigur in Bildschirmauflösung zeichnen. Ränder auf helle Säume, doppelte Konturen und Löcher prüfen.
- [ ] Hinter einem Baum, in einer Tür und beim Kreuzen einer zweiten Figur auf korrekte Verdeckung prüfen.
- [ ] Original, HD allein, Diorama allein und HD mit Diorama aus demselben Spielstand vergleichen.
- [ ] Kantenglättung mit 0 %, 80 % und 100 % testen. Auf wieder auftauchende Originalpixel achten.
- [ ] Vor weiteren Zeichnungen festhalten, ob Verdeckung, Maßstab und Stil überzeugen.

## 4. Bewegung

- [ ] Gehzyklus in vier Richtungen vollständig abdecken. Im Stand, beim Scrollen und bei schnellen Richtungswechseln aufnehmen.
- [ ] Füße, Schatten und Ausrüstung auf Versatz prüfen. Animationstempo mit dem Original vergleichen.
- [ ] Für jede Aktion vorhandene und fehlende Posen erfassen. Unvollständige Aktionen vollständig in bisheriger Grafik zeigen.
- [ ] Laufen, Heben, Tragen, Angriff und Gegenstände ergänzen.
- [ ] Schwimmen, Springen, Treffer, Verwandlung und Kleidungswechsel prüfen.
- [ ] Aufwand für Zeichnungen und technische Anpassungen anhand des ersten Gehzyklus neu schätzen.

## 5. Menü und Testbuild

- [ ] Option „HD-Figuren“ in Anzeige und Pausenmenü synchronisieren. Standard aus.
- [ ] Auswahl nach Neustart und Filterwechsel erhalten. ZSPR-Auswahl beim Abschalten wieder anzeigen.
- [ ] SDL und Ladefehler abfangen. Verständliche Hinweise in Deutsch, Englisch und Portugiesisch ergänzen.
- [ ] Vorschau und Auswahl bei 320 dp, 140 % Schriftgröße und im Querformat prüfen.
- [ ] Nach erfolgreichem Prototyp und Gehzyklus eine Test-APK mit dokumentierten Einschränkungen bereitstellen.

## 6. Abnahme und Erweiterung

| Szene | Bestanden, wenn … | Stand |
|---|---|---|
| Ostpalast, Außentreppe | die Füße beim Scrollen auf derselben Stufe bleiben und Details ruhig wirken | ☐ |
| Skelettwald, Durchgang | der Türrahmen die Figur korrekt verdeckt und nur ein Schatten erscheint | ☐ |
| Wasser und Brücken | eingetauchte Körperteile und Höhenwechsel der Originaldarstellung folgen | ☐ |
| Dialog, Inventar und Karte | die Figur keine Texte, Herzen oder Symbole überdeckt | ☐ |
| Speichern, Laden und Zurückspulen | die richtige Pose ohne sichtbares Nachbild erscheint | ☐ |
| HD aus oder fehlerhaft | Originalgrafik und eigene ZSPR-Auswahl unverändert funktionieren | ☐ |

- [ ] Gerät, Android-Version, Auflösung, Bildrate, Speicherbedarf und Ladezeit mit und ohne HD protokollieren.
- [ ] Ergebnisse im Stand und in Bewegung auf dem Zielgerät beurteilen.
- [ ] Erst anschließend einen Dorfbewohner und einen häufigen Gegner erproben. Weitere Figurensätze nach Aufwand priorisieren.
