#ifndef MOONPEARL_HD_MENU_KIT_H
#define MOONPEARL_HD_MENU_KIT_H

// What the item menu and the map of a dungeon have in common: colours, panels, text and
// the drawing of a finished list.

#include "hd_menu.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { kLeft, kCenter, kRight } HdKitAlign;

#define HD_KIT_COLOR __attribute__((unused)) static const float
HD_KIT_COLOR kInk[4] = {0.99f, 0.98f, 0.94f, 1.0f};
HD_KIT_COLOR kSoft[4] = {0.74f, 0.79f, 0.90f, 1.0f};
HD_KIT_COLOR kGold[4] = {1.00f, 0.86f, 0.46f, 1.0f};
HD_KIT_COLOR kPanelFill[4] = {0.030f, 0.055f, 0.150f, 0.70f};
HD_KIT_COLOR kPanelLine[4] = {0.93f, 0.80f, 0.52f, 0.85f};
HD_KIT_COLOR kCellFill[4] = {0.62f, 0.74f, 1.00f, 0.10f};
HD_KIT_COLOR kCellLine[4] = {0.70f, 0.80f, 1.00f, 0.16f};
HD_KIT_COLOR kNone[4] = {0.0f, 0.0f, 0.0f, 0.0f};
HD_KIT_COLOR kWhite[4] = {1.0f, 1.0f, 1.0f, 1.0f};
HD_KIT_COLOR kPad = 7.0f, kHead = 15.0f;

// `cy` is the middle of the capitals.
void HdKit_Text(HdMenuList *l, const char *text, float x, float cy, float size,
                HdKitAlign align, const float rgba[4], float alpha);
// One line, a little smaller if it has to be, or two lines around the '|'.
void HdKit_TextBox(HdMenuList *l, const char *text, float x, float cy, float width, float size,
                   HdKitAlign align, const float rgba[4], float alpha);
HdMenuShape *HdKit_Shape(HdMenuList *l, float x0, float y0, float x1, float y1,
                         float radius, float border, const float fill[4], const float line[4], float alpha);
HdMenuIcon *HdKit_Icon(HdMenuList *l, float cx, float cy, float size, HdHudIconRef ref,
                       const float rgba[4], float alpha);
// The shape of something that is still to be found.
void HdKit_Outline(HdMenuList *l, float cx, float cy, float size, HdHudIconRef ref, float alpha);
void HdKit_Panel(HdMenuList *l, float x0, float y0, float x1, float y1, float alpha);
void HdKit_Slot(HdMenuList *l, float x0, float y0, float w, float h, bool filled, float alpha);
void HdKit_Selection(HdMenuList *l, float x0, float y0, float w, float h, const float rgba[4],
                     float pulse, float alpha);
HdHudIconRef HdKit_Status(int cell);

#ifndef HD_HUD_NO_GL
typedef struct HdKitTarget {
  unsigned status_tex, items_tex, font_tex;
  int screen_w, screen_h, vp_x, vp_y, vp_w, vp_h;
} HdKitTarget;

unsigned HdKit_GlLink(const char *vs_src, const char *fs_src);
// Copies the picture on the screen; it lies blurred behind the panels.
bool HdKit_GlKeepPicture(const HdKitTarget *t);
// Sets the viewport and where the menu lies in it.
void HdKit_GlBegin(const HdHudFrameState *f, const HdKitTarget *t);
// `picture`: a copy of the picture exists.
void HdKit_GlDraw(const HdHudFrameState *f, const HdKitTarget *t, const HdMenuList *l,
                  float brightness, bool picture);
void HdKit_GlEnd(void);
float HdKit_NdcX(const HdHudFrameState *f, float x);
float HdKit_NdcY(const HdHudFrameState *f, float y);
#endif

#ifdef __cplusplus
}
#endif

#endif  // MOONPEARL_HD_MENU_KIT_H
