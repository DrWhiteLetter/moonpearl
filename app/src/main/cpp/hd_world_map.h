#ifndef MOONPEARL_HD_WORLD_MAP_H
#define MOONPEARL_HD_WORLD_MAP_H

#include <stdbool.h>
#include <stdint.h>

#include "hd_menu.h"

#ifdef __cplusplus
extern "C" {
#endif

// The map of the light and the dark world. It is not a drawing of its own: the ground is
// put together from the areas of the game, at the place where Link walks on them, and
// every marker carries its position in the world. So nothing can be in a wrong place.
enum {
  kHdWorldSize = 4096,      // pixels of the game along an edge, 8 areas of 512
  kHdWorldTiles = 512,      // 8x8 tiles along an edge
  kHdWorldBlocks = 256,     // 16x16 blocks along an edge
  kHdWorldPicture = 2048,   // texels of the picture along an edge
  kHdWorldMaxGoals = 7,
  kHdWorldBirdSpots = 8,
};

// The whole ground, some 17 MB. It only lives until the picture is on the GPU.
typedef struct HdWorldGround {
  uint16_t words[kHdWorldTiles][kHdWorldTiles];  // tilemap words
  uint8_t back[64][3];                           // colour behind the tiles of an area
  uint8_t base[kHdWorldPicture][kHdWorldPicture][4];  // graphics of the game, opaque
} HdWorldGround;

typedef enum HdWorldGoalKind {
  kHdGoal_Beacon = 0,
  kHdGoal_Courage,
  kHdGoal_Power,
  kHdGoal_Wisdom,
  kHdGoal_Sword,
  kHdGoal_Wizard,
  kHdGoal_Crystal,
} HdWorldGoalKind;

typedef struct HdWorldGoal {
  uint16_t x, y;       // where it really is
  uint16_t old_x, old_y;  // where the map of the original points to
  uint8_t kind;
  uint8_t number;      // of the dungeon, 0 for none
} HdWorldGoal;

typedef struct HdWorldMap {
  uint8_t dark, german;
  uint8_t bird;        // choosing where the bird flies to
  uint8_t near;        // the closer of the two views
  uint8_t up, down, left, right;
  uint16_t link_x, link_y;
  bool portal_shown;   // way back into the dark world
  uint16_t portal_x, portal_y;
  uint8_t num_goals;
  HdWorldGoal goals[kHdWorldMaxGoals];
  uint8_t bird_choice;
  uint16_t bird_x[kHdWorldBirdSpots], bird_y[kHdWorldBirdSpots];
} HdWorldMap;

typedef struct HdWorldView {
  bool open;
  float x, y;           // middle, in pixels of the world
  float to_x, to_y;
  float near;           // 0 = whole world, 1 = close
} HdWorldView;

// Part of the patched game (messaging.c).
void WorldMap_FillHd(HdWorldMap *w);
void WorldMap_FillHdGround(bool dark, HdWorldGround *g);  // leaves the game as it was

void HdWorld_Sync(const HdWorldMap *w);
bool HdWorld_IsActive(const HdHudFrameState *f);
// How far the picture behind and the map are faded in, and the light of the former.
void HdWorld_Fade(const HdHudFrameState *f, float *backdrop, float *panels, float *light);
// Sky and depth between the cliffs of the mountain; `y` is the row of the world.
static inline void HdWorld_Sky(bool dark, int y, uint8_t rgb[3]) {
  static const float kLight[2][3] = {{158, 196, 216}, {58, 84, 104}}, kDark[2][3] = {{78, 60, 84}, {30, 24, 34}};
  const float (*c)[3] = dark ? kDark : kLight;
  float t = ((float)y - 200.0f) / 560.0f;
  t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
  for (int i = 0; i < 3; i++) rgb[i] = (uint8_t)(c[0][i] + (c[1][i] - c[0][i]) * t + 0.5f);
}
void HdWorld_MoveView(const HdWorldMap *w, HdWorldView *v);

typedef struct HdWorldPlan {
  float x0, y0, x1, y1;  // where the map lies in the menu
  float wx, wy;          // place in the world at x0, y0
  float scale;           // menu units per pixel of the world
} HdWorldPlan;
HdWorldPlan HdWorld_Plan(const HdWorldView *v);

typedef struct HdWorldPlace {
  const char *de, *en;
  uint16_t x, y;
  uint8_t area;    // one of the areas it stands for
  uint8_t dark;
  uint8_t large;   // a region: also on the map of the whole world
} HdWorldPlace;
const HdWorldPlace *HdWorld_Places(int *count);
const char *HdWorld_BirdName(int spot, bool german);

// `below` lies under the ground, `above` on it.
void HdWorld_Build(const HdHudFrameState *f, const HdWorldMap *w, const HdWorldView *v,
                   HdMenuList *below, HdMenuList *above);

#ifndef HD_HUD_NO_GL
void HdWorld_GlInit(void);  // after HdMenu_GlInit
void HdWorld_GlDestroy(void);
// Returns false if the game has to show its own map.
bool HdWorld_GlRender(const HdHudFrameState *f, unsigned status_tex, unsigned items_tex, unsigned font_tex,
                      int screen_w, int screen_h, int vp_x, int vp_y, int vp_w, int vp_h);
#endif

#ifdef __cplusplus
}
#endif

#endif  // MOONPEARL_HD_WORLD_MAP_H
