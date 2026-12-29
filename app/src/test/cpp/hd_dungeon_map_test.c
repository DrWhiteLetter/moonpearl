// Host tests for hd_dungeon_map.c: names, fading, choice of the floor, and a layout in
// which nothing leaves its panel or the screen, for all palaces and states.
//
// Compile & run:
//   cc -std=c11 -Wall -Wextra -Werror -DHD_HUD_NO_GL -Iapp/src/main/cpp -isystem external/zelda3 \
//     app/src/main/cpp/hd_dungeon_map.c app/src/main/cpp/hd_menu.c app/src/main/cpp/hd_hud_icons.c app/src/main/cpp/moonpearl_viewport.c \
//     app/src/test/cpp/hd_dungeon_map_test.c -lm -o /tmp/hd_dungeon_map_test && /tmp/hd_dungeon_map_test

#include "hd_dungeon_map.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "screen_test_util.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#include "third_party/stb/stb_image.h"
#pragma GCC diagnostic pop

// Basements and storeys of the palaces, as in the game.
static const uint8_t kFloors[kHdMapPalaces][2] = {
  {1, 2}, {3, 2}, {0, 2}, {1, 2}, {0, 7}, {2, 1}, {1, 1}, {2, 1}, {2, 0}, {7, 1}, {0, 6}, {2, 1}, {3, 1}, {1, 7},
};

static HdHudFrameState Frame(int state, int light) {
  HdHudFrameState f;
  memset(&f, 0, sizeof(f));
  f.main_mod = 14;
  f.sub_mod = 3;
  f.ow_map_state = (uint8_t)state;
  f.inidisp = (uint8_t)light;
  f.snes_w = 394;
  f.snes_h = 224;
  return f;
}

static void TestNames(void) {
  char t[16];
  for (int p = 0; p < kHdMapPalaces; p++)
    for (int german = 0; german < 2; german++) {
      const char *name = HdMap_PalaceName(p, german);
      assert(*name);
      while (*name) assert(HdMenu_NextCell(&name) >= 0);
    }
  assert(!strcmp(HdMap_PalaceName(2, true), "Ost-Palast"));
  assert(!strcmp(HdMap_PalaceName(14, true), ""));
  HdMap_FloorName(0, true, t);
  assert(!strcmp(t, "1. Stock"));
  HdMap_FloorName(-2, true, t);
  assert(!strcmp(t, "2. Keller"));
  HdMap_FloorName(6, false, t);
  assert(!strcmp(t, "7F"));
  HdMap_FloorName(-1, false, t);
  assert(!strcmp(t, "B1"));
}

// From the first to the last frame the way it runs in the game: the picture behind the
// map comes, stays and goes without a jump, and the map is never there without it.
static void TestFade(void) {
  static const struct { int state, from, to; } kRun[] = {
    {0, 14, 0}, {1, 128, 128}, {2, 1, 15}, {3, 15, 15}, {5, 14, 0}, {6, 128, 128}, {7, 0, 0}, {8, 1, 14},
  };
  float back = 0.0f, map = 0.0f;
  for (unsigned i = 0; i < sizeof(kRun) / sizeof(kRun[0]); i++) {
    const int step = kRun[i].to >= kRun[i].from ? 1 : -1;
    for (int light = kRun[i].from;; light += step) {
      const HdHudFrameState f = Frame(kRun[i].state, light);
      float b, m;
      assert(HdMap_IsActive(&f));
      HdMap_Fade(&f, &b, &m);
      assert(fabsf(b - back) < 0.09f && fabsf(m - map) < 0.16f && (m == 0.0f || b == 1.0f));
      back = b;
      map = m;
      if (light == kRun[i].to) break;
    }
    if (kRun[i].state == 3) assert(map == 1.0f && back == 1.0f);
  }
  assert(map == 0.0f && back < 0.09f);
  HdHudFrameState f = Frame(3, 15);
  f.sub_mod = 7;  // the map of the world
  assert(!HdMap_IsActive(&f));
}

static void TestView(void) {
  static HdDungeonMap m;
  HdMapView v = {0};
  memset(&m, 0, sizeof(m));
  m.basements = 1;
  m.floors = 4;
  m.link_floor = 2;
  m.up = 1;  // still held from before
  HdMap_MoveView(&m, &v);
  assert(v.floor == 2 && v.at == 2.0f);
  m.up = 0;
  HdMap_MoveView(&m, &v);
  m.up = 1;
  HdMap_MoveView(&m, &v);
  assert(v.floor == 3);
  for (int i = 0; i < 60; i++) HdMap_MoveView(&m, &v);
  assert(v.floor == 3 && v.at == 3.0f);
  m.up = 0;
  m.down = 1;
  HdMap_MoveView(&m, &v);
  assert(v.floor == 2);
  for (int i = 0; i < 15; i++) HdMap_MoveView(&m, &v);
  assert(v.floor == 2);  // a tap is one floor
  for (int i = 0; i < 90; i++) HdMap_MoveView(&m, &v);
  assert(v.floor == 0 && v.at == 0.0f);
}

static void CheckLayout(const HdHudFrameState *f, const HdDungeonMap *m, const HdMapView *v) {
  static HdMenuList l[2];
  HdMap_Build(f, m, v, &l[0], &l[1]);
  assert(!l[0].overflow && !l[1].overflow);
  const HdMenuShape *panels[8];
  int n = 0;
  for (int i = 0; i < l[0].num_shapes; i++)
    if (l[0].shapes[i].frost > 0.0f) panels[n++] = &l[0].shapes[i];
  assert(n == 3);
  const HdMapPlan plan = HdMap_PlanArea();
  assert(plan.x0 > panels[2]->x0 + 3 && plan.x1 < panels[2]->x1 - 3 && plan.y0 > panels[2]->y0 + 3 && plan.y1 < panels[2]->y1 - 3);
  for (int i = 0; i < n; i++) {
    assert(panels[i]->x0 >= 0.0f && panels[i]->x1 <= 256.0f && panels[i]->y0 >= 0.0f && panels[i]->y1 <= (float)kHdMenuBottom);
    for (int j = 0; j < i; j++)
      assert(panels[i]->x0 >= panels[j]->x1 || panels[j]->x0 >= panels[i]->x1 ||
             panels[i]->y0 >= panels[j]->y1 || panels[j]->y0 >= panels[i]->y1);
  }
  const bool still = v->at == (float)v->floor;
  for (int k = 0; k < 2; k++) {
    const int ns = l[k].num_shapes, ni = l[k].num_icons, ng = l[k].num_glyphs;
    float last_x1 = -1.0f, last_y0 = -1.0f;
    for (int i = 0; i < ns + ni + ng; i++) {
      float x0, y0, x1, y1;
      if (i < ns) {
        const HdMenuShape *s = &l[k].shapes[i];
        if (s->frost > 0.0f) continue;
        x0 = s->x0, y0 = s->y0, x1 = s->x1, y1 = s->y1;
      } else if (i < ns + ni) {
        const HdMenuIcon *s = &l[k].icons[i - ns];
        x0 = s->x0, y0 = s->y0, x1 = s->x1, y1 = s->y1;
      } else {
        const HdMenuGlyph *g = &l[k].glyphs[i - ns - ni];
        const float w = g->x1 - g->x0, h = g->y1 - g->y0;
        x0 = g->x0 + w * 0.2f, x1 = g->x1 - w * 0.2f, y0 = g->y0 + h * 0.22f, y1 = g->y1 - h * 0.12f;
        // Texts next to each other do not touch: letters of one line only go on.
        if (fabsf(g->y0 - last_y0) < 0.01f) assert(x1 > last_x1);
        last_y0 = g->y0;
        last_x1 = x1;
        for (int q = 0; q < ni; q++) {
          const HdMenuIcon *s = &l[k].icons[q];
          if (k == 0) assert(x1 <= s->x0 + 1.0f || x0 >= s->x1 - 1.0f || y1 <= s->y0 + 1.0f || y0 >= s->y1 - 1.0f);
        }
      }
      bool inside = false;
      const float slack = k == 1 && !still ? 14.0f : 0.0f;  // the plan glides
      for (int q = 0; q < n && !inside; q++)
        inside = x0 >= panels[q]->x0 && x1 <= panels[q]->x1 && y0 >= panels[q]->y0 - slack && y1 <= panels[q]->y1 + slack;
      if (!inside) {
        fprintf(stderr, "list %d thing %d at %.1f %.1f %.1f %.1f, palace %d\n", k, i,
                (double)x0, (double)y0, (double)x1, (double)y1, m->palace);
        abort();
      }
    }
  }
}

static void TestLayout(void) {
  static HdDungeonMap m;
  srand(1);
  for (int round = 0; round < 6000; round++) {
    HdHudFrameState f = Frame(3, 15);
    f.tick = (uint32_t)rand();
    memset(&m, 0, sizeof(m));
    m.palace = (uint8_t)(round % kHdMapPalaces);
    m.level = (uint8_t)(rand() % 9);
    m.basements = kFloors[m.palace][0];
    m.floors = (uint8_t)(m.basements + kFloors[m.palace][1]);
    m.german = rand() & 1;
    m.has_map = rand() & 1;
    m.has_compass = rand() & 1;
    m.has_big_key = rand() & 1;
    m.link_shown = rand() % 8 != 0;
    m.boss_shown = rand() & 1;
    m.link_floor = (uint8_t)(rand() % m.floors);
    m.boss_floor = (uint8_t)(rand() % m.floors);
    m.link_x = (float)(rand() % 81);
    m.link_y = (float)(rand() % 81);
    m.boss_x = (float)(rand() % 5 * 16 + 4 + rand() % 2 * 8);
    m.boss_y = (float)(rand() % 5 * 16 + 4 + rand() % 2 * 8);
    HdMapView v = {.floor = rand() % m.floors, .open = true};
    v.at = rand() & 1 ? (float)v.floor : (float)(rand() % (m.floors * 16 - 15)) / 16.0f;
    for (int i = 0; i < m.floors; i++)
      if (rand() & 3) {
        m.fields[i][rand() % 80][rand() % 80] = kHdMapField_Room;
        if (rand() & 1) {
          const int x = rand() % 5 * 16 + 5, y = rand() % 5 * 16 + 5;
          for (int k = 0; k < 8; k++) m.fields[i][y + k / 4][x + k % 4] = kHdMapField_Treasure;
        }
      }
    CheckLayout(&f, &m, &v);
  }
}

static void CheckScreen(const TestScreen *t) {
  const float w = (float)t->snes_w, h = (float)t->snes_h;
  const HdMenuFit fit = HdMenu_Fit(t->snes_w, t->snes_h, t->w, t->h, t->view.x, t->view.y, t->view.width, t->view.height);
  const HdMapPlan p = HdMap_PlanArea();
  assert(OnScreen(t, t->view, (fit.x + p.x0 * fit.scale) / w * 2.0f - 1.0f, 1.0f - (fit.y + p.y0 * fit.scale) / h * 2.0f,
                  (fit.x + p.x1 * fit.scale) / w * 2.0f - 1.0f, 1.0f - (fit.y + p.y1 * fit.scale) / h * 2.0f));
  // The dark picture behind the map covers the whole picture of the game.
  const float far = 4.0f * (w + h) * fit.scale;
  assert(fit.x - far < 0.0f && fit.y - far < 0.0f && fit.x + far > w && fit.y + far > h);
}

int main(void) {
  int w = 0, h = 0, ch = 0;
  unsigned char *font = stbi_load("app/src/main/assets/hd-hud/dialogue_font_hd.png", &w, &h, &ch, 4);
  assert(font);
  HdMenu_MeasureFont(font, w, h);
  stbi_image_free(font);
  TestNames();
  TestFade();
  TestView();
  TestLayout();
  assert(ForEachScreen(CheckScreen) > 100);
  puts("hd_dungeon_map_test: ok");
  return 0;
}
