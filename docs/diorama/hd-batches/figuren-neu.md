# HD-Kachelcharge Figuren neu modellieren

- **Ziel und Umfang** – Figuren wie Link neu entwerfen statt Originalpixel zu glätten. Fertig: Zelda und die Schlosswache mit Schwert oder Dreizack (Bogen 73, blau, grün, rot)
- **Revision** – Belege unter `build/hd-batches/figuren-neu/`
- **Status** – in Arbeit
- **Nächster Schritt** – weitere Figuren, zuerst die übrigen Wachen (Bogen 70) und die Dorfbewohner

## Umsetzung

| Teil | Inhalt |
|---|---|
| `kern.h` | Allgemeiner Renderer: Licht, Schatten, Konturen, Gesicht, Umrechnung in Palettenindizes |
| `zelda.cpp` | 7 Blöcke: Kopf und Kleid von vorn, hinten und seitlich |
| `wache.cpp` | 3 Köpfe, je 3 Körper vorn und hinten, 3 Schritte seitlich |
| `einbau.py` | Zuordnung zu den Bogenkacheln, 77 Kacheln. Ausgang ist `vorher-shapes.bin` |
| `teile.py`, `posen.py` | Zerlegung und Vorschau der Spielposen |

Neu bauen: beide Programme mit `clang++ -O3 -ffast-math -std=c++17` übersetzen, in die Ordner `z` und `w` rendern, dann `python3 einbau.py ORDNER AUSGABE`. Ein erneuter Lauf von `figuren-glatt` oder `figuren-fein` überschreibt diese Charge.

## Prüfstand

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | 50.289.168 von 50.331.648 Byte, unverändert |
| Validatortests, Exporttests, native Tests, Unit-Tests, App-Bau | bestanden | preview.71 (Code 395) |
| Bildvergleich | bestanden | `vorher-nachher.png` |
| Spielansicht | bestanden | Zelda vorn und hinten in Kapitel 1, blaue Wache seitlich in Kapitel 2, `spiel.png` |

## Restpunkte

- Zelda seitlich und liegend sowie die übrigen Wachenposen sind im Spiel nicht geprüft. Liegend zeigt sie noch die geglättete Fassung.
- Schwert, Schild und Dreizack sind nicht neu gezeichnet.
