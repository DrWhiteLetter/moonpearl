# HD-Kachelcharge Dorfkrüge und Zieh-Pose

- **Ziel und Umfang** – Krüge im Süden von Kakariko (Gebiet 33) und Links Haltung beim Ziehen
- **Revision** – `build/hd-batches/dorfkruege/rev-01/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner

## Krüge

Map16-Block 516 hat zwei Motive: auf dem Todesberg (Gebiet 4) ein Stein, im Dorf die obere Hälfte eines Krugs. Der Kachelsatz des Gebiets entscheidet. Das HD-Paket kannte nur den Stein.

- Manifest-ID 40516 ist die Dorffassung. `HdTile_DesertVariant` wählt sie in Gebiet 0x21.
- `krug.py` zeichnet beide Hälften (40516 und 1495) aus einem Bild.
- Alle Blöcke der Lichtwelt nach Kachelsatz verglichen: 516 ist der einzige mit zwei Motiven. In der Dunkelwelt sind es 1477, 2219, 2231, 2372 und 2373, alle durch `HdTile_DarkVariant` getrennt.

## Zieh-Pose

Im Original kippt der Kopf beim Ziehen nach unten in den Nacken, das Gesicht steht kopfüber. Die HD-Fassung drehte ihn aufrecht zum Betrachter. Neue Posen für `K12_48`/`B12_49` (nach unten) und `K6_50`/`B8_50` (zur Seite) in `scripts/hd_figures/link-neu/hand.json`. Einbau mit `einbau.py`: 14 Kacheln, alle anderen Figuren unverändert.

## Prüfstand

| Prüfung | Status | Befund |
|---|---|---|
| Paketvalidator | bestanden | 4489 Kacheln, 50.289.168 von 50.331.648 Byte, unverändert |
| Validator-, Export-, native und Unit-Tests | bestanden | Test für 516/40516 ergänzt |
| Spielansicht | bestanden | Preview 77 im Emulator: Krüge, Ziehen nach unten und nach rechts |
| Ziehen nach links und nach oben | Kontaktblatt | links ist die Spiegelung von rechts, oben unverändert |
| Echtes Gerät | nicht geprüft | |
