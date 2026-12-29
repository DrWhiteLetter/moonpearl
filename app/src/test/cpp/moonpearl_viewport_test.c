// Host unit tests for moonpearl_viewport.c.
//
// Compile & run:
//   cc -std=c11 -Wall -Wextra -Werror -Iapp/src/main/cpp \
//     app/src/main/cpp/moonpearl_viewport.c app/src/test/cpp/moonpearl_viewport_test.c -lm -o /tmp/moonpearl_viewport_test && /tmp/moonpearl_viewport_test

#include "moonpearl_viewport.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
  const struct {
    const char *name;
    int drawable_width, drawable_height;
    int game_width, game_height;
    MoonPearlScaleMode mode;
    MoonPearlViewport expected;
  } cases[] = {
    {"fit ultra-wide drawable", 2401, 1080, 448, 224, kMoonPearlScaleFit, {120, 0, 2160, 1080}},
    {"fit fractional height", 1001, 701, 448, 224, kMoonPearlScaleFit, {0, 100, 1001, 500}},
    {"fit fractional width", 1001, 403, 256, 224, kMoonPearlScaleFit, {270, 0, 460, 403}},
    {"fit narrow drawable", 1, 10, 448, 224, kMoonPearlScaleFit, {0, 4, 1, 1}},
    {"integer scale limited by height", 1001, 701, 256, 224, kMoonPearlScaleInteger, {116, 14, 768, 672}},
    {"integer scale limited by width", 1001, 701, 448, 224, kMoonPearlScaleInteger, {52, 126, 896, 448}},
    {"integer exact 1x", 256, 224, 256, 224, kMoonPearlScaleInteger, {0, 0, 256, 224}},
    {"integer fallback when width is too small", 220, 481, 256, 224, kMoonPearlScaleInteger, {0, 144, 220, 192}},
    {"integer fallback when height is too small", 625, 209, 448, 224, kMoonPearlScaleInteger, {103, 0, 418, 209}},
    {"fill crops an odd number of rows", 1001, 468, 448, 224, kMoonPearlScaleFill, {0, -16, 1001, 501}},
    {"fill crops an odd number of columns", 501, 449, 448, 224, kMoonPearlScaleFill, {-198, 0, 898, 449}},
    {"fill rounds fractional width up", 500, 451, 256, 224, kMoonPearlScaleFill, {-8, 0, 516, 451}},
    {"fill at exact aspect ratio", 900, 450, 448, 224, kMoonPearlScaleFill, {0, 0, 900, 450}},
    {"fractional fit of a 3x2 test pattern", 5, 5, 3, 2, kMoonPearlScaleFit, {0, 1, 5, 3}},
    {"integer scaling of a 3x2 test pattern", 7, 5, 3, 2, kMoonPearlScaleInteger, {0, 0, 6, 4}},
    {"fractional fill of a 3x2 test pattern", 5, 5, 3, 2, kMoonPearlScaleFill, {-1, 0, 8, 5}},
    {"drawable not available", 0, 1080, 256, 224, kMoonPearlScaleFit, {0}},
    {"invalid game dimensions", 1080, 720, 256, -1, kMoonPearlScaleInteger, {0}},
    {"overflow-safe fit", INT_MAX, INT_MAX, 448, 224, kMoonPearlScaleFit, {0, 536870912, INT_MAX, 1073741823}},
    {"unrepresentable fill", INT_MAX, INT_MAX, 448, 224, kMoonPearlScaleFill, {0}},
  };
  int failures = 0;
  for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
    MoonPearlViewport actual = MoonPearlCalculateViewport(
        cases[i].drawable_width, cases[i].drawable_height,
        cases[i].game_width, cases[i].game_height, cases[i].mode);
    MoonPearlViewport expected = cases[i].expected;
    if (actual.x != expected.x || actual.y != expected.y ||
        actual.width != expected.width || actual.height != expected.height) {
      fprintf(stderr, "FAIL %s: expected %d,%d %dx%d, got %d,%d %dx%d\n", cases[i].name,
              expected.x, expected.y, expected.width, expected.height,
              actual.x, actual.y, actual.width, actual.height);
      failures++;
    } else {
      printf("PASS %s: %d,%d %dx%d\n", cases[i].name, actual.x, actual.y, actual.width, actual.height);
    }
  }
  const struct {
    const char *name;
    int width, height, game_height, expected_width;
  } format_cases[] = {
    {"initial wide surface", 2400, 1080, 224, 448},
    {"16:9 surface", 1920, 1080, 224, 398},
    {"16:10 surface", 1280, 800, 224, 358},
    {"exact 16:9 game width", 398, 224, 224, 398},
    {"one pixel below 16:9 game width", 397, 224, 224, 358},
    {"portrait multi-window surface", 800, 1200, 224, 256},
    {"temporarily unavailable surface", 1200, 0, 224, 0},
    {"extended height respects PPU width limit", 2400, 1080, 240, 426},
    {"extended height 16:10", 1200, 750, 240, 384},
    {"large dimensions do not overflow", INT_MAX, INT_MAX, 224, 256},
  };
  for (size_t i = 0; i < sizeof(format_cases) / sizeof(format_cases[0]); i++) {
    int width = MoonPearlGameWidthForDrawable(format_cases[i].width, format_cases[i].height,
                                             format_cases[i].game_height, 448);
    if (width != format_cases[i].expected_width) {
      fprintf(stderr, "FAIL %s: expected width %d, got %d\n",
              format_cases[i].name, format_cases[i].expected_width, width);
      failures++;
    } else {
      printf("PASS %s: game width %d\n", format_cases[i].name, width);
    }
  }
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
