# HD-Kachelcharge Figuren verfeinern

- **Ziel und Umfang** – Figuren und Gegenstände außer Link: schlankere, eingefärbte Konturen, weiche Farbverläufe, Licht von oben. Keine Figur wird neu gezeichnet
- **Revision** – Belege unter `build/hd-batches/figuren-fein/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner

## Umsetzung

| Teil | Änderung |
|---|---|
| Kern | `fein.c` rechnet jede Kachel aus 24×24 Punkten Umfeld |
| Umfeld | `alles.py` nimmt es aus den zusammengesetzten Figuren der Spiellogik, je Punkt nach Mehrheit. Wo keine Figur vorliegt, gilt der Bogen |
| Bisherige Fassung bleibt | Link, Schrift, Schattenformen, Effekte ohne Kontur (Feuer, Funken, Eis), Ziffern und Bumerang |
| Umfang | 10.237 von 13.417 Schlüsseln geändert, `shapes.bin` 5,27 statt 5,58 MB |

Ausgangsbestand ist `vorher-shapes.bin`. Neu bauen: in `build/hd-batches/figuren-fein` `python3 alles.py AUSGABE DUMPS…`, die Dumps erzeugt `figuren-uebersicht/figurendump.c`. Ein erneuter Lauf von `figuren-glatt` überschreibt diese Charge.

## Prüfstand

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | 50.289.168 von 50.331.648 Byte, unverändert |
| Validatortests, Exporttests, native Tests, Unit-Tests, App-Bau | bestanden | preview.71 (Code 395) |
| Links Kacheln | bestanden | keine geändert |
| Bildvergleich | bestanden | `vorher-nachher.png`, 150 Figuren in `nachher.html` |
| Spielansicht | bestanden | Startbild der Kapitel 1, 3, 5, 7, 9, 11 im Emulator, `spiel.png` |

## Restpunkte

- Formen und Details stammen weiter aus dem Original. Den Stand von Link erreicht nur eine Neuzeichnung je Figur.
- Einzelne Nähte bleiben, etwa unten an Blinds Umhang und am Schwanz des Helmasaurus-Königs.
- Bosse und die meisten Gegner sind nur als zusammengesetzte Bilder geprüft, nicht im laufenden Spiel.
