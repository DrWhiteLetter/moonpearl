#include "moonpearl_viewport.h"

#include <limits.h>
#include <math.h>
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

MoonPearlViewport MoonPearlKeepVisible(MoonPearlViewport view, int drawable_width, int drawable_height,
                                       float left, float top, float right, float bottom) {
  if (view.width <= 0 || view.height <= 0 || drawable_width <= 0 || drawable_height <= 0 ||
      !(right > left) || !(top > bottom))
    return view;
  // The area as parts of the picture, y from the bottom.
  const float u0 = (left + 1.0f) * 0.5f, u1 = (right + 1.0f) * 0.5f;
  const float v0 = (bottom + 1.0f) * 0.5f, v1 = (top + 1.0f) * 0.5f;
  const float x0 = (float)view.x + u0 * (float)view.width, x1 = (float)view.x + u1 * (float)view.width;
  const float y0 = (float)view.y + v0 * (float)view.height, y1 = (float)view.y + v1 * (float)view.height;
  const float w = (float)drawable_width, h = (float)drawable_height;
  if (x0 >= -0.5f && x1 <= w + 0.5f && y0 >= -0.5f && y1 <= h + 0.5f)
    return view;

  const float scale = fminf(1.0f, fminf(w / (x1 - x0), h / (y1 - y0)));
  const float area_w = (x1 - x0) * scale, area_h = (y1 - y0) * scale;
  // As close to its place as the screen allows.
  const float x = fmaxf(0.0f, fminf((x0 + x1 - area_w) * 0.5f, w - area_w));
  const float y = fmaxf(0.0f, fminf((y0 + y1 - area_h) * 0.5f, h - area_h));
  MoonPearlViewport out;
  out.width = (int)((float)view.width * scale);
  out.height = (int)((float)view.height * scale);
  if (out.width < 1) out.width = 1;
  if (out.height < 1) out.height = 1;
  out.x = (int)lroundf(x - u0 * (float)out.width);
  out.y = (int)lroundf(y - v0 * (float)out.height);
  return out;
}
