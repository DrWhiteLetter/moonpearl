#ifndef MOONPEARL_HD_DUNGEON_MAP_H
#define MOONPEARL_HD_DUNGEON_MAP_H

#include <stdbool.h>
#include <stdint.h>

#include "hd_menu.h"

#ifdef __cplusplus
extern "C" {
#endif

// The map of a dungeon in the style of the item menu: a list of the floors and one
// large plan. The game keeps running its own map, which lies hidden behind it.
enum {
  kHdMapPalaces = 14,
  kHdMapMaxFloors = 8,
  kHdMapSize = 80,  // a floor has 5 x 5 rooms of 16 x 16 fields
};

typedef enum HdMapField {
  kHdMapField_None = 0,
  kHdMapField_Room = 1,      // seen by Link
  kHdMapField_Unseen = 2,    // known from the map only
  kHdMapField_Way = 3,       // stairs and entrances
  kHdMapField_Treasure = 4,  // the big chest
} HdMapField;

typedef struct HdDungeonMap {
  uint8_t palace;
  uint8_t level;      // 1..8, 0 for a palace without a number
  uint8_t basements;  // floor k of `fields` is storey k - basements, 0 = ground
  uint8_t floors;
  uint8_t german;
  uint8_t has_map, has_compass, has_big_key;
  uint8_t up, down;   // the directions are held
  bool link_shown, boss_shown;
  uint8_t link_floor, boss_floor;
  float link_x, link_y, boss_x, boss_y;  // in fields
  uint8_t fields[kHdMapMaxFloors][kHdMapSize][kHdMapSize];
} HdDungeonMap;

typedef struct HdMapView {
  int floor;       // shown floor
  float at;        // where the plan is now; it glides to the shown floor
  uint8_t up, down;
  uint8_t repeat;  // frames until a held direction counts again
  bool open;
} HdMapView;

// Part of the patched game (messaging.c): reads the state of the map.
void DungeonMap_FillHd(HdDungeonMap *m);
// Takes the state of the map from the game, once for each frame that shows it.
void HdMap_Sync(const HdDungeonMap *m);

// True while the game shows, opens or closes the map of a dungeon.
bool HdMap_IsActive(const HdHudFrameState *f);
// How far the dark picture behind the map and the map itself are faded in, 0..1.
void HdMap_Fade(const HdHudFrameState *f, float *backdrop, float *panels);
void HdMap_MoveView(const HdDungeonMap *m, HdMapView *v);
const char *HdMap_PalaceName(int palace, bool german);
// "2. Stock", "1. Keller" or "2F", "B1". `storey` 0 is the ground floor.
void HdMap_FloorName(int storey, bool german, char out[16]);

typedef struct HdMapPlan {
  float x0, y0, x1, y1;
} HdMapPlan;
HdMapPlan HdMap_PlanArea(void);
// `below` lies under the plan, `above` on it.
void HdMap_Build(const HdHudFrameState *f, const HdDungeonMap *m, const HdMapView *v,
                 HdMenuList *below, HdMenuList *above);

#ifndef HD_HUD_NO_GL
void HdMap_GlInit(void);  // after HdMenu_GlInit
void HdMap_GlDestroy(void);
// Returns false if the game has to show its own map.
bool HdMap_GlRender(const HdHudFrameState *f, unsigned status_tex, unsigned items_tex, unsigned font_tex,
                    int screen_w, int screen_h, int vp_x, int vp_y, int vp_w, int vp_h);
#endif

#ifdef __cplusplus
}
#endif

#endif  // MOONPEARL_HD_DUNGEON_MAP_H
