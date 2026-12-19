#ifndef MOONPEARL_HD_SPRITE_LAYER_H
#define MOONPEARL_HD_SPRITE_LAYER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
  kHdLinkCols = 4,          // 0=Idle, 1=WalkA, 2=WalkB, 3=Carry
  kHdLinkRows = 3,          // 0=Down, 1=Up, 2=Side (facing Right; flip_h for Left)
  kHdLinkCellSize = 128,    // 32x32 SNES pixels at 4x scale
  kHdLinkSheetW = kHdLinkCols * kHdLinkCellSize,  // 512
  kHdLinkSheetH = kHdLinkRows * kHdLinkCellSize,  // 384
  kHdCommonSheetCols = 16,
  kHdCommonSheetRows = 4,
  kHdCommonTileSize = 32,   // 8x8 SNES tile at 4x scale
  kHdCommonSheetW = kHdCommonSheetCols * kHdCommonTileSize,  // 512
  kHdCommonSheetH = kHdCommonSheetRows * kHdCommonTileSize,  // 128
  kHdCommonMaxSprites = 128,
  kHdSpriteLineBufSize = 512,  // >= kPpuXPixels (256 + 2 * kPpuExtraLeftRight)
};

// Link pose sheet indices.
enum {
  kHdLinkRow_Down = 0,
  kHdLinkRow_Up = 1,
  kHdLinkRow_Side = 2,
};

enum {
  kHdLinkCol_Idle = 0,
  kHdLinkCol_WalkA = 1,
  kHdLinkCol_WalkB = 2,
  kHdLinkCol_Carry = 3,
};

// Values stored in the per-pixel GL_R8 visibility/occlusion mask.
enum {
  kHdSpriteMask_None = 0,
  kHdSpriteMask_ShadowOccluded = 32,
  kHdSpriteMask_BodyOccluded = 64,
  kHdSpriteMask_ShadowVisible = 128,
  kHdSpriteMask_BodyVisible = 255,
};

// Values stored in the per-pixel GL_R8 common-sprite owner mask:
//   0      = no sprite pixel (open air)
//   1..128 = visible front-most common HD sprite (oam_idx + 1)
//   255    = occluded by BG, Link, or an unmatched sprite
enum {
  kHdCommonMask_None = 0,
  kHdCommonMask_Occluded = 255,
};

// Per-line OAM interception tags.
enum {
  kHdSpriteTag_None = 0,
  kHdSpriteTag_Body = 1,
  kHdSpriteTag_Shadow = 2,
  kHdSpriteTag_BodyOccluded = 3,
  kHdSpriteTag_ShadowOccluded = 4,
  kHdSpriteTag_Common = 5,
  kHdSpriteTag_CommonOccluded = 6,
};

// Anchor inside the 32x32 SNES cell (at 4x scale = 128x128 px).
// (screen_x, screen_y) maps to (kHdLinkAnchorOffsetX, kHdLinkAnchorOffsetY),
// placing Link's 16x24 SNES body across columns [8..24] and rows [4..28].
#define kHdLinkSnesCellW 32.0f
#define kHdLinkSnesCellH 32.0f
#define kHdLinkAnchorOffsetX 16.0f
#define kHdLinkAnchorOffsetY 28.0f

typedef struct HdLinkPoseInput {
  bool enabled;
  bool custom_zspr;
  bool asset_ready;

  uint8_t main_mod;
  uint8_t sub_mod;
  uint8_t saved_mod;
  uint8_t inidisp;

  uint8_t player_state;          // link_player_handler_state
  uint8_t pose_yt;               // value_computed_for_player_oam
  uint8_t direction_facing;      // link_direction_facing: 0=Up, 2=Down, 4=Left, 6=Right
  uint8_t anim_step;             // link_animation_steps
  uint8_t state_bits;            // link_state_bits
  uint8_t pick_throw_state;      // link_picking_throw_state
  uint8_t draw_ripples_or_grass; // draw_water_ripples_or_grass
  uint8_t is_bunny;              // link_is_bunny_mirror
  uint8_t near_pit_state;        // player_near_pit_state
  uint8_t pose_for_item;         // link_pose_for_item
  uint8_t force_hold_sword_up;   // link_force_hold_sword_up
  uint8_t visibility_status;     // link_visibility_status
  uint8_t cape_mode;             // link_cape_mode
  uint8_t aux_state;             // link_auxiliary_state
  bool hidden;                   // blink-off, doorway hide, invisible, cape

  int16_t link_x;
  int16_t link_y;
  int16_t link_z;
  int16_t bg2_hofs;
  int16_t bg2_vofs;
  int extra_lr;
  int snes_w;
  int snes_h;

  uint8_t armor;                 // link_armor (sram 0x35B)
  uint8_t shield;                // link_shield_type (sram 0x35A)

  uint8_t body_oam_first;
  uint8_t body_oam_last;
  uint8_t shadow_oam_first;
  uint8_t shadow_oam_last;
  bool has_shadow;
} HdLinkPoseInput;

typedef struct HdLinkFrameState {
  bool active;
  float screen_x;          // body center X in SNES screen space (incl. widescreen offset)
  float screen_y;          // feet baseline Y in SNES screen space (with link_z lift)
  float shadow_x;          // ground shadow center X in SNES screen space
  float shadow_y;          // ground shadow center Y in SNES screen space (no lift)
  float lift_z;            // positive vertical lift in SNES pixels
  uint8_t pose_row;        // 0=Down, 1=Up, 2=Side
  uint8_t pose_col;        // 0=Idle, 1=WalkA, 2=WalkB, 3=Carry
  bool flip_h;             // true when facing Left (mirrors Side row)
  uint8_t tunic_tier;      // 0=Green, 1=Blue, 2=Red
  uint8_t shield_tier;     // 0=None, 1=Fighter, 2=Red, 3=Mirror
  uint8_t oam_first;       // head/body first OAM slot index (inclusive)
  uint8_t oam_last;        // head/body last OAM slot index (inclusive)
  uint8_t shadow_oam_first; // ground shadow first OAM slot (0xff if none)
  uint8_t shadow_oam_last;  // ground shadow last OAM slot (0xff if none)
  bool has_shadow;
  float brightness;
  int snes_w;
  int snes_h;
} HdLinkFrameState;

typedef struct HdCommonFrameInput {
  bool enabled;
  uint8_t main_mod;
  uint8_t sub_mod;
  uint8_t saved_mod;
  uint8_t inidisp;
  int extra_lr;
  int snes_w;
  int snes_h;
  uint8_t bank_spr_gfx[8];    // Active kSprGfx ID for OAM VRAM banks 0..7
  const uint16_t *oam;        // 272 uint16 words (0..255 low OAM, 256..271 high OAM)
  uint8_t obj_size;           // PPU OBSEL size selector (0..7)
  uint16_t obj_tile_adr1;     // Expected 0x4000
  uint16_t obj_tile_adr2;     // Expected 0x5000
  const uint16_t *cgram;      // 256 uint16 SNES BGR555 entries (128..255 = OBJ palettes)
} HdCommonFrameInput;

typedef struct HdCommonSpriteEntry {
  uint8_t oam_idx;      // 0..127 (owner mask value = oam_idx + 1)
  uint8_t spr_gfx_id;   // kSprGfx sheet ID (0..255)
  uint8_t local_tile;   // 0..63 within the 16x4 sheet
  uint8_t size;         // 8 or 16 SNES pixels
  uint8_t palette;      // OAM palette 0..7
  uint8_t prio;         // OAM priority 0..3
  bool flip_h;
  bool flip_v;
  int16_t screen_x;     // SNES screen X (incl. extra_lr)
  int16_t screen_y;     // SNES screen Y
} HdCommonSpriteEntry;

// Pure state/pose/UV helpers (unit-testable with -DHD_SPRITE_NO_GL).
void HdSprite_BuildLinkState(const HdLinkPoseInput *in, HdLinkFrameState *out);
bool HdSprite_ClassifyOamSlot(const HdLinkFrameState *state, int oam_idx,
                              uint8_t *out_tag);
void HdSprite_SelectCellUv(uint8_t pose_row, uint8_t pose_col, bool flip_h,
                           float *out_u0, float *out_v0,
                           float *out_u1, float *out_v1);
bool HdSprite_HasCommonSheet(uint8_t spr_gfx_id);
bool HdSprite_IsBank0StaticTile(uint8_t local_tile, uint8_t size);
void HdSprite_SelectCommonTileUv(uint8_t local_tile, uint8_t size,
                                 bool flip_h, bool flip_v,
                                 float *out_u0, float *out_v0,
                                 float *out_u1, float *out_v1);

// Runtime configuration & per-frame hooks (called from zelda_rtl.c / player_oam.c).
void HdSprite_SetEnabled(bool enabled);
bool HdSprite_IsEnabled(void);
bool HdSprite_IsReady(void);
void HdSprite_BeginFrame(void);
void HdSprite_SetLinkState(const HdLinkPoseInput *in);
const HdLinkFrameState *HdSprite_GetLinkState(void);
bool HdSprite_IsLinkActive(void);
void HdSprite_SyncCommonFrame(const HdCommonFrameInput *in);
int HdSprite_GetCommonSpriteCount(void);
const HdCommonSpriteEntry *HdSprite_GetCommonSprites(void);
bool HdSprite_HasCommonSprites(void);
bool HdSprite_IsAnyActive(void);

// Per-pixel PPU occlusion mask hooks (called from zelda_rtl.c / snes/ppu.c).
void HdSprite_PrepareMask(int snes_w, int snes_h);
void HdSprite_BeginLine(int line);
void HdSprite_ClearLine(int line);
bool HdSprite_IsLineOccupiedByBody(int buf_x);
bool HdSprite_LineHasLink(void);
bool HdSprite_LineHasAny(void);
bool HdSprite_TryConsumeOamPixel(int oam_idx, int buf_x, uint16_t z_val);
void HdSprite_MarkLineSpriteOccluded(int oam_idx, int buf_x);
void HdSprite_ResolveLineMask(int line, int snes_w, int buf_base,
                              const uint16_t *bg_buf);
const uint8_t *HdSprite_GetVisMask(int *out_w, int *out_h);
const uint8_t *HdSprite_GetCommonVisMask(int *out_w, int *out_h);

// OpenGL ES 3.0 renderer hooks (called from glsl_shader.c / opengl.c).
void HdSprite_GlInit(bool opengl_es);
void HdSprite_GlDestroy(void);
void HdSprite_ResetFrameComposite(void);
bool HdSprite_DidCompositePostXbr(void);
bool HdSprite_GlRenderPostXbr(int fbo_w, int fbo_h);
void HdSprite_GlRender(int drawable_w, int drawable_h,
                       int vp_x, int vp_y, int vp_w, int vp_h);

#ifdef __cplusplus
}
#endif

#endif  // MOONPEARL_HD_SPRITE_LAYER_H
