# Moon Pearl – Umsetzungsplan für HD-Grafik

[Aufgaben und Messprotokoll](HD-Grafik-Tasks.md) · [Diorama-Basis](Umsetzungsplan.md) · [HD-Figuren](HD-Figuren.md)

**Erstes Ziel ist ein ruhiges, scharfes und vollständig sichtbares Spielbild auf dem externen Monitor des Pixel 10a.** Langfristig sollen fein gezeichnete 2D-Landschaften, Gebäude, Figuren und Anzeigen zusammenpassen. Das Projekt bleibt optional. Bestehende Spielstände, Steuerung, Sprachen und Grafikoptionen bleiben erhalten.

## Reihenfolge und Entscheidungen

| Etappe | Sichtbares Ergebnis | Entscheidung |
|---|---|---|
| 1. Bildausgabe | Messwerte und Vergleichsbilder im Desktop-Modus | Wo entsteht der Qualitätsverlust? |
| 2. Desktop-Alpha | Stabiles Bild bei Fensterwechsel und Vollbild | Reichen korrekte Skalierung und ein abgestimmtes Profil bereits aus? |
| 3. Diorama HD | Verbesserte Darstellung der gesamten bisherigen Spielwelt | Welcher Filter überzeugt in Bewegung auf dem Pixel 10a? |
| 4. HD+ Prototyp | Ein kleiner Bereich mit neu gezeichneten Flächen | Lässt sich die Welt ohne sichtbare Übergänge und Fehler ergänzen? |
| 5. Ausbau | Zusammenpassende Umgebungen, Figuren und Anzeigen | Welche Grafikgruppen lohnen sich als Nächstes? |
| 6. Freigabe | Geprüfte, abschaltbare Grafikprofile | Welche Qualitätsstufen laufen stabil auf dem Zielgerät? |

**Empfehlung:** Die Desktop-Alpha separat zum Test bereitstellen. Die ersten Verbesserungen können so schon genutzt werden, während die aufwendigere Arbeit an neuen Zeichnungen noch offen ist. Eine feste Zielversion und einen Gesamtaufwand erst nach den Messungen und der ersten fertig gezeichneten Szene festlegen.

## 1. Die Ursache am externen Bildschirm eingrenzen

Moon Pearl setzt das Spielbild normalerweise aus 256 Pixeln plus seitlicher Erweiterung und 224 oder 240 Zeilen zusammen. Die Weltkarte hat einen eigenen Darstellungsweg. Die OpenGL-Ausgabe fragt bereits die Größe ihrer Zeichenfläche ab. Der Diorama-Filter glättet bereits in der Größe des dargestellten Bildausschnitts. Ein Monitor mit hoher Auflösung allein verleiht den ursprünglichen Grafiken deshalb keine zusätzlichen Details.

Eine mögliche Fehlerquelle ist die automatische Formatwahl. Beim Spielstart nutzt die App die maximalen Bildschirmmaße. Im Desktop-Modus kann das aktuelle Fenster deutlich kleiner oder anders proportioniert sein. Ob das die schlechte Bildqualität verursacht, ist noch ungeprüft.

| Beobachtung | Vergleich | Mögliche Konsequenz |
|---|---|---|
| Alles wirkt unscharf, auch das Android-Menü | Monitorauflösung, aktives Eingangssignal, Desktop oder Spiegelung und Anschluss prüfen | Ausgabe über die Verbindung klären, bevor der Filter verändert wird |
| Das Menü ist scharf, die Spielwelt matschig | Scharfe Pixel, xBR und Diorama bei identischer Fenstergröße vergleichen | Filterstärke oder eine weitere Skalierung untersuchen |
| Kreise wirken oval oder Herzen fehlen | Fenster und Vollbild jeweils mit und ohne „Bildschirm ausfüllen“ vergleichen | Seitenverhältnis und Beschnitt korrigieren |
| Muster flimmern beim Laufen | Dieselbe Strecke mit ganzzahliger und frei angepasster Vergrößerung aufnehmen | Gleichmäßigere Skalierung priorisieren |
| Kanten sind scharf, Flächen bleiben grob | Spielbild in normalem Betrachtungsabstand beurteilen | Neu gezeichnete Details in Etappe 4 erproben |

Für den ersten Test Kapitel 2 vor dem Ostpalast verwenden. Ohne Bewegung zwischen den Filtern wechseln, danach dieselbe Treppe hinunterlaufen. Einen unkomprimierten Screenshot des externen Desktops und bei Abweichungen ein Foto des Monitors vergleichen. Den Test am Eingang des Skelettwalds in Kapitel 8 wiederholen. Für jeden Lauf die [Messvorlage](HD-Grafik-Tasks.md#messprotokoll) verwenden. Monitor, Anschluss und tatsächlich ausgegebene Auflösung sind noch offen.

## 2. Desktop-Alpha – Fenster und Skalierung

- Eine abschaltbare Diagnoseansicht zeigt die interne Spielauflösung, die tatsächliche Zeichenfläche in Pixeln, den genutzten Bildausschnitt, den Filter und die Bildrate. Android-Fenstermaße und Monitorsignal getrennt erfassen.
- Beim Start, Verschieben auf ein anderes Display, Maximieren und Verkleinern die Zeichenfläche neu bewerten. Änderungen der Darstellung dürfen weder die Kamera springen lassen noch den Spielstand verändern. Wenn ein anderes internes Breitbildformat einen Neustart erfordert, die laufende Szene im bisherigen Format vollständig einpassen.
- Drei Optionen vergleichen. **Einpassen** zeigt das vollständige Bild mit möglichen Balken. **Pixelgenau** verwendet den größten passenden ganzzahligen Faktor. **Ausfüllen** erhält den bisherigen bewussten Beschnitt. Bei zu kleinen Fenstern automatisch einpassen.
- Für den externen Bildschirm zunächst „Einpassen“ vorschlagen. Die bisherige Telefonansicht beibehalten. Die Wahl für Telefon und externes Display getrennt speichern und manuell umschaltbar machen.

Bei 224 Spielzeilen und 1080 verfügbaren Pixeln Höhe ergeben vierfache Pixel 896 Zeilen. Bei ausreichender Breite bleiben oben und unten je 92 Pixel frei. Der Vergleich mit einer fensterfüllenden Skalierung zeigt, ob die ruhigeren Konturen diese Balken rechtfertigen.

**Abnahme:** In „Einpassen“ bleiben alle Herzen und Bildränder sichtbar. Das Bild ist zentriert und behält seine Proportionen. Nach mehreren Fensterwechseln stimmen Darstellung und Touchpositionen weiterhin überein. Das Spiel läuft nach dem Trennen des Monitors auf dem Telefon weiter.

## 3. Diorama HD – das bestehende Bild verbessern

1. Scharfe Pixel, Sharp Bilinear, xBR, OmniScale und die bestehende Diorama-Beta als Vergleich sichern. Für einen ersten Desktop-Test Miniatureffekt und Lichtschein auf 0 % setzen und die übrigen Werte unverändert lassen. Anschließend beide Effekte einzeln wieder erhöhen.
2. Direktes Hochskalieren mit einer 2×- oder 4×-Zwischenstufe und genau einer abschließenden Anpassung an die Fenstergröße vergleichen. Keine zusätzliche Stufe übernehmen, wenn sie das Bild nur weicher oder langsamer macht.
3. Eine zurückhaltende Schärfung mit Begrenzung auf die Helligkeitswerte benachbarter Pixel testen. Helle Säume, Doppelkonturen, Flimmern in Gras und unlesbare Umlaute sind Ausschlussgründe. Neue Verfahren wie ScaleFX nur bei erkennbarem Bedarf nach Prüfung von Lizenz, OpenGL-ES-Kompatibilität und Laufzeit testen.
4. Eine sparsame Variante mit geringerer interner Effektauflösung gegen die volle Fensterauflösung messen. Die Ausgabe bleibt an das Fenster angepasst. Bei 4K enthält schon eine einzelne RGBA8-Zwischenfläche rund 31,6 MiB. Zwischenspeicher nur bei Größenänderungen erneuern und nach einem Displaywechsel freigeben.
5. Die beste Kombination als optionales Profil „Diorama HD“ in Einstellungen und Pausenmenü übernehmen. Die fünf bisherigen Regler und ihre persönlichen Werte erhalten. Eine zusätzliche Schärferegelung nur bei nachweisbarem Nutzen einführen.

**Abnahme:** Gegenüber der Beta sind Bodenmuster und Figuren auf dem Zielmonitor im Stand und beim Scrollen besser erkennbar. Schrift, Herzen und dunkle Durchgänge bleiben lesbar. Reicht ein vorhandener Filter mit angepassten Einstellungen aus, wird dieser als Profil genutzt.

## 4. HD+ – erste neu gezeichnete Landschaft

**Stil:** Zweidimensionale Zeichnungen mit wenigen Farbstufen, feinen Konturen und zurückhaltenden Materialdetails. Link’s Awakening und Echoes of Wisdom dienen als Orientierung für klare Formen und gut lesbare Flächen. Perspektive, Farbkontrast und Größenverhältnisse der bisherigen Welt bleiben maßgeblich. Eigene oder zur Bearbeitung bereitgestellte Grafiken verwenden.

**Testbereich:** Vor dem Ostpalast zunächst eine Bodenfläche, eine Steinkante und eine Treppe mit Übergängen zeichnen. Bei 2× wird aus einer 8 × 8 großen Kachel eine Zeichnung mit 16 × 16 Pixeln, bei 4× mit 32 × 32 Pixeln. Beide belegen im Spiel dieselbe Fläche. Den Maßstab anhand der normalen Spielansicht wählen.

**Technischer Versuch:**

1. Für den Testbereich protokollieren, welche Grafikkacheln, Farbsätze, Spiegelungen, Ebenen und Animationen tatsächlich verwendet werden. Dieselbe Speicherposition kann später andere Grafiken enthalten. Eine Zuordnung über Bildinhalt, Kontext und Varianten prüfen.
2. Ein kleines Paket aus transparenten PNG-Bildern und einer JSON-Beschreibung mit Formatversion, Maßstab, Bildausschnitten und Zuordnungen entwickeln. Größen, Speicherbedarf und Vollständigkeit vor dem Laden prüfen.
3. Die ausgewählten Flächen in höherer Auflösung mit denselben Kamerakoordinaten zeichnen. Vordergrund, Figuren, Transparenz, Helligkeitswechsel und Verdeckung erhalten. Eine Treppe muss unter der Figur liegen, ein Türrahmen darf sie teilweise verdecken.
4. Originalflächen weiterhin passend skalieren. HD-Flächen vor erneuter Kantenglättung schützen. Die gemeinsame Farbanpassung und Beleuchtung nur einmal auf das zusammengesetzte Bild anwenden. Schrift und Statusanzeigen bei Bedarf getrennt behandeln.
5. Bei fehlender Zuordnung die bisherige Grafik anzeigen. Bei fehlerhaftem Paket, Speichermangel oder inkompatibler Ausgabe die Erweiterung abschalten und die bisherige Darstellung wiederherstellen. Originaldaten bleiben unverändert.

**Abnahme vor weiteren Zeichnungen:** Keine Fugen bei Kamerafahrten, keine doppelten Konturen und keine falschen Grafiken nach Raumwechsel, Laden oder Zurückspulen. Der Unterschied muss aus normalem Sitzabstand sichtbar sein. Aufwand pro Grafikgruppe und Korrekturbedarf dokumentieren. Bei unzuverlässiger Zuordnung bleibt HD+ experimentell.

## 5. Von der Testszene zur Spielwelt

| Reihenfolge | Grafikgruppe | Besondere Prüfung |
|---|---|---|
| 1 | Wege, Gras, Felsen und Mauern | Wiederholungen und Übergänge zwischen Regionen |
| 2 | Bäume, Häuser und Innenräume | Verdeckung, Dächer, Türen und wechselnde Ebenen |
| 3 | [Figuren und Ausrüstung](HD-Figuren.md) | Ankerpunkte, Blickrichtung und vollständige Bewegungsabläufe |
| 4 | Wasser, Regen, Licht- und Schattenwelt | Animationstakt, Farbwechsel und Transparenz |
| 5 | Herzen, Gegenstände und Text | Lesbarkeit, deutsche Sonderzeichen, Zeilenumbrüche und Dialogtempo |
| 6 | Weltkarte und Sonderdarstellungen | Eigener Kartenmodus, Zoom und Position der Markierungen |

HD-Figuren bleiben separat schaltbar. Paketformat, Koordinaten und Verdeckungslogik möglichst gemeinsam nutzen. Eine vollständige Region mit funktionierenden Übergängen liefert eine bessere Aufwandsschätzung als die Anzahl einzelner Kacheln.

## 6. Menü, Leistung und Veröffentlichung

Unter **Einstellungen → Anzeige** und im **Pausenmenü → Bild** die Bildfilter weiterhin direkt erreichbar halten. „Original“, „Diorama“ und „Diorama HD“ als schnelle Auswahl anbieten. „HD+“ bezeichnet die zusätzliche Paketfunktion und wird erst bei verfügbarem, geprüftem Paket angeboten. Aktive Pakete und Rückkehr zur bisherigen Grafik klar anzeigen. Deutsch, Englisch und Portugiesisch sowie schmale Fenster und 140 % Schriftgröße prüfen.

Die [Diorama-Testszenen](Tasks.md#5-qualität-und-leistung) mit identischen Spielständen wiederholen. Für das Pixel 10a sind 60 Bilder pro Sekunde bei normalem Tempo das Ziel. Nach einer kurzen Aufwärmphase mindestens zehn Minuten mit Bewegung testen. Durchschnitt, langsame Einzelbilder, Speicher und Erwärmung festhalten. Full HD, WQHD und 4K nur bei tatsächlich verfügbarer Ausgabe bewerten. Simulierte Fenstergrößen als solche kennzeichnen.

Vor jedem Vorabrelease automatische Tests, Update von der bisherigen Beta und Erhalt von Spielständen, Sprache und Grafikprofilen prüfen. APK mit gleicher App-ID und Signatur sowie höherem Versionscode bauen. Getestete Auflösungen und bekannte Einschränkungen veröffentlichen. Download mit der getesteten Datei vergleichen.

## Einstiegspunkte im Projekt

- [AspectRatio.kt](../../app/src/main/java/io/github/doutorraposo/moonpearl/AspectRatio.kt) und [GameActivity.kt](../../app/src/main/java/io/github/doutorraposo/moonpearl/GameActivity.kt) für Formatwahl und Spielstart
- [OpenGL-Ausgabe](../../external/zelda3/src/opengl.c) und [Android-Anpassungen](../../patches/zelda3/0007-opengl-es-output.patch) für Fenstergröße und Beschnitt
- [Diorama-Preset](../../app/src/main/assets/shaders/diorama/diorama.glslp) und [Lichtfilter](../../app/src/main/assets/shaders/diorama/lighting.glsl) für den Filtervergleich
- [Darstellung der Spielebenen](../../external/zelda3/snes/ppu.c) für spätere HD-Pakete. Native Änderungen als [Patches](../../patches/zelda3) pflegen.
