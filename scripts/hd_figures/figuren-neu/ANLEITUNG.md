# Figuren neu modellieren

Ziel: Alle Figuren des Spiels (Zelda, A Link to the Past, 4-fache HD-Grafik) werden wie Zelda und die Wache **neu entworfen**: als 3D-Modell aus Abstandsfunktionen, gerendert auf HD-Kacheln. Kein Glätten, kein Nachziehen der Originalpixel. Der Nutzer hat den Stil freigegeben: `vorher-nachher.png` und `spiel.png` ansehen. Beispiele: `zelda.cpp`, `wache.cpp` mit `plan_zelda.py`, `plan_wache.py`. Renderer: `kern.h`, Grundformen (ell, kegel, smin, rx/ry/rz, knick, Straehne): `../link-neu/modell.h`.

## Anspruch
- Moderne Zelda-Figur mit Charakter und Liebe zum Detail: ausdrucksvolles Gesicht mit Augen, Haarsträhnen, Stofffalten, Gürtel, Schnallen, Nähte, Muster, Fell, Schuppen, Zähne, Krallen. Auf den ersten Blick als dieselbe Figur erkennbar: Umriss, Haltung, Farben und Besonderheiten der Vorlage bleiben.
- Schlanke dunkle Kontur (macht der Renderer), klare Farbflächen, gut lesbar bei halber Größe. Keine matschigen Übergänge, keine ununterscheidbaren Farbtöne nebeneinander (z. B. Haar gegen Haut).
- Menschen: Proportionen wie `zelda.cpp`: großer Kopf, zum Betrachter sichtbares Gesicht. `gesicht()` in `kern.h` ist nutzbar, aber Alter, Bart, Falten, Brauen und Ausdruck je Person verschieden gestalten. Seitenansichten mit etwa 60 Grad Drehung (yaw um -1.05), so bleibt das Gesicht lesbar.
- Schwarzes Haar: Index 5 ist fast schwarz. Glanz durch Mischen mit 1, 6 oder 7 und Strähnen.

## Vorlagen
- `python3 vorlage.py aus/NAME/v.png 074 075` zeigt Bögen mit 16er-Blöcken und nennt die Farbreihen. Kachel (tx,ty): tx 0..15 von links, ty von oben, ein Block = 2x2 Kacheln.
- `python3 teile.py 73` listet, wie das Spiel eine Sorte zusammensetzt (`x/y:Bogen.tx.ty[h|v]*g:rFarbreihe`, vorderste zuerst). Kopf und Körper sind meist eigene Blöcke, die sich überlappen. Dazu zählt, welche Kacheln mehrere Posen gemeinsam nutzen.
- `python3 posen.py aus/NAME/o.png 73 12 orig` zeigt zusammengesetzte Originalposen, ohne `orig` und mit `aus/NAME.shapes.bin` das eigene Ergebnis.
- `../figuren-uebersicht/uebersicht.html` (150 Figuren, groß) nicht als Text lesen.

## Bauen
1. `NAME.cpp` schreiben (eigene Hilfsdateien `NAME_*.h` erlaubt; mehrere kleine Programme sind möglich, dann NAME_a, NAME_b mit je eigenem Plan).
2. `plan_NAME.py`: `PLAN=[(Bogen,tx,ty,Kacheln breit,hoch,Bild,erste Spalte,erste Zeile im Bild,Bildbreite in Punkten)]`.
3. `./bau.sh NAME` übersetzt, rendert nach `aus/NAME/`, erzeugt `aus/NAME.shapes.bin`.
4. Mit `posen.py` ansehen, ehrlich mit der Vorlage vergleichen, verbessern. Mindestens zwei Verbesserungsrunden je Figur.

`Teil{name,f,innen,ox,oy,gesicht,bw,bh}`: `bw`,`bh` = Bildgröße in SNES-Punkten (Vielfache von 8, Standard 16). Große Figuren in einem Bild rendern und mit erster Spalte/Zeile auf Kacheln verteilen. ox nach rechts, oy nach oben, Modell-Ursprung sitzt sonst in Bildmitte. Alles muss in den Block passen, sonst entsteht eine harte Schnittkante; Kontur braucht ~0,5 Punkte Rand. Setzt sich die Figur in der Nachbarkachel fort, muss das Bild dort nahtlos weitergehen (dasselbe Bild, dieselbe Pose, nur versetzt).

## Fallen
- Spiegelung: Seitenansichten im Bogen haben eine feste Blickrichtung, genau wie die Vorlage zeichnen. Symmetrische Figuren bestehen oft nur aus der linken Hälfte und deren Spiegelbild (`h`): dann exakt symmetrisch modellieren, Mitte auf der Kante.
- Farben: nur Indizes 1..7 der Reihe (siehe `vorlage.py`), Mischung zweier Farben plus Helligkeit bis etwa 2-fach. Dieselben Kacheln werden oft mit mehreren Farbreihen gezeigt (blau/rot): Werkstoffe nach Rolle der Originalfarbe wählen, nicht nach zufälligem Farbton. Index 5 = Kontur. `PAL` nur mit einer der echten Reihen füllen.
- Gegner, die sich drehen, teilen sich obere Hälften zwischen Schritten: `bau.sh` meldet "doppelt genutzt"; die erste Nennung im Plan gewinnt, beide Bilder müssen dort gleich sein.
- Reine Schattenflecken (001.12.2), Schrift, Waffen anderer Bögen, Feuer- und Funkeneffekte nicht anfassen. Nur Kacheln der eigenen Bögen belegen. Blöcke, deren Zweck unklar ist, auslassen und melden.
- Animationen ruhig halten: zwischen Schrittbildern ändern sich nur Arme, Beine, Schwung. Kopf und Rumpf bleiben deckungsgleich.

## Regeln
- Nur in diesem Ordner arbeiten, nur eigene Dateien anlegen und ändern. `kern.h`, `einbau.py`, `teile.py`, `posen.py`, `vorlage.py`, `bau.sh`, `../`-Dateien, `app/` nicht ändern. Braucht der Renderer mehr, eine eigene Kopie `NAME_kern.h` anlegen. Kein git, kein Emulator, nichts löschen, das nicht selbst erzeugt wurde. Keine weiteren Agenten starten.
- Kein PIL/numpy/ImageMagick. Python-Standardbibliothek, clang++, ffmpeg. Shell ist zsh: Muster quoten.
- Rechner wird geteilt: höchstens zwei eigene Programme gleichzeitig, Befehle unter einer Minute halten.
- Fertig ist, wenn alle Figuren der Liste in allen Blöcken stehen. Was nicht gelingt, unverändert lassen (nicht in den Plan) statt schlecht liefern.
- Abschlussbericht kurz: fertige Figuren mit Bögen, ausgelassene Blöcke mit Grund, bekannte Schwächen, Pfad eines Kontaktblatts `aus/NAME/ergebnis.png` mit allen Figuren in HD.
