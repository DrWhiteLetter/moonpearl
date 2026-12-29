# HD-Kachelcharge Teichufer, Bäume und Weg

- **Ziel und Umfang** – Kachelfehler aus einem Screenshot in Gebiet 18 (0x12): abgeschnittener Schatten und Brüche am unteren Teichufer auf beiden Seiten, zerschnittene Felsen oben rechts, Farbkästen in den Baumkronen, braune Flecken und Kieselreste im Weg. Alle Kacheln gelten für die ganze Lichtwelt.
- **Revision** – `rev-01`, Belege und Skripte unter `build/hd-batches/teichufer/`.
- **Status** – abgenommen
- **Nächster Schritt** – keiner. Nicht auf einem echten Gerät getestet.

## Aufbau

| Teil | Kacheln | Vorgehen (`rev-01/`) |
|---|---|---|
| Unteres Ufer | 284–286, 293, 294, 498, 656, 759, 772, 807, 922, 933 | `ufer.py`: Form des Originals über die Kachelgrenzen hinweg geglättet, Farben der sauberen Nachbarn, ein durchgehendes Band. 293/284 sind Spiegelungen von 294/286. |
| Oben rechts | 200, 313, 321, 353, 720, 721, 725 | Im Original genau das Spiegelbild von 331, 335, 336, 339 und 724, deshalb gespiegelt. |
| Innenecken | 337, 570 | Neu gezeichnet, 570 hat eine eigene Datei (vorher 211). |
| Wellen und Wasserton | 760, 768, 808, 921, 928 | Wellenbögen aus 805/807 übernommen, helle Kästen laufen zum offenen Wasser aus. |
| Runde Bäume | 102 Kacheln, u. a. 0–23, 28–31, 118–127, 174–178, 1094–1101, 1553, 1554 | `krone.py`: Eine Krone (256 × 224 Texel) gemalt und nach den festen 8×8-Plätzen des Originals zerlegt. Überlappungen und Klippenränder entstehen aus derselben Krone. Wurzeln unverändert. 1553/1554 haben eigene Dateien, vorher fehlte dort die Klippe. |
| Weg | 166, 421, 535 | `weg.py`: Sandton der Nachbarn, abgeschnittener Kiesel entfernt. |

Die Baumkacheln tragen den Wiesenton schon in der Datei und stehen in `IsPrebalanced` (`hd_tile_layer.c`). Sonst hält die Bodenkorrektur helles Laub für Wiese.

## Prüfstand rev-01

| Prüfung | Status | Befund |
|---|---|---|
| Paketvalidator, Validator-, Export- und native Tests | bestanden | 50.289.168 von 50.331.648 Byte entpackt. Es bleiben rund 42 KB, also zwei Kacheln Reserve. |
| Kontaktvorschau | bestanden | Alle Baumkacheln mit Nachbarn; 265 von 333 Nachbarschaften der Klippenkacheln in 24 Ausschnitten |
| Im Spiel | bestanden | Gebiet 18, vier Kamerapunkte: `im-spiel-teich.png`, `im-spiel-ufer.png` |
| Dunkelwelt | bestanden | Gebiet 82 (gleiche Stelle) in der Vorschau ohne diese Fehler, nicht geändert |
| Echtes Gerät | offen | nicht getestet |
