// Screens for the tests of everything that lies on top of the picture. Each one is
// tried with "fill screen" off (whole picture, black bars) and on (cropped), with the
// format and the viewport that the game itself computes.
#ifndef SCREEN_TEST_UTIL_H
#define SCREEN_TEST_UTIL_H

#include "moonpearl_viewport.h"

#include <assert.h>
#include <stdio.h>

typedef struct TestScreen {
  int w, h;            // screen
  int snes_w, snes_h;  // picture of the game
  bool fill;
  MoonPearlViewport view;  // y from the bottom, like in OpenGL
} TestScreen;

static int ForEachScreen(void (*check)(const TestScreen *)) {
  static const int kScreens[][2] = {
    {2400, 1080}, {1280, 570}, {2340, 1080}, {2640, 1080}, {3200, 1440},  // phones, up to 22:9
    {1920, 1080}, {1280, 800}, {2160, 1440}, {1024, 768}, {2208, 1840},   // TV, tablets, foldable
    {1080, 1000}, {800, 1280}, {1080, 2400},                              // split screen, upright
  };
  static const int kFormats[] = {256, 358, 384, 398, 426, 448};
  int n = 0;
  for (unsigned s = 0; s < sizeof(kScreens) / sizeof(kScreens[0]); s++)
    for (int tall = 0; tall < 2; tall++)
      for (int k = -1; k < 6; k++) {
        TestScreen t = {.w = kScreens[s][0], .h = kScreens[s][1], .snes_h = tall ? 240 : 224};
        // Fill always takes the format of the screen; without it the player chooses.
        t.fill = k < 0;
        t.snes_w = t.fill ? MoonPearlGameWidthForDrawable(t.w, t.h, t.snes_h, 448) : kFormats[k];
        t.view = MoonPearlCalculateViewport(t.w, t.h, t.snes_w, t.snes_h, t.fill ? kMoonPearlScaleFill : kMoonPearlScaleFit);
        t.view.y = t.h - t.view.y - t.view.height;
        assert(t.view.width > 0 && t.view.height > 0);
        check(&t);
        n++;
      }
  return n;
}

// An area in normalized device coordinates lies on the screen, up to rounding.
static bool OnScreen(const TestScreen *t, MoonPearlViewport v, float left, float top, float right, float bottom) {
  const float x0 = (float)v.x + (left + 1.0f) * 0.5f * (float)v.width;
  const float x1 = (float)v.x + (right + 1.0f) * 0.5f * (float)v.width;
  const float y0 = (float)v.y + (bottom + 1.0f) * 0.5f * (float)v.height;
  const float y1 = (float)v.y + (top + 1.0f) * 0.5f * (float)v.height;
  const bool ok = x0 >= -1.6f && y0 >= -1.6f && x1 <= (float)t->w + 1.6f && y1 <= (float)t->h + 1.6f && x1 > x0 && y1 > y0;
  if (!ok)
    fprintf(stderr, "%dx%d, picture %dx%d, fill %d: %.1f..%.1f x %.1f..%.1f\n",
            t->w, t->h, t->snes_w, t->snes_h, t->fill, x0, x1, y0, y1);
  return ok;
}

static inline bool SameView(MoonPearlViewport a, MoonPearlViewport b) {
  return a.x == b.x && a.y == b.y && a.width == b.width && a.height == b.height;
}

#endif
