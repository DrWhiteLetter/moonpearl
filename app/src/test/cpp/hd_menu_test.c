// Host tests for hd_menu.c: names, the letters of the font, the opening of the menu,
// and a layout in which nothing leaves its panel, for every state of the game.
//
// Compile & run:
//   cc -std=c11 -Wall -Wextra -Werror -DHD_HUD_NO_GL -Iapp/src/main/cpp -isystem external/zelda3 \
//     app/src/main/cpp/hd_menu.c app/src/main/cpp/hd_hud_icons.c app/src/test/cpp/hd_menu_test.c -lm -o /tmp/hd_menu_test && /tmp/hd_menu_test

#include "hd_menu.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#include "third_party/stb/stb_image.h"
#pragma GCC diagnostic pop

static HdHudFrameState Open(void) {
  HdHudFrameState f;
  memset(&f, 0, sizeof(f));
  f.main_mod = 14;
  f.sub_mod = 1;
  f.ow_map_state = 4;
  f.inidisp = 15;
  f.snes_w = 394;
  f.snes_h = 224;
  f.bg3_vofs = (uint16_t)-232;
  f.german = 1;
  return f;
}

static void TestFont(void) {
  const char *t = "A\xc3\xa4\xc3\x9fz9 -\xc3\x9c";
  const int cells[8] = {0, 111, 96, 51, 61, 89, 64, 110};
  for (int i = 0; i < 8; i++) assert(HdMenu_NextCell(&t) == cells[i]);
  assert(*t == 0);
  t = "\xe2";
  assert(HdMenu_NextCell(&t) == -1);
  assert(HdMenu_TextWidth("i", 12.0f) < HdMenu_TextWidth("W", 12.0f));
  assert(HdMenu_TextWidth("", 12.0f) == 0.0f);
}

static void TestNames(void) {
  HdHudFrameState f = Open();
  assert(!strcmp(HdMenu_ItemName(&f, 4, true), "Bomben"));
  assert(!strcmp(HdMenu_ItemName(&f, 4, false), "Bombs"));
  f.items[0] = 3;
  assert(!strcmp(HdMenu_ItemName(&f, 1, true), "Bogen"));
  f.items[0] = 2;
  assert(!strcmp(HdMenu_ItemName(&f, 1, true), "Pfeil und |Bogen"));
  f.items[12] = 1;
  assert(!strcmp(HdMenu_ItemName(&f, 13, true), "Schaufel"));
  f.items[12] = 3;
  assert(!strcmp(HdMenu_ItemName(&f, 13, true), "Fl\xc3\xb6te"));
  f.bottles[1] = 5;
  f.bottle_idx = 2;
  assert(!strcmp(HdMenu_ItemName(&f, 16, true), "Superelixier"));
  // Every name can be written with the font.
  for (int german = 0; german < 2; german++)
    for (int item = 0; item <= 20; item++)
      for (int v = 0; v < 5; v++) {
        if (item) f.items[item - 1] = (uint8_t)v;
        for (const char *n = HdMenu_ItemName(&f, item, german); *n;) {
          if (*n == '|') n++;
          else assert(HdMenu_NextCell(&n) >= 0);
        }
      }
}

static void TestOpening(void) {
  HdHudFrameState f = Open();
  float last = -1.0f;
  for (int v = 0; v <= 232; v += 8) {
    f.bg3_vofs = (uint16_t)-v;
    const float t = HdMenu_OpenAmount(&f);
    assert(t > last && t <= 1.0f);
    last = t;
  }
  assert(last == 1.0f);
  f.bg3_vofs = 0;
  assert(HdMenu_OpenAmount(&f) == 0.0f);
}

static void TestSlots(void) {
  HdHudFrameState f = Open();
  assert(HdMenu_ItemSlot(&f, 0) == -1 && HdMenu_ItemSlot(&f, 21) == -1);
  assert(HdMenu_ItemSlot(&f, 7) == 6);
  for (int i = 0; i < 20; i++) f.inv_order[i] = (uint8_t)(20 - i);
  assert(HdMenu_ItemSlot(&f, 20) == 0 && HdMenu_ItemSlot(&f, 1) == 19);
}

static void TestBottleList(void) {
  HdHudFrameState f = Open();
  float p, b;
  HdMenu_RightPanels(&f, &p, &b);
  assert(p == 1.0f && b == 0.0f);
  // Never both at once, and no jump from one step to the next.
  f.cur_item = 16;
  float last_p = 1.0f, last_b = 0.0f;
  static const struct { int state, from, to; } kSteps[] = {{8, 0, 19}, {9, 17, 0}, {10, 0, 0}, {11, 0, 19}, {12, 19, 19}};
  for (int i = 0; i < 5; i++) {
    const int step = kSteps[i].to < kSteps[i].from ? -1 : 1;
    for (int row = kSteps[i].from;; row += step) {
      f.ow_map_state = (uint8_t)kSteps[i].state;
      f.bottle_row = (uint8_t)row;
      HdMenu_RightPanels(&f, &p, &b);
      assert(p == 0.0f || b == 0.0f);
      assert(fabsf(p - last_p) < 0.22f && fabsf(b - last_b) < 0.22f);
      last_p = p;
      last_b = b;
      if (row == kSteps[i].to) break;
    }
  }
  assert(p == 1.0f);
  // Opened and closed with a bottle in the hand.
  for (int state = 2; state <= 6; state++) {
    if (state == 4) continue;
    f.ow_map_state = (uint8_t)state;
    HdMenu_RightPanels(&f, &p, &b);
    assert(p == 0.0f && b == 1.0f);
  }
}

// Shapes with frost are the panels. Icons and letters have to stay inside one of them.
static void CheckLayout(const HdHudFrameState *f) {
  static HdMenuList l;
  HdMenuCursor c = {0};
  HdMenu_MoveCursor(f, &c);
  HdMenu_Build(f, &c, &l);
  assert(!l.overflow && l.num_shapes > 4);
  const HdMenuShape *panels[8];
  int n = 0;
  for (int i = 0; i < l.num_shapes; i++)
    if (l.shapes[i].frost > 0.0f) {
      const HdMenuShape *p = panels[n++] = &l.shapes[i];
      assert(p->x0 >= 0.0f && p->x1 <= 256.0f && p->y0 >= 0.0f && p->y1 <= (float)kHdMenuBottom);
    }
  for (int i = 0; i < n; i++)
    for (int j = 0; j < i; j++)
      assert(panels[i]->x0 >= panels[j]->x1 || panels[j]->x0 >= panels[i]->x1 ||
             panels[i]->y0 >= panels[j]->y1 || panels[j]->y0 >= panels[i]->y1);
  for (int i = 0; i < l.num_icons + l.num_glyphs; i++) {
    // The letters fill about half of the width of their cell.
    const bool icon = i < l.num_icons;
    const HdMenuGlyph *g = &l.glyphs[icon ? 0 : i - l.num_icons];
    const float x0 = icon ? l.icons[i].x0 : g->x0 + (g->x1 - g->x0) * 0.2f;
    const float x1 = icon ? l.icons[i].x1 : g->x1 - (g->x1 - g->x0) * 0.2f;
    const float y0 = icon ? l.icons[i].y0 : g->y0 + (g->y1 - g->y0) * 0.22f;
    const float y1 = icon ? l.icons[i].y1 : g->y1 - (g->y1 - g->y0) * 0.12f;
    bool inside = false;
    for (int k = 0; k < n && !inside; k++)
      inside = x0 >= panels[k]->x0 + 1.0f && x1 <= panels[k]->x1 - 1.0f && y0 >= panels[k]->y0 && y1 <= panels[k]->y1;
    if (!inside) {
      fprintf(stderr, "%s %d at %.1f %.1f %.1f %.1f, item %d state %d\n", icon ? "icon" : "letter", i,
              (double)x0, (double)y0, (double)x1, (double)y1, f->cur_item, f->ow_map_state);
      abort();
    }
  }
}

static void TestLayout(void) {
  HdHudFrameState f = Open();
  CheckLayout(&f);  // nothing found yet
  srand(1);
  for (int round = 0; round < 20000; round++) {
    f.german = round & 1;
    f.ow_map_state = (uint8_t)(rand() % 2 ? 4 : 10);
    f.progress_ind = (uint8_t)(rand() % 4);
    f.pendants = (uint8_t)(rand() & 7);
    f.crystals = (uint8_t)(rand() & 127);
    for (int i = 0; i < 20; i++) f.items[i] = (uint8_t)(rand() % 3);
    f.items[0] = (uint8_t)(rand() % 5);
    f.items[12] = (uint8_t)(rand() % 4);
    f.bombs = f.items[3] = (uint8_t)(rand() % 51);
    f.arrows = (uint8_t)(rand() % 71);
    for (int i = 0; i < 4; i++) f.bottles[i] = (uint8_t)(rand() % 9);
    f.bottle_idx = (uint8_t)(rand() % 5);
    f.cur_item = (uint8_t)(rand() % 21);
    f.btn_index = (uint8_t)(rand() % 4);
    for (int i = 0; i < 3; i++) f.btn_items[i] = (uint8_t)(rand() % 21);
    f.gloves = (uint8_t)(rand() % 3);
    f.boots = rand() & 1;
    f.flippers = rand() & 1;
    f.moon_pearl = rand() & 1;
    f.sword = (uint8_t)(rand() % 6 == 5 ? 0xff : rand() % 5);
    f.shield = (uint8_t)(rand() % 4);
    f.armor = (uint8_t)(rand() % 3);
    f.ability_flags = (uint8_t)rand();
    f.heart_pieces = (uint8_t)(rand() & 3);
    f.in_palace = rand() & 1;
    f.dungeon_map = f.compass = 1;
    f.big_key = rand() & 1;
    f.palace_treasure = rand() & 1;
    CheckLayout(&f);
  }
}

static void TestHiding(void) {
  HdHudFrameState f = Open();
  f.ow_map_state = 1;
  HdHud_SyncFrame(&f);
  assert(!HdHud_ShouldHideMenuLayer());
  for (int state = 2; state <= 12; state++) {
    f.ow_map_state = (uint8_t)state;
    HdHud_SyncFrame(&f);
    assert(HdHud_ShouldHideMenuLayer());
  }
  f.sub_mod = 2;  // a text, not the item menu
  HdHud_SyncFrame(&f);
  assert(!HdHud_ShouldHideMenuLayer());
  f.sub_mod = 1;
  f.inidisp = 0x80;
  HdHud_SyncFrame(&f);
  assert(!HdHud_ShouldHideMenuLayer());
}

// The whole menu stays on the screen, whatever part of the picture is cropped.
static void TestFit(void) {
  static const int kScreens[][2] = {{1280, 570}, {2400, 1080}, {1920, 1080}, {1280, 800}, {1024, 768}, {800, 1280}, {2640, 1080}};
  static const int kWidths[] = {256, 342, 394, 448};
  for (int s = 0; s < 7; s++)
    for (int k = 0; k < 4; k++)
      for (int tall = 0; tall < 2; tall++)
        for (int cover = 0; cover < 2; cover++) {
          const int sw = kScreens[s][0], sh = kScreens[s][1], w = kWidths[k], h = tall ? 240 : 224;
          int vw = sw, vh = sh;
          if ((sw * h < sh * w) != (cover != 0)) vh = sw * h / w; else vw = sh * w / h;
          const int x = (sw - vw) / 2, y = (sh - vh) / 2;
          const HdMenuFit fit = HdMenu_Fit(w, h, sw, sh, x, y, vw, vh);
          assert(fit.scale > 0.0f && fit.scale <= 1.0f);
          const float px = (float)vw / (float)w, py = (float)vh / (float)h;
          const float left = (float)x + fit.x * px, right = left + 256.0f * fit.scale * px;
          const float top = (float)(sh - y - vh) + fit.y * py, bottom = top + 224.0f * fit.scale * py;
          assert(left >= -1.5f && right <= (float)sw + 1.5f && top >= -1.5f && bottom <= (float)sh + 1.5f);
          if (!cover) assert(fit.scale > 0.999f && fabsf(fit.y - (float)(h - 224) * 0.5f) < 0.01f);
        }
}

int main(void) {
  int w = 0, h = 0, ch = 0;
  unsigned char *font = stbi_load("app/src/main/assets/hd-hud/dialogue_font_hd.png", &w, &h, &ch, 4);
  assert(font);
  HdMenu_MeasureFont(font, w, h);
  stbi_image_free(font);
  TestFont();
  TestNames();
  TestOpening();
  TestSlots();
  TestBottleList();
  TestLayout();
  TestFit();
  TestHiding();
  puts("hd_menu_test: ok");
  return 0;
}
