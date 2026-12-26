# HD-Kachelcharge Dunkelwelt, Grundlandschaft

- **Ziel und Umfang** – Erste HD-Kacheln der Dunkelwelt: die 460 häufigsten Kacheln (Boden, Wege, Bäume, Klippen, Ufer, Zäune, Blumen, Häuser, Dorf, Labyrinth, Skelettwald, Sumpf). Sie decken im Schnitt 87 % der Fläche ab, je Gebiet 68–98 %
- **Revision** – `rev-01`, Belege unter `build/hd-batches/dunkelwelt/rev-01/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner, vom Nutzer am 26.12.2026 abgenommen

## Eingaben und Ausgabe

| Feld | Eintrag |
|---|---|
| Vorlagen und Kachel-IDs | Originalgrafik. IDs in `ids.json` und im Paketmanifest als `dw_m16_NNNN`, Szene `overworld_darkworld` |
| Auswahl | `wahl.py` zählt alle Karten. Nur Kacheln, die in jedem Gebiet gleich aussehen und nicht animiert sind |
| Raster, Platzierung und Stilreferenz | 64 × 64 px je 16 × 16-Block. Stil der HD-Lichtwelt, Halme aus der fertigen Wiese 52 in den Farben der Dunkelwelt |
| Bildauftrag, Modell und verfügbare Parameter | Kein Bildmodell. `python3 build/hd-batches/dunkelwelt/rev-01/dunkel.py [Gebiet hex …] [--apply]`, reine Rechnung, wiederholbar. Kanten geglättet, Licht von links oben, Struktur je Fläche. Der Rand jeder Kachel richtet sich nach ihren häufigsten Nachbarn |
| Kandidatenpaket und Vergleichsbilder | `app/src/main/assets/hd-pack/tiles/darkworld/`, Vorschau je Gebiet in `kontakte/`, Originale in `orig/` |
| Spielstand oder Einstieg, Kamerapunkt und Laufstrecke | Kapitel 9 (Dorf), 6 (Palast im Osten), 8 (Skelettwald), Cheat „durch Wände gehen“, `spiel/tour40.py` |
| Build, Anzeigegröße und Skalierungsmodi | `Moon-Pearl-HD-0.3.0-hd.preview.61.apk` (Code 385), Emulator |

## Änderungen im Renderer

Alles in `app/src/main/cpp/hd_tile_layer.c`:

- Die Dunkelwelt benutzt das gerade Blockraster und die Lichteinstellungen der Lichtwelt. Die Sonderfälle einzelner Lichtweltkacheln gelten dort nicht.
- `HdTile_FillsBackdrop` füllt auch in der Dunkelwelt durchsichtige Stellen unter HD-Kacheln.
- `HdTile_LayerHasTiles`: Die Ebene für Regen und Nebel bekommt in der Dunkelwelt keine HD-Kacheln. Ihre leeren Felder haben dieselbe Kennung wie die Wiese.
- Todesberg (0x43, 0x45, 0x47) und Pyramide (0x5b) bleiben klassisch. Dort gelten andere Farben, und hinter den Kacheln liegt eine eigene Ebene.

## Prüfstand

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `pack-check.json`, 2.725 Geländeeinträge von 3.072, 49.954.816 von 50.331.648 Byte |
| Native Tests, Unit-Tests und Validatortests | bestanden | Neu: Szenen ohne HD, Füllregel, Ebenenregel, eigene Kachel je Welt für Block 52 |
| Lichtwelt unverändert | bestanden | Keine Kachel und kein Eintrag der Lichtwelt geändert |
| Kontaktfälle in der PNG-Vorschau | bestanden | 12 Gebiete in `kontakte/` angesehen |
| Spielansicht im Stand | bestanden | `spiel/Fit`, `spiel/Integer`, `spiel/Fill`, je 16 Punkte in 16 Gebieten. Osten von 0x51 und Norden von 0x58 nur in Einpassen mit preview.59, danach geriet Link dort in eine Hütte |
| Spielansicht in Bewegung | bestanden | `strecke-6.mp4`, `-8`, `-9` je Modus, stichprobenartig angesehen |

## Befunde und Restpunkte

| Fall oder Bildkoordinate | Beobachtung | Auswirkung und nächste Aktion |
|---|---|---|
| Schleier mit Muster im Sumpf (0x70) | Streifen über dem Bild, wenn man den Sumpf mit dem Cheat durch die Wand betritt | Geklärt, kein Fehler: Bei diesem Übergang lädt das Spiel den Regen nicht. Nach Betreten und Verlassen der Höhle bei 812/3375 regnet es richtig (`sumpf/hoehle`). Ohne Cheat ist der Weg versperrt |
| Übrige Kacheln | In dieser Charge noch klassisch | Erledigt in der Charge `dunkelwelt-rest`, dort auch das getrennte Laden je Welt und Korrekturen an Kacheln dieser Charge (Baumflecken, Trittsteine, Ränder am Wasser) |
| Wasser und Ufer | In dieser Charge noch klassisch | Erledigt in `dunkelwelt-rest`, bewegt sich im Spiel in drei Phasen |
| Nicht geprüft | Echtes Gerät | Weltwechsel, Todesberg und Pyramide siehe `dunkelwelt-rest` |
