// Host unit tests for hd_dialogue_font.c (glyph mapping, umlauts, viewport projection,
// scissor clamping, and SNES BG3 suppression lifecycle).
//
// Compile & run:
//   cc -std=c11 -Wall -Wextra -Werror -DHD_DIALOGUE_NO_GL -Iapp/src/main/cpp \
//     app/src/main/cpp/hd_dialogue_font.c app/src/main/cpp/moonpearl_viewport.c app/src/test/cpp/hd_dialogue_font_test.c -lm -o /tmp/hd_dialogue_font_test && /tmp/hd_dialogue_font_test

#include "hd_dialogue_font.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "screen_test_util.h"

static void AssertNear(float actual, float expected, float eps, const char *label) {
  if (fabsf(actual - expected) > eps) {
    fprintf(stderr, "FAIL %s: expected %.6f, got %.6f\n", label, expected, actual);
    assert(0);
  }
}

static void TestGlyphMappingGermanAndUs(void) {
  // ASCII A-Z (0..25), a-z (26..51), 0-9 (52..61)
  assert(HdDialogue_MapGlyphCell(0, true) == 0);    // 'A'
  assert(HdDialogue_MapGlyphCell(25, true) == 25);  // 'Z'
  assert(HdDialogue_MapGlyphCell(26, true) == 26);  // 'a'
  assert(HdDialogue_MapGlyphCell(51, true) == 51);  // 'z'
  assert(HdDialogue_MapGlyphCell(52, true) == 52);  // '0'
  assert(HdDialogue_MapGlyphCell(61, true) == 61);  // '9'

  // Punctuation & cursor
  assert(HdDialogue_MapGlyphCell(62, true) == 62);  // '!'
  assert(HdDialogue_MapGlyphCell(63, true) == 63);  // '?'
  assert(HdDialogue_MapGlyphCell(64, true) == 64);  // '-'
  assert(HdDialogue_MapGlyphCell(65, true) == 65);  // '.'
  assert(HdDialogue_MapGlyphCell(66, true) == 66);  // ','
  assert(HdDialogue_MapGlyphCell(68, true) == 68);  // '>'
  assert(HdDialogue_MapGlyphCell(97, true) == 97);  // ':'

  // German umlauts & sharp S in kTextAlphabet_DE
  assert(HdDialogue_MapGlyphCell(90, true) == 90);   // 'ö'
  assert(HdDialogue_MapGlyphCell(95, true) == 95);   // 'ü'
  assert(HdDialogue_MapGlyphCell(96, true) == 96);   // 'ß'
  assert(HdDialogue_MapGlyphCell(108, true) == 108); // 'Ä'
  assert(HdDialogue_MapGlyphCell(109, true) == 109); // 'Ö'
  assert(HdDialogue_MapGlyphCell(110, true) == 110); // 'Ü'
  assert(HdDialogue_MapGlyphCell(111, true) == 111); // 'ä'

  // US overrides vs EU
  assert(HdDialogue_MapGlyphCell(77, false) == 112); // US [Up]
  assert(HdDialogue_MapGlyphCell(78, false) == 113); // US [Down]
  assert(HdDialogue_MapGlyphCell(79, false) == 114); // US [Left]
  assert(HdDialogue_MapGlyphCell(80, false) == 115); // US [Right]
  assert(HdDialogue_MapGlyphCell(90, false) == 116); // US '<'
  assert(HdDialogue_MapGlyphCell(90, true) == 90);   // DE 'ö'

  // Out-of-range indices cleanly return -1 for fallback
  assert(HdDialogue_MapGlyphCell(-1, true) == -1);
  assert(HdDialogue_MapGlyphCell(112, true) == -1);
  assert(HdDialogue_MapGlyphCell(95, false) == -1);
}

static void TestViewportProjectionAndScissor(void) {
  // Standard 4:3 (256x224): full BG3 maps to [-1, 1] x [1, -1]
  HdDialogueRectF full = HdDialogue_ProjectSnesRectToNdc(0.0f, 0.0f, 256.0f, 224.0f, 256, 224);
  AssertNear(full.x0, -1.0f, 1e-5f, "4:3 x0");
  AssertNear(full.x1,  1.0f, 1e-5f, "4:3 x1");
  AssertNear(full.y0,  1.0f, 1e-5f, "4:3 y0");
  AssertNear(full.y1, -1.0f, 1e-5f, "4:3 y1");

  // Widescreen 16:9 (396x224): centered dialogue box [32..224] stays symmetric around x=0
  HdDialogueRectF wide = HdDialogue_ProjectSnesRectToNdc(32.0f, 144.0f, 224.0f, 208.0f, 396, 224);
  AssertNear(wide.x0, -wide.x1, 1e-5f, "widescreen symmetry");
  assert(wide.x0 > -1.0f && wide.x1 < 1.0f);
  assert(wide.y0 > wide.y1);

  // Scissor clamping with Fill/overscan viewport extending beyond drawable bounds
  int sc[4];
  HdDialogue_ComputeScissorRect(40.0f, 152.0f, 208.0f, 200.0f,
                                396, 224,
                                -100, -20, 2600, 1120,
                                2400, 1080, sc);
  assert(sc[0] >= 0 && sc[1] >= 0);
  assert(sc[0] + sc[2] <= 2400);
  assert(sc[1] + sc[3] <= 1080);
  assert(sc[2] > 0 && sc[3] > 0);
}

static void TestSuppressionLifecycleAndFallback(void) {
  int x0, y0, x1, y1;
  HdDialogue_OnFinish();
  HdDialogue_SyncFrame(14, 2, 1, 0x0f, 0, 396, 224);
  assert(!HdDialogue_ShouldSuppressSnesBox(&x0, &y0, &x1, &y1));

  // Start a German dialogue at bottom position 0x6244 (tile x=4, y=18 -> px 32, 144)
  HdDialogue_OnInit(0x6244, 0x3980, true);
  HdDialogue_OnBorder(8);
  assert(HdDialogue_ShouldSuppressSnesBox(&x0, &y0, &x1, &y1));
  assert(x0 == 32 && y0 == 144 && x1 == 224 && y1 == 208);

  // Emit German umlaut glyphs ("Äöüß")
  HdDialogue_OnGlyph(0, 0, 6, 108);  // Ä
  HdDialogue_OnGlyph(0, 6, 6, 90);   // ö
  HdDialogue_OnGlyph(0, 12, 6, 95);  // ü
  HdDialogue_OnGlyph(0, 18, 6, 96);  // ß
  assert(HdDialogue_ShouldSuppressSnesBox(&x0, &y0, &x1, &y1));

  // Scroll 16 steps cleanly
  for (int s = 1; s <= 15; s++) HdDialogue_OnScrollStep(s);
  HdDialogue_OnScrollStep(0);
  assert(HdDialogue_ShouldSuppressSnesBox(&x0, &y0, &x1, &y1));

  // Force blank hides suppression
  HdDialogue_SyncFrame(14, 2, 1, 0x80, 0, 396, 224);
  assert(!HdDialogue_ShouldSuppressSnesBox(&x0, &y0, &x1, &y1));
  HdDialogue_SyncFrame(14, 2, 1, 0x0f, 0, 396, 224);
  assert(HdDialogue_ShouldSuppressSnesBox(&x0, &y0, &x1, &y1));

  // The story in the title sequence scrolls the text layer.
  HdDialogue_SyncFrame(20, 5, 1, 0x0f, 20, 396, 224);
  assert(HdDialogue_ShouldSuppressSnesBox(&x0, &y0, &x1, &y1) && y0 == 124 && y1 == 188);
  HdDialogue_SyncFrame(14, 2, 1, 0x0f, 0, 396, 224);

  // Item choice box falls back to stock SNES cleanly
  HdDialogue_OnChooseItem();
  assert(!HdDialogue_ShouldSuppressSnesBox(&x0, &y0, &x1, &y1));

  // Leaving the story for the file selection drops the text.
  HdDialogue_OnInit(0x6244, 0x3980, true);
  HdDialogue_OnBorder(8);
  assert(HdDialogue_ShouldSuppressSnesBox(&x0, &y0, &x1, &y1));
  HdDialogue_SyncFrame(1, 0, 1, 0x0f, 0, 396, 224);
  assert(!HdDialogue_ShouldSuppressSnesBox(&x0, &y0, &x1, &y1));

  // Writing over a line replaces what was there, spaces included.
  HdDialogue_OnInit(0x6244, 0x3980, true);
  HdDialogue_OnGlyph(0, 0, 6, 1);
  HdDialogue_OnGlyph(0, 6, 6, 2);
  HdDialogue_OnGlyph(0, 0, 4, 89);
  assert(HdDialogue_ShouldSuppressSnesBox(&x0, &y0, &x1, &y1));
  HdDialogue_OnGlyph(0, 4, 4, 89);
  assert(!HdDialogue_ShouldSuppressSnesBox(&x0, &y0, &x1, &y1));

  // Moving the pointer of a choice only rewrites the pointer, the answers stay.
  HdDialogue_OnInit(0x6244, 0x3980, true);
  HdDialogue_OnGlyph(0, 0, 8, 68);
  HdDialogue_OnGlyph(0, 8, 6, 1);
  HdDialogue_OnGlyph(0, 0, 8, 89);
  assert(HdDialogue_ShouldSuppressSnesBox(&x0, &y0, &x1, &y1));

  // Finish resets cleanly
  HdDialogue_OnFinish();
  assert(!HdDialogue_ShouldSuppressSnesBox(&x0, &y0, &x1, &y1));
}

// The text box stays on the screen in all of its places, with and without "fill screen".
static int g_moved;
static void CheckBox(const TestScreen *t) {
  static const uint16_t kPlaces[] = {0x6125, 0x6244, 0x61e8};
  for (int i = 0; i < 3; i++) {
    HdDialogue_SyncFrame(14, 2, 1, 0x0f, 0, t->snes_w, t->snes_h);
    HdDialogue_OnInit(kPlaces[i], 0x3980, true);
    if (i < 2) {  // the third place is for the choice after a game over, without a box
      HdDialogue_OnBorder(1);
      const float opening = HdDialogue_Bounds().y1;
      HdDialogue_OnBorder(8);
      AssertNear(opening, HdDialogue_Bounds().y1, 1e-6f, "box does not move while it opens");
    }
    const HdDialogueRectF b = HdDialogue_Bounds();
    const MoonPearlViewport v = MoonPearlKeepVisible(t->view, t->w, t->h, b.x0, b.y0, b.x1, b.y1);
    assert(OnScreen(t, v, b.x0, b.y0, b.x1, b.y1));
    if (!SameView(v, t->view)) {
      assert(t->fill);  // nothing moves while the whole picture is visible
      g_moved++;
    }
    HdDialogue_OnFinish();
  }
}

static void TestScreens(void) {
  assert(ForEachScreen(CheckBox) > 100);
  assert(g_moved > 0);
}

int main(void) {
  TestScreens();
  TestGlyphMappingGermanAndUs();
  TestViewportProjectionAndScissor();
  TestSuppressionLifecycleAndFallback();
  printf("hd_dialogue_font_test: ALL PASSED\n");
  return 0;
}
