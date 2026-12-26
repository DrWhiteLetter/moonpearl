# Moon Pearl – Umsetzungsplan für ALttP in moderner HD-Grafik

Ziel: Das komplette **The Legend of Zelda: A Link to the Past** auf Basis von `zelda3` und **Moon Pearl Diorama HD** (`0.3.0-hd.diorama-preview`) in moderner, einheitlicher HD-Grafik auf Android spielbar machen – ohne das Spiel neu zu programmieren und ohne jeden Raum einzeln von Hand nachzubauen.

[Aufgaben & Workflow-Checkliste](HD-Grafik.md) · [Diorama-0.2.0-Basis](Umsetzungsplan.md) · [Testszenen](Tasks.md#5-qualität-und-leistung)

---

## 1. Grundprinzip: Tile-IDs & Shader statt Einzelräume

*A Link to the Past* besteht intern aus rund 100+ Oberwelt-/Dungeon-Sektoren und ~300 Innenräumen, baut diese aber aus **wiederverwendbaren Kacheln (`8×8` / `16×16`) und Sprite-Bögen** aus `zelda3_assets.dat` zusammen.

- **Was NICHT funktioniert:** Ganze Räume (wie ein komplettes Hausbild) per KI generieren und nachträglich auf das SNES-Kollisionsraster zurechtschieben. Jede Abweichung um wenige Pixel bricht Türen, Laufwege und Verdeckung.
- **Was funktioniert:**
  1. **Spiel-Logik (`zelda3`) komplett behalten** – Physik, Rätsel, Dungeons, Kollisionen und Spielstände bleiben zu 100 % exakt.
  2. **HUD & Schrift zuerst in echtes HD** – Herzen, Zähler, Item-Symbole und deutsche Dialogschrift sofort scharf in nativer Display-Auflösung darstellen.
  3. **Tile-ID-Austausch auf dem SNES-Raster (`4×`):** Eine Kachel (`16×16` Spielpixel → `64×64` Bildpixel) wird einmal über ihre Kachel-ID/Palette ersetzt und gilt dann automatisch in *allen* passenden Häusern, Dungeons oder Oberwelt-Gebieten.
  4. **Diorama-HD-2.0-Beleuchtung per OpenGL ES:** Einheitliche weiche Schlagschatten, Fackel-/Lampenlicht, Wasser-Highlights und Tiefenstaffelung sorgen im Shader für einen modernen *HD-2D*-Look – auch dort, wo einzelne Kacheln noch vom Original stammen.
  5. **Hero-Sprites (Link & häufigste Figuren/Props) über das Original-Sprite-Layout** einbinden, damit Haltungen, Verdeckung und Animationen jederzeit auf das Original zurückfallen können, falls ein Frame noch fehlt.

---

## 2. Ausbauphasen (aufbauend auf `0.3.0-hd.diorama-preview`)

Etappen 1–3 (Emulator-Vergleich, Android-Skalierung und das Profil **Diorama HD**) sind in `0.3.0-hd.diorama-preview` bereits umgesetzt. Danach folgen fünf kompakte Etappen:

| Etappe | Inhalt | Warum in dieser Reihenfolge? |
|---|---|---|
| **4. Asset-Export & Tile-Katalog** | Reproduzierbarer Python-Exporter aus `zelda3_assets.dat` + HD-Paketstruktur (`4×`) mit Raster- und Nahtprüfung | Macht alle echten Kacheln, Paletten und Sprite-Sheets als saubere PNGs sichtbar und sofort bearbeitbar. |
| **5. HD-HUD, Schrift & Menüs** | Scharfe Schrift (`ä, ö, ü, ß`), Herzen, Rubine, Item-Icons und Weltkarte in Ausgabeauflösung | Größter sichtbarer Qualitätssprung über das gesamte Spiel mit sehr geringem Aufwand. |
| **6. Tile-ID-Renderer & Beleuchtung** | Zuordnung von `BG1`/`BG2`-Tiles auf das 4×-HD-Paket + gemeinsame Schatten-/Licht-Stufe im OpenGL-ES-Renderer | Ein einziges Boden-/Gras-/Wand-Tileset wertet dutzende Räume gleichzeitig ohne neue Kollisionsfehler auf. |
| **7. HD-Link & häufige Figuren** | 4×-Sprite-Sheet passend zum Original-OAM-Layout (`player_oam.c`), PPU-Verdeckung, Höhenwechsel, Bodenschatten | Link ist ständig im Bildmittelpunkt; lückenhafter Fallback schützt das gesamte Spiel vor fehlenden Posen. |
| **8. UI, Paket-Sicherheit & Pixel 10a** | Trennbare Schalter, sichere Fallbacks, UI-Tests (`320 dp`, `140 %` Schrift), Vorab-APK & Zielgerät-Abnahme | Saubere, stabile 60 FPS und Rückkehr zur Originalgrafik jederzeit möglich. |

---

## 3. Asset-Format: Wo die Kacheln liegen und wie man sie bearbeitet

### Wo liegen die Originaldaten?
Die komprimierten Original-Ressourcen stecken in der lokalen Spieldatei **`zelda3_assets.dat`** (im Workspace-Stammverzeichnis) bzw. werden durch die Python-Skripte unter [`external/zelda3/assets/`](../../external/zelda3/assets/) aus einer ROM gepackt/entpackt:
- [`compile_resources.py`](../../external/zelda3/assets/compile_resources.py) / [`extract_resources.py`](../../external/zelda3/assets/extract_resources.py)
- [`sprite_sheets.py`](../../external/zelda3/assets/sprite_sheets.py) (für Sprites, Link, HUD-Icons und Schriften inkl. `--sprites-from-png`)

### Welches Format haben Kacheln und Sprites?
- **SNES-Rohformat intern (in `zelda3_assets.dat`):**
  - **Hintergrund-Kacheln (`kBgGfx`):** komprimierte planare **3bpp / 4bpp**-Grafikblöcke aus `8×8`-Pixel-Kacheln, zusammengesetzt über `kMap16ToMap8` (`16×16`-Kartenblöcke) und `kMap32ToMap16_*` (`32×32`-Blöcke), eingefärbt durch die jeweils aktive Szenenpalette (`15-Bit BGR555`).
  - **Sprites (`kSprGfx`, Link & Gegner):** planare `8×8`-Tiles (`3bpp` für normale Sprites/Gegner, `4bpp` für Links 448 px hohes Sprite-Sheet).
  - **Export-Format für dich / HD-Paket (Ziel in Etappe 4):** Standard-**RGBA-PNGs** im festen **`4×`-Maßstab**:
    - `1` Spiel-Subtile (`8×8` px) = **`32×32` px** (RGBA-PNG)
    - `1` Standard-Kachel (`16×16` px, z. B. Bodenplatte, Grasblock, Vase, Truhe) = **`64×64` px** (RGBA-PNG)
    - Metadaten / Atlas-Zuordnung als einfaches **JSON** (Tile-ID, Tileset, Palette, Flip/Animation).

### Womit bearbeiten und wie KI sinnvoll einsetzen?
- **Bild-/Pixel-Editoren (empfohlen):**
  - **Aseprite** oder **Krita** / **Photoshop** / **GIMP**: Raster fest auf **32×32 px** oder **64×64 px** stellen, Kachel-Wrapping („Tiled Mode“ / Wrap-Around in Krita oder Aseprite) einschalten, damit Übergänge nahtlos bleiben.
- **Kann man daraus mit KI HD-Grafiken erstellen?**
  **Ja – aber nur rastergebunden, niemals über freie Szenen-Prompts:**
  1. **Was funktioniert (empfohlen):**
     - **Exportierte `1×`-Tile-Sheets / Sprite-Sheets (mit sauberem `4×` Nearest-Neighbor hochskaliert) als feste Vorlage (`Img2Img` + ControlNet `Tile`/`Canny` mit niedriger bis mittlerer Denoising-Stärke `0.35–0.55`)** überarbeiten. So bleiben Umrisse, Kachelanschlüsse und Perspektive exakt auf dem `64×64`-Raster.
     - Alternativ: **nahtlose Materialtexturen** (`256×256` oder `512×512`, explizit *seamless / tileable*) per KI erzeugen und als `64×64`-Kacheln ins Atlas-Raster schneiden.
     - Danach immer mit **Nachbar-Kachel-Check** (3×3-Teppich in Krita/Skript) und sauberem **Alpha-Rand** (kein weißer/grauer Saum um freigestellte Props/Sprites) prüfen.
  2. **Was NICHT funktioniert:**
     - „Male dieses Zimmer / diese Wiese schön“ ohne festes `64×64`-Grid: Die KI verschiebt Möbel, Wege und Bäume um 5–20 Pixel, wodurch die echten SNES-Kollisionen nicht mehr passen.
     - Unterschiedliche Prompts pro Kachel ohne gemeinsame Farbpalette / Lichtrichtung: Die Kacheln passen im Spiel nicht zusammen und flimmern beim Scrollen.

### Reproduzierbarer Asset-Exporter (Standardbibliothek, ohne `pip`-Abhängigkeiten)
Das reine Python-3-Skript [`scripts/hd_export_assets.py`](../../scripts/hd_export_assets.py) entpackt `zelda3_assets.dat` reproduzierbar und ohne externe Bibliotheken (`PIL`/`Pillow` nicht nötig) in bearbeitbare **`1×`- und `4×`-RGBA-PNGs** plus `catalog.json`:

```bash
cd moonpearl
python3 scripts/hd_export_assets.py --assets ../zelda3_assets.dat --out build/hd-assets-export
```

- **CLI-Flags:**
  - `--assets <pfad>`: Pfad zu `zelda3_assets.dat` (Standard: `../zelda3_assets.dat` aus `moonpearl/`)
  - `--out <ordner>`: Zielverzeichnis für `1x/`, `4x/` und `catalog.json` (Standard: `build/hd-assets-export`, durch `build/` automatisch gitignored)
- **Unit- & Integrationstests:**
  ```bash
  cd moonpearl
  python3 -m unittest scripts/test_hd_export_assets.py -v
  ```
- **Export-Struktur unter `moonpearl/build/hd-assets-export/`:**
  - `catalog.json` – vollständiger Index aller exportierten PNGs (`1×`-/`4×`-Dimensionen, Scale-Faktor, Bit-Tiefe, Paletteninfos, Map16-/Tile-IDs und Zeichenbreiten der VWF-Schrift).
  - `1x/` und `4x/` (identische Unterordner; `4x/` strikt per Nearest-Neighbor auf `32×32` pro `8×8`-Subtile bzw. `64×64` pro `16×16`-Kachel skaliert):
    - `bg-tilesets/raw/bg_000.png` … `bg_114.png` – alle 115 dekomprimierten `kBgGfx`-Rohbögen in Graustufen.
    - `bg-tilesets/scenes/*.png` – komplette 8-Slot-VRAM-Hintergrundatlanten (`512` Kacheln) mit aktiven Szenenpaletten für Oberwelt (`0x2C`, `0x35`, `0x40`), Link’s House (`0x104`), Hyrule Castle (`0x02`) und Eastern Palace (`0xC8`).
    - `map16-samples/*.png` – zusammengesetzte `16×16` → `64×64`-Vorlagen aus `kMap16ToMap8` und `kPredefinedTileData`: `overworld_grass_path_trees.png`, `overworld_water_lake_hylia.png`, `overworld_darkworld.png`, `links_house_indoor.png`, `dungeon_walls_floor.png`, `dungeon_eastern_palace.png`.
    - `sprites/link/link_green_tunic.png` – vollständiges `4bpp`-Link-Sprite-Sheet (`128×448` / `512×1792`) mit grüner Tunika und transparentem Alpha.
    - `sprites/common/spr_*.png` – häufige `kSprGfx`-Bögen (Wachen/Soldaten, Drops/Büsche/Items, Dorfbewohner/NPCs, Onkel, Gegner) mit transparentem Alpha und passenden SNES-Sprite-Paletten.
    - `hud/hud_icons.png`, `hud/hud_items_assembled.png`, `hud/font_de.png`, `hud/font_en.png` – `2bpp`-HUD-Icons (`kSprGfx` `106/107/105`), zusammengesetzte Inventar-Icons sowie die deutsche (`ä, ö, ü, ß`) und englische Dialogschrift (`kDialogueFont`) mit transparentem Hintergrund.

### Gemeinsames 4×-HD-Paketformat (`hd-pack/`) & automatisierter Validator
Das gebündelte technische Pilot-Paket liegt unter [`app/src/main/assets/hd-pack/`](../../app/src/main/assets/hd-pack/) und legt das gemeinsame Paketformat für alle kommenden HD-Etappen fest:
- **`manifest.json`** (`schema_version: 1`, `pack_id`, `scale: 4`, `tile_size: 64`, `subtile_size: 32`, `max_atlas_dimension`, `max_total_decoded_bytes`):
  - **`hud_sheets`**: Liste von RGBA-PNG-Sprite-/HUD-Bögen mit `id`, `file`, `scene_group`, `cell_width`, `cell_height`, `columns`, `rows`, `alpha_cutout` (Pilot: `hud/hud_items.png`, `384×384`, 6×6 Zellen à `64×64`).
  - **`terrain_tiles`**: Liste von `64×64`-RGBA-PNG-Kacheln mit `id`, `file`, `scene_group`, `map16_ids`, `map8_words`, `repeatable`, `alpha_cutout` (Pilot: 15 Oberwelt-Gras-/Weg-/Busch-Kacheln unter `tiles/overworld/` sowie 3 Start-Haus-Boden-/Wand-Kacheln `in_wood_floor`, `in_wall_top`, `in_wall_bot` unter `tiles/indoor/`).
- **Grenzen des Pakets:** `max_total_decoded_bytes` steht auf 48 MiB (App und Validator erlauben höchstens 64 MiB), dazu höchstens 3.072 Kacheleinträge (`kHdTileMaxEntries`). Beide Grenzen gelten je Gruppe: Lichtwelt mit Innenräumen und Dunkelwelt. Es liegt immer nur eine Gruppe im Speicher; die andere wird beim Weltwechsel im Hintergrund geladen, solange zeigt die App die Originalgrafik. Übersteigt der Kachelatlas `GL_MAX_TEXTURE_SIZE` des Geräts, zeigt die App die Originalgrafik.
- **Automatisierter Paket-Validator (Python-Standardbibliothek, ohne `pip`-Abhängigkeiten):**
  ```bash
  cd moonpearl
  python3 scripts/hd_validate_pack.py --pack app/src/main/assets/hd-pack
  python3 -m unittest scripts/test_hd_validate_pack.py -v
  ```
  Prüft Schema, `4×`-Maßstab, doppelte IDs, sichere Relativpfade, 8-Bit-RGBA-PNG-Integrität, exakte Raster-Abmessungen (`64×64` bzw. `columns×cell_width × rows×cell_height`), Atlas-/Speicherlimits, **Alpha-Saum** (`alpha_cutout: true`, keine hellen Halo-Kanten) sowie die **3×3-Nahtkontinuität** (mittlere RGB-Kantenabweichung links/rechts und oben/unten) auf allen `repeatable: true`-Kacheln.
- **Strikter Android-Loader mit Fallback:** [`HdPack.kt`](../../app/src/main/java/io/github/doutorraposo/moonpearl/HdPack.kt) (abgesichert über [`HdPackTest.kt`](../../app/src/test/java/io/github/doutorraposo/moonpearl/HdPackTest.kt)) prüft `manifest.json`, PNG-`IHDR`-Header, Rastermaße und Speicherbudgets zur Laufzeit und liefert entweder `Resolution.Ready(pack)` oder `Resolution.Fallback(reason)`, sodass fehlerhafte oder unvollständige Pakete lückenlos auf die Originalgrafik zurückfallen.

---

## 4. Messbare Qualitätsziele
- **Exakte Ausrichtung:** Jede HD-Kachel belegt pixelgenau ihr `4×`-SNES-Feld (`32×32` pro `8×8`, `64×64` pro `16×16`).
- **Kein Doppelfilter:** Geladene HD-Kacheln/Sprites/HUD-Elemente werden **nicht** nochmal durch xBR geglättet; nur Fallback-Originalkacheln laufen durch Diorama-Glättung.
- **Nahtlos & ruhig:** Beim Scrollen in vier Richtungen treten keine Fugen, Kantenblitzer oder Alpha-Halos auf.
- **60 FPS & voller Rückfall:** Fehlt ein HD-Asset oder ist das Paket deaktiviert, zeigt das Spiel lückenlos die bisherige Grafik.
