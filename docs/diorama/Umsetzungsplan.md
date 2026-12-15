# Moon Pearl – Umsetzungsplan für den Diorama-Modus

Zielversion **0.2.0** · [Aufgaben und Testliste](Tasks.md) · [Weiterentwicklung: HD-Figuren](HD-Figuren.md) · [HD-Grafik für die gesamte Spielwelt](HD-Grafik.md)

Der optionale Bildfilter soll der Spielwelt den Charakter einer kleinen, warm beleuchteten Miniatur geben. Runde Konturen, sanftes Licht und eine leichte Unschärfe am oberen und unteren Rand sollen diesen Eindruck erzeugen. Die Spielfläche in der Mitte, Dialoge und Statusanzeigen sollen gut lesbar bleiben.

Das Konzeptbild aus der Planung dient als Stilvorlage. Der Filter arbeitet auf dem fertigen Spielbild. Er kann vorhandene Schatten betonen und Kanten glätten. Echte räumliche Geometrie und neue Details in den Figuren liegen außerhalb dieses Vorhabens.

## Meilensteine

| Version | Lieferumfang | Entscheidung nach dem Test |
|---|---|---|
| 0.2.0-alpha | Installierbare APK mit auswählbarem Filter und festen Startwerten | Auf dem Zielgerät beurteilen, wie stark Licht und Unschärfe wirken sollen. |
| 0.2.0-beta | Fünf Regler, gespeicherte Einstellungen und übersetzte Menüs | Lesbarkeit, Bedienung und Leistung prüfen und Standardwerte festlegen. |
| 0.2.0 | Getestetes Update im GitHub-Fork | APK, Versionshinweise und Prüfsumme veröffentlichen. |

## Umsetzung

### 1. Pixelglättung

Den Filter über die vorhandene OpenGL-ES-Ausgabe einbinden. xBR und OmniScale an derselben Szene vergleichen und die Variante wählen, die Konturen abrundet und feine Details am besten erhält. Für die Alpha bereits einen auswählbaren Eintrag „Diorama“ vorsehen.

### 2. Farben und Beleuchtung

Grüntöne etwas kräftiger und helle Flächen wärmer darstellen. Nur helle Stellen sanft leuchten lassen. Vorhandene Schatten behutsam verstärken. An einem dunklen Innenraum prüfen, ob Türen, Treppen und Gegner erkennbar bleiben.

### 3. Miniatureffekt und Alpha

Die Unschärfe zum oberen und unteren Bildrand weich ansteigen lassen. Die äußersten Ränder leicht abdunkeln. Figuren auch am Bildrand prüfen. Bei störender Unschärfe zuerst die betroffene Fläche verkleinern.

Anschließend die Alpha-APK bereitstellen. Original und Diorama am selben Spielstand im Stand und in Bewegung vergleichen. Die Rückmeldung vom Android-Gerät bestimmt die weitere Abstimmung.

### 4. Menü und Beta

Unter **Einstellungen → Anzeige → Bildfilter** und im Spielmenü unter **Bild** soll „Diorama“ auswählbar sein. Bei aktivem Filter erscheinen folgende Regler mit vorläufigen Startwerten.

| Regler | Startwert | Wirkung |
|---|---:|---|
| Kantenglättung | 80 % | Rundet Pixelkanten ab. |
| Farbintensität | 65 % | Steuert die Stärke der Farbanpassung. |
| Lichtschein | 35 % | Lässt helle Flächen sanft leuchten. |
| Schattenintensität | 40 % | Betont vorhandene Schatten. |
| Miniatureffekt | 25 % | Steuert die Unschärfe am Bildrand. |

Jeder Regler reicht von 0 bis 100 %. Bei 0 entfällt der jeweilige Effekt. Änderungen möglichst sofort anzeigen und dauerhaft speichern. „Standardwerte wiederherstellen“ setzt alle fünf Regler zurück. Die Menüs auf Deutsch, Englisch und Portugiesisch auch bei großer Schrift gut bedienbar gestalten.

### 5. Qualität und Leistung

Die [Testszenen](Tasks.md#5-qualität-und-leistung) mit und ohne Filter vergleichen. Besonders auf Flimmern beim Scrollen, lesbare deutsche Texte und die Herzen am oberen Bildrand achten. Falls die Schrift leidet, die Effekte bei geöffneten Dialogen abschwächen und eine getrennte Behandlung der Textbereiche prüfen.

Ziel sind flüssige 60 Bilder pro Sekunde bei normalem Spieltempo auf dem Zielgerät. Bei Leistungseinbrüchen zuerst Lichtschein und Randunschärfe vereinfachen. Bei einem Filterfehler soll die App zuverlässig zur Standardgrafik zurückkehren.

### 6. Veröffentlichung

Die APK mit derselben App-ID und Signatur wie die bisherige Fork-Version sowie einem höheren Versionscode bauen. Das Update von 0.1.1 mit vorhandenen Spieldaten, Spielständen und Spracheinstellungen testen. Nach erfolgreicher Prüfung die Änderungen und das Release im Fork veröffentlichen.

## Aufwand

Die vorläufige Schätzung umfasst die KI-gestützte Umsetzung und einen ersten Testdurchlauf. Zusätzliche Abstimmungsrunden und gerätespezifische Anpassungen können den Aufwand erhöhen.

| Phase | Geschätzter Aufwand |
|---|---:|
| 1. Pixelglättung | 15–30 Min. |
| 2. Farben und Beleuchtung | 20–40 Min. |
| 3. Miniatureffekt und Alpha | 15–30 Min. |
| 4. Menü und Beta | 20–40 Min. |
| 5. Qualität und Leistung | 30–60 Min. |
| 6. Veröffentlichung | 10–15 Min. |
| **Gesamt** | **110–215 Min.** |
