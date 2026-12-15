#include "moonpearl_viewport.h"

#include <limits.h>
#include <stdint.h>

int MoonPearlGameWidthForDrawable(int drawable_width, int drawable_height,
                                 int game_height, int max_game_width) {
  if (drawable_width <= 0 || drawable_height <= 0 || game_height <= 0 || max_game_width < 256)
    return 0;

  // The widescreen formats extend the 256-pixel base equally on both sides.
  const int64_t height = game_height;
  const int64_t widths[] = {height * 2, (height * 16 / 9) & ~1,
                            (height * 16 / 10) & ~1};
  for (unsigned i = 0; i < sizeof(widths) / sizeof(widths[0]); i++) {
    if (widths[i] > 256 && widths[i] <= max_game_width &&
        widths[i] * drawable_height <= (int64_t)drawable_width * game_height)
      return (int)widths[i];
  }
  return 256;
}

MoonPearlViewport MoonPearlCalculateViewport(int drawable_width, int drawable_height,
                                            int game_width, int game_height,
                                            MoonPearlScaleMode mode) {
  if (drawable_width <= 0 || drawable_height <= 0 || game_width <= 0 || game_height <= 0)
    return (MoonPearlViewport){0};

  int64_t width = drawable_width, height = drawable_height;
  int scale_x = drawable_width / game_width;
  int scale_y = drawable_height / game_height;
  int integer_scale = scale_x < scale_y ? scale_x : scale_y;

  if (mode == kMoonPearlScaleInteger && integer_scale >= 1) {
    width = game_width * integer_scale;
    height = game_height * integer_scale;
  } else {
    int fill = mode == kMoonPearlScaleFill;
    // Fit rounds inward and fill rounds outward. Both use a single scale
    // before rounding to the pixel grid. Integer scaling below 1x uses fit.
    if ((width * game_height <= height * game_width) != fill)
      height = (width * game_height + (fill ? game_width - 1 : 0)) / game_width;
    else
      width = (height * game_width + (fill ? game_height - 1 : 0)) / game_height;
  }

  if (width > INT_MAX || height > INT_MAX)
    return (MoonPearlViewport){0};
  if (width == 0)
    width = 1;
  if (height == 0)
    height = 1;

  // An odd leftover pixel (bar or crop) goes on the right or bottom.
  return (MoonPearlViewport){
    (drawable_width - (int)width) / 2, (drawable_height - (int)height) / 2,
    (int)width, (int)height,
  };
}
