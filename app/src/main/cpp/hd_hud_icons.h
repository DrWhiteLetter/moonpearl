#ifndef MOONPEARL_HD_HUD_ICONS_H
#define MOONPEARL_HD_HUD_ICONS_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Atlas dimensions:
//   hd-hud/hud_status_hd.png : 512x512 RGBA (8x8 grid of 64x64 cells)
//   hd-hud/hud_items.png     : 384x384 RGBA (6x6 grid of 64x64 cells, 36 Nano Banana HD items)
enum {
  kHdStatusAtlasCols = 8,
  kHdStatusAtlasRows = 8,
  kHdStatusAtlasCell = 64,
  kHdItemsAtlasCols = 6,
  kHdItemsAtlasRows = 6,
  kHdItemsAtlasCell = 64,
  kHdHudMaxMapMarkers = 24,
  kHdHudSplitX = 152,
};

typedef enum HdHudAtlasKind {
  kHdAtlas_None = 0,
  kHdAtlas_Items = 1,
  kHdAtlas_Status = 2,
} HdHudAtlasKind;

typedef struct HdHudIconRef {
  HdHudAtlasKind atlas;
  int cell;
} HdHudIconRef;

typedef enum HdHudHeartState {
  kHdHeart_Empty = 0,
  kHdHeart_Half = 1,
  kHdHeart_Full = 2,
} HdHudHeartState;

typedef struct HdHudRectF {
  float x0, y0, x1, y1;
} HdHudRectF;

typedef enum HdHudMapMarkerKind {
  kHdMapMarker_Link = 0,
  kHdMapMarker_Boss = 1,
  kHdMapMarker_Beacon = 2,
  kHdMapMarker_Target = 3,
} HdHudMapMarkerKind;

typedef struct HdHudFrameState {
  uint8_t main_mod;
  uint8_t sub_mod;
  uint8_t msg_mod;
  uint8_t ow_map_state;
  uint8_t inidisp;
  uint8_t hud_shown;
  uint8_t hud_shift;
  int snes_w;
  int snes_h;
  uint16_t bg3_vofs;
  uint16_t bg3_hofs;
  int16_t view_shift;  // distance of the wide picture from the camera of the game

  uint8_t health_capacity;
  uint8_t health_current;
  uint8_t magic_power;
  uint8_t magic_half;
  uint16_t rupees;
  uint16_t max_rupees;
  uint8_t bombs;
  uint8_t max_bombs;
  uint8_t arrows;
  uint8_t max_arrows;
  uint8_t keys;
  uint8_t show_max_yellow;

  uint8_t cur_item;
  uint8_t items[20];
  uint8_t inv_order[20];
  uint8_t bottles[4];
  uint8_t bottle_idx;

  uint8_t gloves;
  uint8_t boots;
  uint8_t flippers;
  uint8_t moon_pearl;
  uint8_t sword;
  uint8_t shield;
  uint8_t armor;
  uint8_t progress_ind;
  uint8_t pendants;
  uint8_t crystals;

  // Only the item menu needs these.
  uint32_t tick;            // counts the frames; HdHud_SyncFrame fills it
  uint8_t german;           // language of the menu
  uint8_t bottle_row;       // the list of bottles is uncovered up to this row
  uint8_t btn_index;        // button whose item is chosen: 0 = Y, 1 = X, 2 = L, 3 = R
  uint8_t btn_items[3];     // items of X, L and R
  uint8_t ability_flags;
  uint8_t heart_pieces;
  uint8_t in_palace;
  uint8_t dungeon_map;
  uint8_t compass;
  uint8_t big_key;
  uint8_t palace_treasure;  // the treasure of the big chest is found
} HdHudFrameState;

// Pure mapping & projection helpers (unit-testable on host and Android).
HdHudIconRef HdHud_MapInventoryItem(int item_id, uint8_t item_val, uint8_t bottle_val);
HdHudIconRef HdHud_MapSword(uint8_t sword_type);
HdHudIconRef HdHud_MapShield(uint8_t shield_type);
HdHudIconRef HdHud_MapArmor(uint8_t armor_type);
int HdHud_ComputeHearts(uint8_t capacity, uint8_t current, HdHudHeartState out_hearts[20]);
HdHudRectF HdHud_ProjectHudRectToNdc(float bg3_x0, float bg3_y0,
                                     float bg3_x1, float bg3_y1,
                                     int snes_w, int snes_h,
                                     int hud_shift, bool is_right_block);

// Area of the status display of the current frame, in normalized device coordinates
// (y0 is the top). Returns false without anything to draw.
bool HdHud_GameplayBounds(HdHudRectF *out);

// Frame & map-marker hooks called from zelda3 (zelda_rtl.c / messaging.c / ppu.c).
void HdHud_SyncFrame(const HdHudFrameState *state);
// The circle that closes or opens around a door: `table` holds the window of each
// line (left | right << 8). Call it for every frame that shows the circle.
void HdHud_SetSpotlight(const uint16_t *table, int center_x, int center_y);
// Largest radius that never shows a pixel the window has blackened already.
float HdHud_SpotlightRadius(const uint16_t *table, int lines, float cx, float cy);
void HdHud_ClearMapMarkers(void);
void HdHud_AddMapMarker(HdHudMapMarkerKind kind, float x, float y, float size);

// Returns true when the HD gameplay HUD is ready & active, and sets whether
// the given BG3 scanline should suppress the left (x<152) and/or right (x>=152)
// low-res SNES HUD spans so zero stray pixels peek behind our HD icons.
bool HdHud_ShouldSuppressGameplayLine(int line, bool *out_suppress_left,
                                      bool *out_suppress_right);

// Returns true when the HD item menu takes the place of the original one, which
// is all that BG3 shows meanwhile.
bool HdHud_ShouldHideMenuLayer(void);

// OpenGL ES renderer hooks called from opengl.c.
void HdHud_GlInit(bool opengl_es);
void HdHud_GlDestroy(void);
void HdHud_GlRender(int drawable_w, int drawable_h,
                    int vp_x, int vp_y, int vp_w, int vp_h);

#ifdef __cplusplus
}
#endif

#endif  // MOONPEARL_HD_HUD_ICONS_H
