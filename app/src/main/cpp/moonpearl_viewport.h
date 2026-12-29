#ifndef MOONPEARL_VIEWPORT_H
#define MOONPEARL_VIEWPORT_H

typedef enum {
  kMoonPearlScaleDefault,
  kMoonPearlScaleFit,
  kMoonPearlScaleInteger,
  kMoonPearlScaleFill,
} MoonPearlScaleMode;

typedef struct {
  int x, y, width, height;
} MoonPearlViewport;

// Widest supported game format that fits the drawable. Zero means no drawable yet.
int MoonPearlGameWidthForDrawable(int drawable_width, int drawable_height,
                                 int game_height, int max_game_width);

// Coordinates are in drawable pixels, measured from the top left. Fill can
// extend outside the drawable. Invalid or unrepresentable sizes return an empty rect.
MoonPearlViewport MoonPearlCalculateViewport(int drawable_width, int drawable_height,
                                            int game_width, int game_height,
                                            MoonPearlScaleMode mode);

// Viewport that keeps an area of the picture on the screen when fill crops it:
// moved, and made smaller only if it does not fit otherwise. The area is given in
// normalized device coordinates (top is larger than bottom); y of `view` counts
// from the bottom, like in OpenGL. An area that is visible anyway changes nothing.
MoonPearlViewport MoonPearlKeepVisible(MoonPearlViewport view, int drawable_width, int drawable_height,
                                       float left, float top, float right, float bottom);

#endif
