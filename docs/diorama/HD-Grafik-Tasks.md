# Moon Pearl – Aufgaben für HD-Grafik

[HD-Umsetzungsplan](HD-Grafik.md) · [Diorama-Testszenen](Tasks.md#5-qualität-und-leistung) · [Aufgaben für HD-Figuren](HD-Figuren-Tasks.md)

## 1. Ausgangsbild am Pixel 10a

- [ ] Android-Version, Anschluss, Monitor, Eingangssignal und Desktop- oder Spiegelmodus festhalten.
- [ ] Interne Spielgröße, Android-Fenster, Zeichenfläche und Bildausschnitt getrennt protokollieren.
- [ ] Kapitel 2 und 8 bei gleicher Kameraposition auf Telefon und Monitor aufnehmen.
- [ ] Scharfe Pixel, xBR und Diorama im Fenster sowie maximiert vergleichen. Zusätzlich eine kurze Kamerafahrt aufnehmen.
- [ ] Erste Ursache und offene Fragen mit dem Messprotokoll dokumentieren.

## 2. Desktop-Alpha

- [ ] Berechnung für Einpassen, Pixelgenau und Ausfüllen kapseln. Zentrierung, Beschnitt und kleine Fenster automatisiert testen.
- [ ] Fensterwechsel, Maximieren und Wechsel zwischen internem und externem Display berücksichtigen.
- [ ] Automatische Formatwahl bei abweichenden Fenstermaßen prüfen. Änderungen ohne Sprung der Spielkamera umsetzen.
- [ ] Touchpositionen, Menüs und vollständige Anzeige aller Herzen in beiden Ausrichtungen prüfen.
- [ ] Getrennte Profilwahl für Telefon und Monitor speichern. Rückkehr zum Telefon nach dem Abziehen testen.
- [ ] Test-APK mit Diagnoseansicht bauen und den Vergleich aus Etappe 1 wiederholen.

## 3. Diorama HD

- [ ] Bestehende Filter und Diorama ohne Lichtschein und Miniatureffekt als Ausgangspunkt vergleichen.
- [ ] Direkte Skalierung, 2× und 4× bei derselben Ausgabegröße testen.
- [ ] Schärfung auf helle Säume, Flimmern in Bewegung und Lesbarkeit deutscher Dialoge prüfen.
- [ ] Volle und reduzierte Effektauflösung hinsichtlich Bildqualität, Speicher und Bildrate vergleichen.
- [ ] Favoriten auf dem Zielgerät bestimmen und begründen. Zusätzliche Filter nur bei sichtbarem Vorteil integrieren.
- [ ] Profil in beiden Menüs anbieten. Bestehende Reglerwerte und eigene Shader nach dem Wechsel prüfen.

## 4. HD+ Prototyp

- [ ] Kacheln, Farbsätze, Spiegelungen und Ebenen am Ostpalast erfassen. Wiederverwendete Speicherplätze auf Mehrdeutigkeit testen.
- [ ] Boden, Steinkante und Treppe in 2× und 4× zeichnen und die passende Detailstufe auswählen.
- [ ] Paketbeschreibung mit Versionsprüfung, Größen- und Speichergrenzen sowie Tests für beschädigte Daten erstellen.
- [ ] Originalflächen und neue Zeichnungen bei gleicher Kameraposition zusammensetzen. Doppeltes Glätten ausschließen.
- [ ] Kamerafahrt in vier Richtungen auf Fugen und Zittern prüfen. Vordergrund, Figuren und Übergänge kontrollieren.
- [ ] Raumwechsel, Speichern, Laden und Zurückspulen auf fehlerhafte Zuordnungen testen.
- [ ] Fehlende Grafiken, defekte Pakete und SDL prüfen. Rückkehr zum bisherigen Bild sicherstellen.
- [ ] Stil, Gerätebedarf und Aufwand bewerten. Entscheidung über den Ausbau dokumentieren.

## 5. Weitere Grafikgruppen

- [ ] Eine zusammenhängende Region mit Wegen, Wiesen und Mauern fertigstellen.
- [ ] Bäume, Gebäude und Innenräume mit korrekter Verdeckung ergänzen.
- [ ] Gemeinsame Schnittstellen mit dem [Figurenprototyp](HD-Figuren.md) abstimmen und getrennte Schalter testen.
- [ ] Wasser, Wetter, Animationen und wechselnde Farbpaletten prüfen.
- [ ] Anzeigen und Schrift mit Umlauten, ß, Zahlen und langen Dialogen testen.
- [ ] Weltkarte separat prüfen. Aufwand je Grafikgruppe für die weitere Planung aktualisieren.

## 6. Freigabe je Testversion

- [ ] Deutsche, englische und portugiesische Menüs in schmalen Fenstern und bei 140 % Schriftgröße prüfen.
- [ ] Mindestens zehn Minuten je gewähltem Profil auf dem Zielgerät testen. Engpässe und verfügbare Auflösungen festhalten.
- [ ] Bestehende Testszenen wiederholen und automatische Tests ausführen.
- [ ] Update mit gleicher Signatur und höherem Versionscode testen. Spielstände, ZSPR-Auswahl, Sprache und Grafikwerte kontrollieren.
- [ ] Getestete APK mit Hinweisen zu Einschränkungen bereitstellen und Prüfsumme nach dem Download vergleichen.

## Messprotokoll

Pro Kombination aus Gerät, Anschluss und Ausgabeauflösung eine Kopie dieser Vorlage verwenden. Offene Werte als „unbekannt“ markieren. Bei simulierten Fenstergrößen die tatsächliche Ausgabe zusätzlich angeben.

| Umgebung | Eintrag |
|---|---|
| Gerät, Android-Version, App-Build | Pixel 10a · offen |
| Monitor, Anschluss und Betriebsart | offen |
| Native Monitorauflösung, aktives Signal und Hz | offen |
| Testszene, Spielstand und Strecke | Kapitel 2, Ostpalast, Treppe abwärts |
| Testdauer, Stromversorgung und Erwärmung | offen |

| Vergleich | Fenster / Zeichenfläche in px | Spielgröße / Bildausschnitt in px | Filter und Werte | FPS / Bildzeit 95. Perzentil / Speicher | Beobachtung und Bilddatei |
|---|---|---|---|---|---|
| A – bisherige Beta | | | | | |
| B – Einpassen | | | | | |
| C – Pixelgenau | | | | | |
| D – Diorama HD | | | | | |
| E – HD+ Testszene | | | | | |

**Auswertung:** Schärfe im Stand, Flimmern beim Scrollen, sichtbare Bildränder und Lesbarkeit getrennt beurteilen. Eine hohe durchschnittliche Bildrate kann einzelne Ruckler verdecken. Deshalb auch die Zeit erfassen, innerhalb derer 95 % der Bilder fertig sind. Favorit, verbleibende Fehler und nächste Änderung dokumentieren.
