// Host unit tests for hd_hud_icons.c (item-ID to 6x6 hud_items.png slot mapping,
// heart container full/half/empty breakdown, widescreen/4:3 HUD projection, and
// suppression / fallback behavior).
//
// Compile & run:
//   cc -std=c11 -Wall -Wextra -Werror -DHD_HUD_NO_GL -Iapp/src/main/cpp \
//     app/src/main/cpp/hd_hud_icons.c app/src/main/cpp/hd_menu.c app/src/main/cpp/moonpearl_viewport.c app/src/test/cpp/hd_hud_icons_test.c -lm -o /tmp/hd_hud_icons_test && /tmp/hd_hud_icons_test

#include "hd_hud_icons.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "screen_test_util.h"

static void AssertNear(float actual, float expected, float eps, const char *label) {
  if (fabsf(actual - expected) > eps) {
    fprintf(stderr, "FAIL %s: expected %.6f, got %.6f\n", label, expected, actual);
    assert(0);
  }
}

static void TestItemSlotMapping(void) {
  // Unowned items return None
  HdHudIconRef r = HdHud_MapInventoryItem(1, 0, 0);
  assert(r.atlas == kHdAtlas_None && r.cell == -1);
  r = HdHud_MapInventoryItem(0, 1, 0);
  assert(r.atlas == kHdAtlas_None);
  r = HdHud_MapInventoryItem(21, 1, 0);
  assert(r.atlas == kHdAtlas_None);

  // Bow: no arrows (1,3) -> cell 0; with arrows (2,4) -> cell 1
  r = HdHud_MapInventoryItem(1, 1, 0);
  assert(r.atlas == kHdAtlas_Items && r.cell == 0);
  r = HdHud_MapInventoryItem(1, 2, 0);
  assert(r.atlas == kHdAtlas_Items && r.cell == 1);
  r = HdHud_MapInventoryItem(1, 4, 0);
  assert(r.atlas == kHdAtlas_Items && r.cell == 1);

  // Boomerang: blue -> 2, red -> 3
  r = HdHud_MapInventoryItem(2, 1, 0);
  assert(r.atlas == kHdAtlas_Items && r.cell == 2);
  r = HdHud_MapInventoryItem(2, 2, 0);
  assert(r.atlas == kHdAtlas_Items && r.cell == 3);

  // Hookshot -> 4, Bombs -> 5, Mushroom -> 6, Powder -> 7
  assert(HdHud_MapInventoryItem(3, 1, 0).cell == 4);
  assert(HdHud_MapInventoryItem(4, 10, 0).cell == 5);
  assert(HdHud_MapInventoryItem(5, 1, 0).cell == 6);
  assert(HdHud_MapInventoryItem(5, 2, 0).cell == 7);

  // Rods, medallions, lamp, hammer, shovel/flute, net, book
  assert(HdHud_MapInventoryItem(6, 1, 0).cell == 8);   // Fire Rod
  assert(HdHud_MapInventoryItem(7, 1, 0).cell == 9);   // Ice Rod
  assert(HdHud_MapInventoryItem(8, 1, 0).cell == 10);  // Bombos
  assert(HdHud_MapInventoryItem(9, 1, 0).cell == 11);  // Ether
  assert(HdHud_MapInventoryItem(10, 1, 0).cell == 12); // Quake
  assert(HdHud_MapInventoryItem(11, 1, 0).cell == 13); // Lamp
  assert(HdHud_MapInventoryItem(12, 1, 0).cell == 14); // Hammer
  r = HdHud_MapInventoryItem(13, 1, 0);
  assert(r.atlas == kHdAtlas_Status && r.cell == 44);  // Shovel
  r = HdHud_MapInventoryItem(13, 2, 0);
  assert(r.atlas == kHdAtlas_Items && r.cell == 15);   // Flute
  assert(HdHud_MapInventoryItem(14, 1, 0).cell == 16); // Bug Net
  assert(HdHud_MapInventoryItem(15, 1, 0).cell == 17); // Book

  // Bottles: 2=Empty(18), 3=Red(19), 4=Green(20), 5=Blue(21), 6=Fairy(status 45)
  assert(HdHud_MapInventoryItem(16, 1, 0).atlas == kHdAtlas_None);
  assert(HdHud_MapInventoryItem(16, 1, 2).cell == 18);
  assert(HdHud_MapInventoryItem(16, 1, 3).cell == 19);
  assert(HdHud_MapInventoryItem(16, 1, 4).cell == 20);
  assert(HdHud_MapInventoryItem(16, 1, 5).cell == 21);
  r = HdHud_MapInventoryItem(16, 1, 6);
  assert(r.atlas == kHdAtlas_Status && r.cell == 45);

  // Canes, Cape, Mirror
  assert(HdHud_MapInventoryItem(17, 1, 0).cell == 22);
  assert(HdHud_MapInventoryItem(18, 1, 0).cell == 23);
  assert(HdHud_MapInventoryItem(19, 1, 0).cell == 24);
  assert(HdHud_MapInventoryItem(20, 1, 0).cell == 25);

  // Equipment (Swords, Shields, Tunics)
  r = HdHud_MapSword(2);
  assert(r.atlas == kHdAtlas_Items && r.cell == 34);  // Master Sword
  r = HdHud_MapShield(3);
  assert(r.atlas == kHdAtlas_Items && r.cell == 35);  // Mirror Shield
  assert(HdHud_MapSword(0).atlas == kHdAtlas_None);
  assert(HdHud_MapShield(0).atlas == kHdAtlas_None);
  assert(HdHud_MapArmor(0).atlas == kHdAtlas_Status);
  assert(HdHud_MapArmor(1).cell == HdHud_MapArmor(0).cell + 1);
  assert(HdHud_MapArmor(2).cell == HdHud_MapArmor(0).cell + 2);
}

static void TestHeartBreakdown(void) {
  HdHudHeartState h[20];
  // 5 containers (capacity=40), 3.5 hearts (current=28)
  int n = HdHud_ComputeHearts(40, 28, h);
  assert(n == 5);
  assert(h[0] == kHdHeart_Full);
  assert(h[1] == kHdHeart_Full);
  assert(h[2] == kHdHeart_Full);
  assert(h[3] == kHdHeart_Half);
  assert(h[4] == kHdHeart_Empty);

  // 20 containers max, 0 health -> all empty
  n = HdHud_ComputeHearts(160, 0, h);
  assert(n == 20);
  for (int i = 0; i < 20; i++) assert(h[i] == kHdHeart_Empty);

  // Quarter-heart rounding matches ALTTP (current=1 -> 1 half heart)
  n = HdHud_ComputeHearts(24, 1, h);
  assert(n == 3);
  assert(h[0] == kHdHeart_Half);
  assert(h[1] == kHdHeart_Empty);
  assert(h[2] == kHdHeart_Empty);
}

static void TestHudProjectionWidescreenAnd43(void) {
  // 4:3 (256x224, hud_shift=0): full width maps to [-1, 1]
  HdHudRectF r43 = HdHud_ProjectHudRectToNdc(0.0f, 16.0f, 256.0f, 64.0f, 256, 224, 0, false);
  AssertNear(r43.x0, -1.0f, 1e-5f, "4:3 x0");
  AssertNear(r43.x1,  1.0f, 1e-5f, "4:3 x1");
  assert(r43.y0 > r43.y1);

  // Widescreen 16:9 (396x224, extraLeftRight=70, hud_shift=70):
  // Left block x=16 sits at output x=16 (same distance from left edge as in 4:3)
  HdHudRectF wl = HdHud_ProjectHudRectToNdc(16.0f, 16.0f, 32.0f, 32.0f, 396, 224, 70, false);
  AssertNear(wl.x0, (16.0f / 396.0f) * 2.0f - 1.0f, 1e-5f, "wide left x0");

  // Right block x=240 sits at output x = 396 - 16 = 380 (flush to right edge!)
  HdHudRectF wr = HdHud_ProjectHudRectToNdc(224.0f, 24.0f, 240.0f, 32.0f, 396, 224, 70, true);
  AssertNear(wr.x1, (380.0f / 396.0f) * 2.0f - 1.0f, 1e-5f, "wide right x1");
  AssertNear(wl.x0, -wr.x1, 1e-5f, "widescreen left/right margin symmetry");
}

static void TestSuppressionAndFallback(void) {
  HdHudFrameState fs;
  memset(&fs, 0, sizeof(fs));
  fs.main_mod = 9;
  fs.inidisp = 0x0f;
  fs.hud_shown = 1;
  fs.hud_shift = 70;
  fs.snes_w = 396;
  fs.snes_h = 224;
  HdHud_SyncFrame(&fs);

  bool sup_l = false, sup_r = false;
  // Above HUD -> no suppression
  assert(!HdHud_ShouldSuppressGameplayLine(15, &sup_l, &sup_r));
  // Lines 16..39 -> suppress both left & right
  assert(HdHud_ShouldSuppressGameplayLine(24, &sup_l, &sup_r));
  assert(sup_l && sup_r);
  // Lines 40..63 -> suppress left only (keep right for dungeon floor indicator)
  assert(HdHud_ShouldSuppressGameplayLine(48, &sup_l, &sup_r));
  assert(sup_l && !sup_r);
  // Below HUD -> no suppression
  assert(!HdHud_ShouldSuppressGameplayLine(64, &sup_l, &sup_r));

  // Force blank disables suppression
  fs.inidisp = 0x80;
  HdHud_SyncFrame(&fs);
  assert(!HdHud_ShouldSuppressGameplayLine(24, &sup_l, &sup_r));

  // Pause menu (hud_shown=0) disables gameplay HUD suppression
  fs.inidisp = 0x0f;
  fs.main_mod = 14;
  fs.sub_mod = 1;
  fs.hud_shown = 0;
  HdHud_SyncFrame(&fs);
  assert(!HdHud_ShouldSuppressGameplayLine(24, &sup_l, &sup_r));
}

static void TestSpotlight(void) {
  // Window of a circle around 128/100 with steps of two pixels, like the game's.
  uint16_t table[224];
  for (int r = 7; r < 126; r += 7) {
    for (int y = 0; y < 224; y++) {
      const int dy = y - 100;
      table[y] = 0xff;
      if (dy * dy >= r * r) continue;
      int p = 0;
      while ((p + 2) * (p + 2) + dy * dy <= r * r) p += 2;
      const int left = 128 - p, right = 128 + p;
      table[y] = (uint16_t)((left < 0 ? 0 : left) | (right > 255 ? 255 : right) << 8);
    }
    const float radius = HdHud_SpotlightRadius(table, 224, 128.5f, 100.5f);
    assert(radius > (float)r - 4.0f && radius <= (float)r + 1.0f);
  }
  for (int y = 0; y < 224; y++) table[y] = 0xff00;
  assert(HdHud_SpotlightRadius(table, 224, 128.5f, 100.5f) > 1000.0f);  // open
}

// The status display stays on the screen, with and without "fill screen".
static int g_moved;
static void CheckHud(const TestScreen *t) {
  for (int spread = 0; spread < 2; spread++) {
    HdHudFrameState fs;
    memset(&fs, 0, sizeof(fs));
    fs.main_mod = 9;
    fs.inidisp = 0x0f;
    fs.hud_shown = 1;
    fs.snes_w = t->snes_w;
    fs.snes_h = t->snes_h;
    fs.hud_shift = (uint8_t)(spread ? (t->snes_w - 256) / 2 : 0);
    fs.health_capacity = 160;
    fs.health_current = 160;
    fs.magic_power = 128;
    fs.cur_item = 1;
    fs.items[0] = 2;
    HdHud_SyncFrame(&fs);
    HdHudRectF b;
    assert(HdHud_GameplayBounds(&b));
    const MoonPearlViewport v = MoonPearlKeepVisible(t->view, t->w, t->h, b.x0, b.y0, b.x1, b.y1);
    assert(OnScreen(t, v, b.x0, b.y0, b.x1, b.y1));
    if (!SameView(v, t->view)) {
      assert(t->fill);  // nothing moves while the whole picture is visible
      g_moved++;
    }
  }
}

static void TestScreens(void) {
  assert(ForEachScreen(CheckHud) > 100);
  assert(g_moved > 0);
}

int main(void) {
  TestScreens();
  TestItemSlotMapping();
  TestHeartBreakdown();
  TestHudProjectionWidescreenAnd43();
  TestSuppressionAndFallback();
  TestSpotlight();
  printf("hd_hud_icons_test: ALL PASSED\n");
  return 0;
}
