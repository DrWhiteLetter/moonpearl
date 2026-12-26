# HD-Kachelcharge Dunkelwelt, übrige Kacheln

- **Ziel und Umfang** – Alle übrigen Kacheln der Dunkelwelt: Nordwesten, Osten, Süden, bewegtes Wasser, Todesberg und Pyramide. 1.629 neue Einträge, dazu Korrekturen an Charge 1
- **Revision** – Belege unter `build/hd-batches/dunkelwelt-rest/`
- **Status** – abgenommen
- **Nächster Schritt** – keiner, vom Nutzer am 26.12.2026 abgenommen

## Eingaben und Ausgabe

| Feld | Eintrag |
|---|---|
| Vorlagen und Kachel-IDs | Originalgrafik, `ids.json` je Paket, Aufteilung mit `teilung.py` |
| Raster, Platzierung und Stilreferenz | 64 × 64 px je 16 × 16-Block, Stil der Charge `dunkelwelt` |
| Bildauftrag, Modell und verfügbare Parameter | Kein Bildmodell. Je Paket `zeichne.py`, dazu `nordwest/ersatz.py`. Einbau mit `python3 build/hd-batches/dunkelwelt-rest/einbau.py`, alles wiederholbar |
| Kandidatenpaket und Vergleichsbilder | `app/src/main/assets/hd-pack/tiles/darkworld/`, Vorschauen in `<paket>/kontakte/` |
| Spielstand oder Einstieg, Kamerapunkt und Laufstrecke | Kapitel 9, 6 und 8 mit `spiel/tour40.py`, Berg mit `spiel/berg2.py`, Pyramide mit `spiel/pyr.py`, Cheat „durch Wände gehen“ |
| Build, Anzeigegröße und Skalierungsmodi | `Moon-Pearl-HD-0.3.0-hd.preview.64.apk` (Code 388), Emulator |

| Paket | Einträge | Inhalt |
|---|---|---|
| `nordwest` | 412 | Skelettwald, Dorf der Diebe, Friedhof |
| `ost` | 239 | Palast der Dunkelheit, Labyrinth, Fluss |
| `sued` | 346 | Sumpf, Sumpfpalast, Eissee, Küste |
| `wasser` | 104 | Bewegtes Wasser, 3 Phasen, Wechsel alle 9 Spielbilder wie im Original |
| `todesberg` | 528 | Berg, Pyramide, goldene Bäume in 0x67 |

## Änderungen am Programm

- **Getrenntes Laden:** Lichtwelt mit Innenräumen und Dunkelwelt sind zwei Gruppen. Es liegt immer nur eine im Speicher, jede höchstens 48 MiB und 3.072 Einträge. Beim Weltwechsel dekodiert ein Hintergrund-Thread die andere Gruppe, so lange zeigt die App die Originalgrafik. `HdPack.kt` und der Validator rechnen genauso.
- **Fassungen je Gebiet:** `HdTile_DarkVariant` wählt am Berg, an der Pyramide und in 0x67 eigene Farben (Nummern ab 28000, 32000 und 36000). Diese Einträge stehen im Manifest hinter allen anderen.
- **Ebene dahinter:** `HdTile_SkipsBackdropMath` verhindert, dass Lava oder Himmel auf HD-Kacheln addiert wird. Wo sie sichtbar sein müssen, sind die Kacheln durchsichtig.

## Prüfstand

| Prüfung | Status | Beleg und Befund |
|---|---|---|
| Paketvalidator | bestanden | `pack-check.json`, Lichtwelt 2.265 Einträge und 40.981.248 Byte, Dunkelwelt 2.089 Einträge und 40.144.896 Byte |
| Native Tests, Unit-Tests und Validatortests | bestanden | Neu: Gruppenwahl, Wechsel, Abbruch, defekte Bilder, Fassungen je Gebiet |
| Speicherprüfung der Threads (ASan, TSan) | offen | Beide Werkzeuge starten auf diesem Rechner nicht |
| Weltwechsel im Spiel | bestanden | Mit preview.62 elf Wechsel, davon fünf direkt hintereinander, kein Absturz. HD war nach gut einer Sekunde da |
| Kontaktfälle in der PNG-Vorschau | bestanden | Alle Gebiete neben dem Original angesehen |
| Spielansicht im Stand | bestanden | `spiel/Fit`, `spiel/Integer`, `spiel/Fill`: 18 von 18 Punkten je Modus. Berg (6 Punkte) und Pyramide (6 Punkte) in Einpassen und Füllen |
| Spielansicht in Bewegung | bestanden | `strecke-6.mp4`, `-8`, `-9` je Modus, stichprobenartig angesehen |

## Befunde und Restpunkte

| Fall oder Bildkoordinate | Beobachtung | Auswirkung und nächste Aktion |
|---|---|---|
| Himmel und Ganons Turm am Todesberg | Bleiben in Originalgrafik, dazu kleine Flecken an schrägen Klippen vor dem Himmel | Blitz und Pulsieren ändern dort zur Laufzeit die Farben |
| Zu Fuß mit Cheat auf den Berg | Eckige Wolken, gelbe Lavarisse | Kein Kachelfehler: Das Spiel lädt dann Himmel und Lava nicht |
| Nicht geprüft | Echtes Gerät, Berg und Pyramide in Ganzzahlig, Eissee und Eispalast (0x75), goldene Bäume (0x67), geöffneter Schildkrötenfels, Pyramide mit Loch, Blitz am Berg | Ladezeit beim Weltwechsel am Gerät messen (Logzeile „HD tiles decoded“) |
