# Gegenstandsmenü in HD

Das Menü (START) zeichnet `app/src/main/cpp/hd_menu.c`: durchscheinende Tafeln, deutsche
oder englische Schrift (nach der Sprache der Dialoge), die Symbole der Anzeige.

- **Ablauf:** Das Spiel führt sein Menü unverändert weiter. `HdMenu_Build` macht aus dem
  Zustand eines Bildes eine Liste aus Formen, Symbolen und Buchstaben (ohne OpenGL, im Test
  prüfbar), `HdMenu_GlRender` zeichnet sie. Patch 0036 liefert den Zustand und lässt BG3 so
  lange weg. Fehlt OpenGL ES oder die Schrift, erscheint das alte Menü.
- **Milchglas:** Kopie des fertigen Bildes mit ihren Verkleinerungen. Scheitert die Kopie,
  werden die Tafeln einfarbig.
- **Platz:** Die Tafeln enden bei Zeile 192, darunter liegen START und SELECT der
  Bildschirmtasten.
- **Symbole:** Zellen 48 bis 51 in `hud_status_hd.png` (Karte, Kompass, großer Schlüssel,
  geöffnete Truhe) aus `scripts/hd_generate_hud_status.swift`. Übernommen wurden nur diese
  Zellen, weil neuere Schriftfassungen die Ziffern sonst leicht ändern. In `hud_items.png`
  ist das eingezeichnete „.2“ am Master-Schwert entfernt.
- **Test:** `app/src/test/cpp/hd_menu_test.c` prüft Namen, Übergänge und an 20000
  zufälligen Zuständen, dass nichts aus seiner Tafel ragt.

## Beschnittenes Bild

Mit „Bildschirm ausfüllen“ (Voreinstellung) fehlen je nach Bildschirm oben und unten einige Zeilen. `HdMenu_Fit` verkleinert und verschiebt das Menü so, dass es ganz im sichtbaren Teil liegt. Der Test `TestFit` prüft das für mehrere Bildschirmformate.

Statusanzeige und Dialogbox bleiben mit `MoonPearlKeepVisible` ebenfalls im sichtbaren Teil. Auf Bildschirmen, auf denen sie ohnehin ganz zu sehen sind, ändert sich nichts.

Alles, was über dem Bild liegt, wird mit „Bildschirm ausfüllen“ an und aus geprüft (`screen_test_util.h`: 13 Bildschirme, 224 und 240 Zeilen, alle Bildformate). Aufruf aller nativen Tests: `sh scripts/test_native.sh`. Auch Prüfungen im Emulator brauchen beide Einstellungen, weil `fill_screen` dort gespeichert bleibt.

Die Sprache des Menüs richtet sich nach der eingestellten Sprache: Deutsch nur bei „de“, sonst Englisch (auch bei Französisch).
