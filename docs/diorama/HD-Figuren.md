# Moon Pearl – Hochauflösende 2D-Figuren

[Aufgaben und Abnahmetests](HD-Figuren-Tasks.md) · [Diorama-Basis](Umsetzungsplan.md) · [HD-Grafik für die gesamte Spielwelt](HD-Grafik.md)

**Ziel** ist ein optionaler 2D-Modus, in dem Figuren aus normaler Spielentfernung klarer zu erkennen sind und sich weiterhin wie ein Teil der Welt von A Link to the Past anfühlen. Größe, Perspektive, Bewegungsrhythmus, Kollisionen und Spielstände bleiben gleich. Die Arbeiten an Qualität und Leistung des bisherigen Diorama-Filters laufen unabhängig davon weiter.

## 1. Bildsprache festlegen

Die Switch-Spiele dienen als Stilreferenzen. Für die eigenen Zeichnungen übernehmen wir Gestaltungsprinzipien. Die Farbpalette und der Kontrast richten sich nach der jeweiligen Moon-Pearl-Szene. Die Figuren bleiben flach gezeichnet, mit wenigen klaren Farbstufen und den vorhandenen Bodenschatten. Auf plastischen Glanz, zusätzliche Lichtquellen und 3D-Modelle verzichten wir.

| Beobachtung | Umsetzung in der 2D-Zeichnung | Prüfung im Spiel |
|---|---|---|
| [Link’s Awakening – Gesicht und Ausrüstung](https://www.nintendolife.com/guides/zelda-links-awakening-leaving-mabe-village-finding-the-sword) | Augen, Haaransatz und Gesicht durch wenige zusammenhängende Farbflächen trennen. Ausrüstung über Außenform und einen schmalen Rand lesbar machen. | Blickrichtung und Gegenstand sind auch bei normalem Zoom eindeutig. |
| [Echoes of Wisdom – Dorf und Figuren](https://www.nintendo.com/eu/media/images/08_content_images/games_6/nintendo_switch_7/nswitch_thelegendofzeldaechoesofwisdom/TheLegendOfZeldaEchoesOfWisdom_Rifts_01_Scr_11_PT.jpg) | Stoffkanten, Saum und Haare mit wenigen abgestuften Farben zeichnen. Große Farbflächen bewahren. | Die Figur hebt sich von Gras und Stein ab, ohne heller als die Umgebung zu wirken. |
| [Link’s Awakening – Bewegung](https://zelda.nintendo.com/links-awakening/gameplay/) | Richtung und Bewegung über die Silhouette vermitteln. Kleine Details über mehrere Bewegungsbilder an derselben Stelle des Körpers halten. | Beim Gehen flimmern weder Gesicht noch Kleidung. |

**Erster Vergleich.** Eine eigenständige Testfigur in Vorder-, Seiten- und Rückansicht zeichnen. Zwei Varianten derselben Pose vergleichen. Variante A hat feine Konturen und zwei Tonwerte je Material. Variante B ergänzt eine Schattenstufe und wenige Stoffdetails. Beide vor dem Ostpalast in Kapitel 2 und vor dem Skelettwald in Kapitel 8 in tatsächlicher Spielgröße beurteilen. Bei Gleichstand die einfachere Variante wählen. Für spätere Figurensätze eigene oder zur Bearbeitung bereitgestellte Grafiken verwenden.

## 2. Auflösung und Dateiformat erproben

Als Ausgangspunkt dient die stehende Vorschau in [LinkSprites.kt](../../app/src/main/java/io/github/doutorraposo/moonpearl/LinkSprites.kt). Sie misst 16 × 24 Spielpixel. Andere Posen können mehr Platz benötigen.

| Zeichnung | Beispielgröße | Zweck |
|---|---:|---|
| Original | 16 × 24 | Maßstab und Position vergleichen |
| 2× | 32 × 48 | Prüfen, ob sich die Figur besser in die Umgebung einfügt |
| 4× | 64 × 96 | Bevorzugter Entwurf für Gesicht, Hände und Kleidung |

Die Figur belegt bei allen Auflösungen dieselbe Fläche im Spiel. Ein zweiter Test vergleicht die gewählte Zeichnung in 2× und 4× bei unverändertem Bildausschnitt. Mehr Details sind nur sinnvoll, wenn sie auf dem Smartphone erkennbar bleiben.

Für den Prototyp genügen ein transparentes PNG mit mehreren Einzelbildern und eine kleine JSON-Datei. Sie beschreibt Formatversion, Maßstab, Bildausschnitte, Blickrichtung, Pose, Ankerpunkt an den Füßen und gegebenenfalls getrennte Ausrüstung. Positionen werden in Spielpixeln angegeben, Bildausschnitte in PNG-Pixeln. Das Spiel liefert den Zeitpunkt für jeden Bildwechsel. Fehlende oder ungültige Einträge führen zur bisherigen Darstellung der vollständigen Pose.

## 3. Technische Machbarkeit mit einer Figur nachweisen

Die bestehende ZSPR-Auswahl bleibt erhalten. Ihr festes Grafikformat kann die zusätzlichen Bildpunkte nicht direkt aufnehmen. Auch der heutige Diorama-Filter sieht am Ende bereits das zusammengesetzte Bild. Für HD-Figuren muss der Renderer wissen, welche Teile der Figur gerade sichtbar sind.

1. In [player_oam.c](../../external/zelda3/src/player_oam.c) zunächst nur protokollieren, wie Pose, Richtung, Position, Körperteile, Ausrüstung und Schatten zusammengehören. Die Zuordnung mit echten Spielszenen überprüfen. Die Tabellenlänge ist keine verlässliche Anzahl benötigter Zeichnungen.
2. In [ppu.c](../../external/zelda3/snes/ppu.c) einen Testmodus für die Sichtbarkeit ergänzen. Für unterstützte Posen die Szene ohne die ersetzten Teile zeichnen, den Hintergrund darunter erhalten und bestimmen, wo Vordergrund oder andere Figuren Vorrang haben. Die ursprüngliche Silhouette allein würde feinere Konturen abschneiden.
3. In der OpenGL-ES-Ausgabe zunächst eine stehende Testfigur an ihrem Fußpunkt in Bildschirmauflösung einfügen. Vorhandene Schatten genau einmal anzeigen. Verdeckung durch Türen, Bäume, andere Figuren und Statusanzeigen prüfen. Bei unklarer Zuordnung die Originalpose vollständig beibehalten.
4. Die Welt wie bisher glätten. Die HD-Zeichnung auf der höheren Auflösung einfügen und Farben, Schatten und Miniatureffekt möglichst gemeinsam anwenden. Insbesondere bei 0 % Kantenglättung prüfen, ob der Filter die Originalfigur wieder einblendet. Ein zweites Glätten der HD-Grafik vermeiden.
5. Native Änderungen als Patches unter [patches/zelda3](../../patches/zelda3) pflegen. Die Spieldaten und das eingebundene Originalprojekt bleiben unverändert.

**Entscheidung vor der Serienproduktion.** Die Testfigur muss im Stand und beim Scrollen ruhig bleiben. An der Tür darf sie weder durch die Wand scheinen noch einen sichtbaren Rest der Originalfigur hinterlassen. Bei ausgeschaltetem HD-Modus muss das bisherige Bild unverändert bleiben. Wenn die Verdeckung nicht zuverlässig gelingt, zunächst nur die Vergleichsansicht weiterentwickeln und die Ursache beheben.

## 4. Bewegung und Ausrüstung schrittweise ergänzen

Zuerst einen vollständigen Gehzyklus in vier Richtungen ergänzen. Beim Richtungswechsel Fußpunkt, Spiegelung und die Seite der Ausrüstung prüfen. Im nächsten Schritt Laufen, Heben, Tragen, Angreifen und Gegenstände ergänzen. Danach folgen Sonderfälle wie Schwimmen, Springen, Trefferblinken, Verwandlungen und wechselnde Kleidung. Für jede Gruppe die benötigten Posen aus den Aufzeichnungen ableiten.

Eine Aktion erst auf HD umstellen, wenn alle zugehörigen Bilder vorliegen. So wechselt die Figur innerhalb einer Bewegung nicht ständig die Auflösung. Der erste Testbuild darf einzelne Aktionen vollständig in Originalgrafik zeigen. Diese Lücken in den Versionshinweisen nennen.

## 5. Bedienung und Testversion

Unter **Einstellungen → Anzeige** eine eigene Option **HD-Figuren** vorsehen, anfänglich ausgeschaltet. Im Spielmenü unter **Bild** dieselbe Auswahl anbieten. Die Auswahl unabhängig vom Diorama-Filter speichern. Für den ersten Versuch OpenGL ES verwenden. Bei SDL, fehlenden Dateien oder einem Ladefehler bleibt die bisherige Darstellung einschließlich der gewählten ZSPR-Grafik aktiv.

Vor der Beta eine Vorschau in Spielgröße, die Rückkehr zur bisherigen Figur und die Texte auf Deutsch, Englisch und Portugiesisch prüfen. Die fünf Diorama-Regler bleiben unverändert. Eine Test-APK erst nach bestandener Prüfung der Verdeckung und der Grundbewegungen bereitstellen.

## 6. Qualität prüfen und weitere Figuren auswählen

Die [bisherigen Testszenen](Tasks.md#5-qualität-und-leistung) mit HD an und aus wiederholen. Auf demselben Android-Gerät Bildrate, auffällige Ruckler, Speicherbedarf und Ladezeit vergleichen. Ziel sind stabile 60 Bilder pro Sekunde bei normalem Tempo. Zusätzlich Speichern, Laden und Zurückspulen während eines Posenwechsels prüfen.

Nach dem ersten spielbaren Figurensatz folgen ein Dorfbewohner und ein häufiger Gegner als getrennte Versuche. Damit lassen sich Gespräche, Überlagerungen und mehrere gleichzeitige Figuren prüfen. Große Gegner und Sonderanimationen zuletzt planen.

**Aufwand.** Die größten Unbekannten sind die korrekte Verdeckung und die Zahl der tatsächlich unterschiedlichen Bewegungsbilder. Nach dem Gehzyklus Zeichenzeit, Integrationszeit und Korrekturen getrennt erfassen. Erst dann den restlichen Aufwand pro Aktionsgruppe schätzen. Eine feste Zielversion bleibt bis zu diesem Vergleich offen.
