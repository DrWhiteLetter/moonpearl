# HD-Kachelcharge Figuren glätten

- **Ziel und Umfang** – Vorhandene Figurengrafik der Bögen 9 bis 39 sauberer glätten. Keine Figur wird neu gezeichnet
- **Revision** – Belege unter `build/hd-batches/figuren-glatt/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner

## Umsetzung

| Teil | Änderung |
|---|---|
| Filter | `filter.py` und `kern.c`: der Glättungskern aus `figuren-d`, ergänzt um einen Treuetest. Verliert ein Originalpunkt in seiner Mitte die Farbe, zählt er stärker |
| Auswahl | `zusammen.py` entscheidet je 16er-Block, Ergebnis in `wahl.txt`. 1.615 von 1.738 Formen sind neu |
| Bisherige Fassung bleibt | Von Hand nachgezogene Stellen, Einzelkacheln, Rippen auf Bogen 31, Schattenformen auf 19 und 32 |
| Übrige Bögen | Unverändert. 70 bis 93 nutzen den Kern schon, bei Gegenständen, Schrift und Ringen ist die alte Fassung gleich gut oder besser |

Neu bauen: `python3 build/hd-batches/figuren-glatt/zusammen.py`, dann `python3 scripts/hd_pack_shapes.py --out app/src/main/assets/hd-pack/sprites/shapes.bin build/hd-batches/figuren-glatt/hd.bin`. Ausgangsbestand ist `figuren/gesamt/hd.bin`.

## Prüfstand

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | 47.862.528 von 50.331.648 Byte, unverändert |
| Validatortests, native Tests, Unit-Tests, App-Bau | bestanden | preview.69 (Code 393) |
| Kachelkanten | bestanden | 609 Sprünge statt 768 |
| Bildvergleich | bestanden | `vorher-nachher.png`, alle Bögen in `bilder/` |
| Spielansicht | bestanden | Kapitel 1, 3, 4, 5, 8 bis 13 kurz angespielt, kein Absturz, `spiel/` |

## Restpunkte

| Fall | Beobachtung |
|---|---|
| Link | Unverändert, wird nicht weiter ausgebaut |
| Nicht geprüft | Echtes Gerät, Bosse und die meisten Gegner im Spiel, Bildrate (Programm und Speicherbedarf unverändert) |
