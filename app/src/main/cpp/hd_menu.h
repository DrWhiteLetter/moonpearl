#ifndef MOONPEARL_HD_MENU_H
#define MOONPEARL_HD_MENU_H

#include <stdbool.h>
#include <stdint.h>

#include "hd_hud_icons.h"

#ifdef __cplusplus
extern "C" {
#endif

// The item menu as translucent panels over the game, with the letters of the
// dialogue font and the icons of the HUD. All positions are SNES pixels; x runs
// from 0 to 256 in the middle of a wide picture.
enum {
  kHdMenuMaxShapes = 64,
  kHdMenuMaxIcons = 64,
  kHdMenuMaxGlyphs = 320,
  // The buttons START and SELECT of the touch controls lie below this line.
  kHdMenuBottom = 192,
};

typedef struct HdMenuShape {
  float x0, y0, x1, y1;
  float radius, border;
  float frost;  // 1: blurred game picture behind the fill
  float glow;   // reach of the light around the shape
  float fill[4], line[4];
  float alpha;
} HdMenuShape;

typedef struct HdMenuIcon {
  float x0, y0, x1, y1;
  float u0, v0, u1, v1;  // part of the cell, 0..1
  HdHudIconRef ref;
  float flat;  // 1: silhouette in `color`
  float color[4];
} HdMenuIcon;

typedef struct HdMenuGlyph {
  float x0, y0, x1, y1;
  int cell;
  float color[4];
} HdMenuGlyph;

typedef struct HdMenuList {
  HdMenuShape shapes[kHdMenuMaxShapes];
  HdMenuIcon icons[kHdMenuMaxIcons];
  HdMenuGlyph glyphs[kHdMenuMaxGlyphs];
  int num_shapes, num_icons, num_glyphs;
  bool overflow;
} HdMenuList;

typedef struct HdMenuCursor {
  float x, y;     // where the frame is now; it glides to the chosen item
  float pulse;    // 0..1
  bool visible;
} HdMenuCursor;

// Width of the letters, taken from the font picture (RGBA).
void HdMenu_MeasureFont(const uint8_t *rgba, int w, int h);
// Cell of the font for the next letter of an UTF-8 text, -1 for a letter it lacks.
int HdMenu_NextCell(const char **text);
float HdMenu_TextWidth(const char *text, float size);

// Name of an item in German or English. '|' marks where it may break.
const char *HdMenu_ItemName(const HdHudFrameState *f, int item, bool german);
const char *HdMenu_BottleName(uint8_t content, bool german);
// Slot of an item in the menu (0..19), -1 for none.
int HdMenu_ItemSlot(const HdHudFrameState *f, int item);

// 0 = closed, 1 = open.
float HdMenu_OpenAmount(const HdHudFrameState *f);
void HdMenu_RightPanels(const HdHudFrameState *f, float *progress, float *bottles);
void HdMenu_MoveCursor(const HdHudFrameState *f, HdMenuCursor *c);
void HdMenu_Build(const HdHudFrameState *f, const HdMenuCursor *c, HdMenuList *out);

// Where the menu lies in the picture: SNES pixel = x or y + scale * menu position.
typedef struct HdMenuFit {
  float scale, x, y;
} HdMenuFit;
// Fits the menu into the part of the picture that is on the screen. The viewport has its
// origin at the bottom left and is larger than the screen when the picture is cropped.
HdMenuFit HdMenu_Fit(int snes_w, int snes_h, int screen_w, int screen_h,
                     int vp_x, int vp_y, int vp_w, int vp_h);

#ifndef HD_HUD_NO_GL
bool HdMenu_GlInit(void);
void HdMenu_GlDestroy(void);
bool HdMenu_GlReady(void);
void HdMenu_GlRender(const HdHudFrameState *f, float brightness,
                     unsigned status_tex, unsigned items_tex, unsigned font_tex,
                     int screen_w, int screen_h, int vp_x, int vp_y, int vp_w, int vp_h);
#endif

#ifdef __cplusplus
}
#endif

#endif  // MOONPEARL_HD_MENU_H
