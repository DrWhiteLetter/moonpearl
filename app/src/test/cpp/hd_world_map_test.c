// Host tests for hd_world_map.c: names at the areas they belong to, fading, the way of the
// view, and markers that stay on the ground they mark in every view.
//
// Compile & run:
//   cc -std=c11 -Wall -Wextra -Werror -DHD_HUD_NO_GL -Iapp/src/main/cpp -isystem external/zelda3 \
//     app/src/main/cpp/hd_world_map.c app/src/main/cpp/hd_dungeon_map.c app/src/main/cpp/hd_menu.c app/src/main/cpp/hd_hud_icons.c \
//     app/src/main/cpp/moonpearl_viewport.c app/src/test/cpp/hd_world_map_test.c -lm -o /tmp/hd_world_map_test && /tmp/hd_world_map_test

#include "hd_world_map.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#include "third_party/stb/stb_image.h"

static HdHudFrameState Frame(int sub, int state, int inidisp) {
  HdHudFrameState f;
  memset(&f, 0, sizeof(f));
  f.main_mod = 14;
  f.sub_mod = (uint8_t)sub;
  f.ow_map_state = (uint8_t)state;
  f.inidisp = (uint8_t)inidisp;
  f.snes_w = 400;
  f.snes_h = 224;
  return f;
}

static HdWorldMap World(int dark, int german) {
  HdWorldMap w;
  memset(&w, 0, sizeof(w));
  w.dark = (uint8_t)dark;
  w.german = (uint8_t)german;
  w.near = 1;
  w.link_x = 2236;
  w.link_y = 2830;
  return w;
}

static void TestPlaces(void) {
  int n;
  const HdWorldPlace *p = HdWorld_Places(&n);
  assert(n > 10);
  for (int i = 0; i < n; i++) {
    // The name lies in its area or right beside it, never farther.
    const int ax = (p[i].area & 7) * 512, ay = (p[i].area >> 3 & 7) * 512;
    assert(p[i].x >= ax && p[i].x < ax + 1024 && p[i].y >= ay && p[i].y < ay + 1024);
    assert((p[i].area >= 0x40) == (p[i].dark != 0));
    assert(p[i].de[0] && p[i].en[0]);
  }
}

static void TestFade(void) {
  float back, panels, light;
  assert(HdWorld_IsActive(&(HdHudFrameState){.main_mod = 14, .sub_mod = 7, .ow_map_state = 5}));
  assert(HdWorld_IsActive(&(HdHudFrameState){.main_mod = 14, .sub_mod = 10, .ow_map_state = 5}));
  assert(!HdWorld_IsActive(&(HdHudFrameState){.main_mod = 14, .sub_mod = 3, .ow_map_state = 3}));
  assert(!HdWorld_IsActive(&(HdHudFrameState){.main_mod = 14, .sub_mod = 10, .ow_map_state = 7}));
  assert(!HdWorld_IsActive(&(HdHudFrameState){.main_mod = 9, .sub_mod = 7}));
  for (int sub = 7; sub <= 10; sub += 3) {
    HdHudFrameState f = Frame(sub, 0, 15);
    HdWorld_Fade(&f, &back, &panels, &light);
    assert(back == 0.0f && panels == 0.0f && light == 1.0f);
    f = Frame(sub, 2, 0x80);
    HdWorld_Fade(&f, &back, &panels, &light);
    assert(back == 1.0f && panels == 0.0f);
    f = Frame(sub, 5, 15);
    HdWorld_Fade(&f, &back, &panels, &light);
    assert(back == 1.0f && panels == 1.0f && light == 1.0f);
    f = Frame(sub, 6, 0);
    HdWorld_Fade(&f, &back, &panels, &light);
    assert(panels == 0.0f && light == 0.0f);
  }
}

static void TestView(void) {
  HdWorldMap w = World(0, 1);
  HdWorldView v;
  memset(&v, 0, sizeof(v));
  HdWorld_MoveView(&w, &v);
  assert(v.near == 1.0f && v.x == 2236.0f && v.y == 2830.0f);
  // The window never leaves the world, wherever it goes and while it grows.
  srand(3);
  for (int i = 0; i < 6000; i++) {
    if (i % 50 == 0) {
      w.up = rand() & 1, w.down = rand() & 1, w.left = rand() & 1, w.right = rand() & 1;
      if (rand() % 4 == 0) w.near ^= 1;
      if (rand() % 9 == 0) w.link_x = (uint16_t)(rand() & 4095), w.link_y = (uint16_t)(rand() & 4095);
    }
    HdWorld_MoveView(&w, &v);
    const HdWorldPlan p = HdWorld_Plan(&v);
    const float span = (p.x1 - p.x0) / p.scale;
    assert(p.wx > -0.6f && p.wy > -0.6f && p.wx + span < 4096.6f && p.wy + span < 4096.6f);
    assert(fabsf((p.x1 - p.x0) - (p.y1 - p.y0)) < 0.001f);
  }
  memset(&v, 0, sizeof(v));
  w = World(0, 1);
  w.near = 0;
  HdWorld_MoveView(&w, &v);
  const HdWorldPlan p = HdWorld_Plan(&v);
  assert(fabsf(p.wx) < 0.5f && fabsf(p.wy) < 0.5f && fabsf((p.x1 - p.x0) / p.scale - 4096.0f) < 0.5f);
}

static bool HasDotAt(const HdMenuList *l, float x, float y) {
  for (int i = 0; i < l->num_shapes; i++) {
    const HdMenuShape *s = &l->shapes[i];
    if (fabsf((s->x0 + s->x1) * 0.5f - x) < 0.01f && fabsf((s->y0 + s->y1) * 0.5f - y) < 0.01f) return true;
  }
  return false;
}

static void TestLayout(void) {
  static HdMenuList below, above;
  int marks = 0;
  for (int k = 0; k < 4000; k++) {
    HdWorldMap w = World(k & 1, k >> 1 & 1);
    w.bird = !w.dark && k % 5 == 0;
    w.near = !w.bird && k % 3 != 0;
    w.link_x = (uint16_t)(rand() & 4095);
    w.link_y = (uint16_t)(rand() & 4095);
    w.portal_shown = k % 7 == 0;
    w.portal_x = (uint16_t)(rand() & 4095);
    w.portal_y = (uint16_t)(rand() & 4095);
    w.num_goals = w.bird ? 0 : (uint8_t)(k % 8);
    for (int i = 0; i < w.num_goals; i++)
      w.goals[i] = (HdWorldGoal){(uint16_t)(rand() & 4095), (uint16_t)(rand() & 4095), 0, 0, (uint8_t)(rand() % 7), (uint8_t)(rand() % 8)};
    for (int i = 0; i < 8; i++) w.bird_x[i] = (uint16_t)(rand() & 4095), w.bird_y[i] = (uint16_t)(rand() & 4095);
    w.bird_choice = (uint8_t)(rand() & 7);
    HdWorldView v;
    memset(&v, 0, sizeof(v));
    HdWorld_MoveView(&w, &v);
    if (k % 4 == 0) v.near = (float)(rand() % 101) / 100.0f;  // on the way between the views
    const HdHudFrameState f = Frame(w.bird ? 10 : 7, 5, 15);
    HdWorld_Build(&f, &w, &v, &below, &above);
    assert(!below.overflow && !above.overflow);
    const HdWorldPlan p = HdWorld_Plan(&v);
    // Marker and ground use the same way from the world to the screen.
    const float x = p.x0 + ((float)w.link_x - p.wx) * p.scale, y = p.y0 + ((float)w.link_y - p.wy) * p.scale;
    const bool inside = x >= p.x0 && x <= p.x1 && y >= p.y0 && y <= p.y1;
    assert(HasDotAt(&above, x, y) == inside);
    marks += inside;
    for (int i = 0; i < w.num_goals; i++) {
      const float gx = p.x0 + ((float)w.goals[i].x - p.wx) * p.scale, gy = p.y0 + ((float)w.goals[i].y - p.wy) * p.scale;
      if (gx >= p.x0 && gx <= p.x1 && gy >= p.y0 && gy <= p.y1) assert(HasDotAt(&above, gx, gy));
    }
    for (int i = 0; i < below.num_glyphs; i++) {
      const HdMenuGlyph *g = &below.glyphs[i];
      assert(g->x0 >= 3.0f && (g->x0 + g->x1) * 0.5f < 65.0f && g->y0 >= 2.0f && g->y1 <= 194.0f);
    }
    for (int i = 0; i < above.num_glyphs; i++) {
      const HdMenuGlyph *g = &above.glyphs[i];
      const float cx = (g->x0 + g->x1) * 0.5f, cy = (g->y0 + g->y1) * 0.5f;
      assert(cx > p.x0 - 10.0f && cx < p.x1 + 10.0f && cy > p.y0 - 8.0f && cy < p.y1 + 8.0f);
    }
  }
  assert(marks > 1000);
}

int main(void) {
  int w, h;
  uint8_t *font = stbi_load("app/src/main/assets/hd-hud/dialogue_font_hd.png", &w, &h, NULL, 4);
  assert(font);
  HdMenu_MeasureFont(font, w, h);
  free(font);
  TestPlaces();
  TestFade();
  TestView();
  TestLayout();
  printf("hd_world_map_test: OK\n");
  return 0;
}
