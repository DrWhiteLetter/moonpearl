# Moon Pearl – Aufgaben für den Diorama-Modus

[Zum Umsetzungsplan](Umsetzungsplan.md) · Zielversion **0.2.0** · [Weiterentwicklung: HD-Figuren](HD-Figuren-Tasks.md) · [HD-Grafik für die gesamte Spielwelt](HD-Grafik-Tasks.md)

## 0.2.0-alpha

### 1. Pixelglättung

- [x] Eine feste Vergleichsszene mit Figuren, Vegetation und feinen Kanten auswählen.
- [x] Original, xBR und OmniScale in dieser Szene vergleichen und die Basis festlegen.
- [x] Ein eigenes GLSL-Preset für „Diorama“ anlegen und als optionalen Bildfilter registrieren.
- [x] Zwischen Diorama und Originalgrafik im laufenden Spiel wechseln und kleine Details prüfen.

Vergleich im Android-Emulator (API 36, OpenGL ES) am Start von Kapitel 8 vor dem Skelettwald. Im pausierten Spiel unter „Bild“ zwischen scharfen Pixeln, xBR, OmniScale und Diorama wechseln. OmniScale wirkte am Waldboden weicher. Für Diorama fiel die Wahl auf [xBR mit aktiviertem Detailerhalt](../../app/src/main/assets/shaders/diorama/diorama.glslp). Grashalme, Schildkonturen und Herzen blieben im Vergleich gut erkennbar. Der Wechsel zurück zu scharfen Pixeln und erneut zu Diorama funktionierte ohne Neustart.

### 2. Farben und Beleuchtung

- [x] Warme Farbtöne und kräftigeres Grün abstimmen.
- [x] Den Lichtschein auf helle Stellen begrenzen und Überstrahlung prüfen.
- [x] Schatten verstärken und die Sichtbarkeit dunkler Durchgänge kontrollieren.

Im Android-Emulator (API 36, OpenGL ES) mit 65 % Farbintensität, 35 % Lichtschein und 40 % Schattenintensität geprüft. Am Ausgang des Ostpalasts (Kapitel 2) blieben im Vergleich zur ersten Alpha die Punkte auf der hellen Fläche und die Muster der Säulen sichtbar. Im Skelettwald (Kapitel 8) waren Treppe, rechter Durchgang und Gegner im Eingangsraum erkennbar. Der [Lichtfilter](../../app/src/main/assets/shaders/diorama/lighting.glsl) läuft nach der Pixelglättung.

### 3. Miniatureffekt und Alpha

- [x] Oben und unten eine weich ansteigende Unschärfe mit scharfer Bildmitte einbauen.
- [x] Die äußersten Bildränder dezent abdunkeln.
- [x] Herzen, Gegenstände und Figuren am Bildrand auf Lesbarkeit prüfen.
- [x] Alpha mit den Startwerten aus dem Plan bauen und zum Test bereitstellen.
- [ ] Original und Diorama auf dem Zielgerät vergleichen und gewünschte Änderungen festhalten.

[Alpha 3](https://github.com/DrWhiteLetter/moonpearl/releases/tag/diorama-0.2.0-alpha.3) im Emulator (Android API 36, OpenGL ES) als Update von Alpha 1 geprüft. In Kapitel 2 vor dem Ostpalast zwischen Original und Diorama gewechselt. Herzen, Zähler und Bogen blieben lesbar. Beim Betreten des Palasts war die Spielfigur am unteren Rand leicht weicher und weiterhin erkennbar. Vergleich und Leistung auf dem Zielgerät stehen aus.

## 0.2.0-beta

### 4. Menü und Einstellungen

- [x] Die Auswahl in den Anzeigeeinstellungen und im Spielmenü synchronisieren.
- [x] Regler für Kantenglättung, Farbintensität, Lichtschein, Schattenintensität und Miniatureffekt ergänzen.
- [x] Für jeden Regler 0 %, Startwert und 100 % prüfen.
- [x] Änderungen im laufenden Spiel anzeigen und nach einem Neustart wiederherstellen.
- [x] „Standardwerte wiederherstellen“ umsetzen und prüfen.
- [x] Menütexte in Deutsch, Englisch und Portugiesisch ergänzen.
- [x] Platzbedarf bei 320 dp Breite, 140 % Schriftgröße und im Querformat prüfen.
- [x] Beta-APK für die Testszenen bereitstellen.

[Beta 1](https://github.com/DrWhiteLetter/moonpearl/releases/tag/diorama-0.2.0-beta.1) im Android-Emulator (API 36, OpenGL ES) geprüft. Beide Menüs verwenden dieselben fünf Werte. Im Pausenmenü unter „Bild“ nach der Auswahl von „Diorama“ nach unten scrollen. Die Vorschau reagiert direkt auf die Regler. Alle fünf Regler mit 0 %, Startwert und 100 % sowie das Zurücksetzen in beiden Menüs geprüft. Nach dem Neustart wurde der geänderte Miniaturwert übernommen. Die deutsche Oberfläche wurde bei 320 dp Breite und im Querformat mit 140 % Schriftgröße geprüft. Bei wenig Platz öffnet die Schaltfläche über der Filterliste die Menüauswahl. 56 automatisierte Tests bestanden.

### 5. Qualität und Leistung

Für den Vergleich denselben Spielstand und Bildausschnitt verwenden. Gerät, Android-Version, Auflösung, Filterwerte und Bildrate mit und ohne Filter festhalten.

| Erledigt | Testszene | Prüfkriterium |
|---|---|---|
| ☐ | Oberwelt bei Tageslicht | Helle Flächen behalten Struktur und die Wege bleiben klar erkennbar. |
| ☐ | Schattenwelt | Dunkle Farbtöne bleiben unterscheidbar. |
| ☐ | Wald und Wasser | Beim Scrollen flimmern Blätter und Wellen möglichst wenig. |
| ☐ | Innenräume und Verliese | Türen, Treppen und Gegner sind im Schatten sichtbar. |
| ☐ | Regen und Gewitter | Blitze und Regentropfen überstrahlen die Szene nicht. |
| ☐ | Kämpfe und Animationen | Bewegte Figuren und kleine Objekte bleiben erkennbar. |
| ☐ | Deutsche Dialoge | Umlaute, ß und Satzzeichen sind auch am Bildrand lesbar. |
| ☐ | Inventar und Weltkarte | Symbole, Zahlen und Kartenmarkierungen bleiben klar. |
| ☐ | Breitbild | Die Bildmitte bleibt scharf und die Statusanzeigen sind lesbar. |
| ☐ | Vor- und Zurückspulen | Nach dem Wechsel zum Normaltempo läuft das Bild stabil. |
| ☐ | Speichern und Laden | Spielstände lassen sich auch nach einem Filterwechsel laden. |

- [ ] Auf dem Zielgerät prüfen, ob bei normalem Tempo über längere Zeit 60 FPS erreicht werden.
- [ ] Bei Bedarf Lichtschein und Unschärfe vereinfachen und erneut messen.
- [ ] Bei schlechter Lesbarkeit die Filterwirkung auf Dialoge und Statusanzeigen reduzieren.
- [ ] Rückfall auf Standardgrafik bei Filterfehlern und Verhalten mit SDL prüfen.
- [ ] Standardwerte nach den Tests festlegen und offene Einschränkungen dokumentieren.

## 0.2.0

### 6. Veröffentlichung

- [ ] Automatisierte Tests ausführen und Ergebnisse prüfen.
- [ ] APK mit passender App-ID, bisheriger Signatur und höherem Versionscode bauen.
- [ ] Update von 0.1.1 testen und Spieldaten, Spielstände, App-Sprache und Dialogsprache kontrollieren.
- [ ] Änderungen in den Fork übertragen und Release mit APK und Versionshinweisen veröffentlichen.
- [ ] Download prüfen und SHA-256 mit der lokal getesteten APK vergleichen.
