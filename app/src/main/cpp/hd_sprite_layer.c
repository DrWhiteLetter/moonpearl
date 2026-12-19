// Native OpenGL ES 3.0 4x HD Sprite Layer (Link + Common Sprites) with exact
// per-pixel PPU occlusion mask, soft elliptical ground shadow for Link,
// automatic GLSL tunic color remapping (Green -> Blue Mail / Red Mail), and
// dynamic SNES CGRAM palette support for recurring common sprites (soldiers,
// hearts/rupees, pot/bush effects, Uncle & villagers).
//
// Graceful fallback guarantee:
//   - If `hd-pack/sprites/link/link_core.png` is absent or invalid, Link falls
//     back to original SNES while loaded common sheets still render in 4x HD.
//   - If a custom ZSPR (`g_config.link_graphics`) is active, HdLinkFrameState
//     stays inactive and Link runs 100% untouched via SNES/ZSPR.
//   - Any unloaded common `spr_gfx_id` or dynamic Bank-0 slot falls back 100%
//     seamlessly to the original SNES OAM sprite.

#include "hd_sprite_layer.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef HD_SPRITE_NO_GL
#include "third_party/gl_core/gl_core_3_1.h"
#include "third_party/stb/stb_image.h"
#ifdef __ANDROID__
#include <android/log.h>
#define HD_SPR_LOGI(...) __android_log_print(ANDROID_LOG_INFO, "moonpearl", __VA_ARGS__)
#define HD_SPR_LOGW(...) __android_log_print(ANDROID_LOG_WARN, "moonpearl", __VA_ARGS__)
#else
#define HD_SPR_LOGI(...) fprintf(stderr, __VA_ARGS__)
#define HD_SPR_LOGW(...) fprintf(stderr, __VA_ARGS__)
#endif
#endif

// Mirror of zelda3 kPlayerState_* values (from src/player.h) so this file
// compiles standalone in host unit tests without game headers.
enum {
  kSprPlayerState_Ground = 0,
  kSprPlayerState_FallingIntoHole = 1,
  kSprPlayerState_RecoilWall = 2,
  kSprPlayerState_SpinAttacking = 3,
  kSprPlayerState_Swimming = 4,
  kSprPlayerState_TurtleRock = 5,
  kSprPlayerState_RecoilOther = 6,
  kSprPlayerState_Electrocution = 7,
  kSprPlayerState_Ether = 8,
  kSprPlayerState_Bombos = 9,
  kSprPlayerState_Quake = 10,
  kSprPlayerState_FallOfLeftRightLedge = 12,
  kSprPlayerState_JumpOffLedgeDiag = 14,
  kSprPlayerState_StartDash = 17,
  kSprPlayerState_StopDash = 18,
  kSprPlayerState_Hookshot = 19,
  kSprPlayerState_Mirror = 20,
  kSprPlayerState_HoldUpItem = 21,
  kSprPlayerState_AsleepInBed = 22,
  kSprPlayerState_PermaBunny = 23,
  kSprPlayerState_HoldingBigRock = 24,
  kSprPlayerState_ReceivingEther = 25,
  kSprPlayerState_ReceivingBombos = 26,
  kSprPlayerState_OpeningDesertPalace = 27,
  kSprPlayerState_TempBunny = 28,
  kSprPlayerState_PullForRupees = 29,
  kSprPlayerState_SpinAttackMotion = 30,
};

// ---------------------------------------------------------------------------
// Pure pose mapping & UV helpers (host-testable)
// ---------------------------------------------------------------------------

static bool IsGameplayModuleAllowed(uint8_t main_mod, uint8_t sub_mod,
                                    uint8_t saved_mod) {
  if (main_mod == 14) {
    // Allow HD Link behind dialogue/overlay modals that keep the world visible.
    switch (sub_mod) {
      case 2:   // dialogue
      case 4:   // text/potion overlay
      case 5:   // prayer overlay
      case 8:   // save & quit box
      case 9:
      case 11:
        return saved_mod == 7 || saved_mod == 9;
      default:
        return false;
    }
  }
  if (main_mod == 7 || main_mod == 9) {
    // Exclude scrolling room transitions, door wipes, stairs, etc.
    return sub_mod == 0;
  }
  return false;
}

static bool IsPlayerStateCovered(uint8_t player_state) {
  return player_state == kSprPlayerState_Ground ||
         player_state == kSprPlayerState_HoldingBigRock;
}

static bool MapDirection(uint8_t direction_facing, uint8_t *out_row,
                         bool *out_flip_h) {
  switch (direction_facing) {
    case 0:  // Up / North
      *out_row = kHdLinkRow_Up;
      *out_flip_h = false;
      return true;
    case 2:  // Down / South
      *out_row = kHdLinkRow_Down;
      *out_flip_h = false;
      return true;
    case 4:  // Left / West (mirrors Side row)
      *out_row = kHdLinkRow_Side;
      *out_flip_h = true;
      return true;
    case 6:  // Right / East
      *out_row = kHdLinkRow_Side;
      *out_flip_h = false;
      return true;
    default:
      return false;
  }
}

void HdSprite_BuildLinkState(const HdLinkPoseInput *in, HdLinkFrameState *out) {
  if (!out) return;
  memset(out, 0, sizeof(*out));
  out->shadow_oam_first = 0xff;
  out->shadow_oam_last = 0xff;
  if (!in) return;

  out->snes_w = in->snes_w > 0 ? in->snes_w : 256;
  out->snes_h = in->snes_h > 0 ? in->snes_h : 224;
  out->tunic_tier = in->armor >= 2 ? 2 : in->armor;
  out->shield_tier = in->shield >= 3 ? 3 : in->shield;
  out->brightness = (float)(in->inidisp & 0x0f) / 15.0f;

  // Hard fallback gates.
  if (!in->enabled || in->custom_zspr || !in->asset_ready) return;
  if ((in->inidisp & 0x80) != 0 || (in->inidisp & 0x0f) == 0) return;
  if (!IsGameplayModuleAllowed(in->main_mod, in->sub_mod, in->saved_mod)) return;
  if (in->hidden || in->visibility_status == 12 || in->cape_mode != 0) return;
  if (in->is_bunny != 0 || in->near_pit_state > 1) return;
  if (in->pose_for_item != 0 || in->force_hold_sword_up != 0) return;
  if (in->aux_state != 0) return;
  if (!IsPlayerStateCovered(in->player_state)) return;

  // Only cover standard idle/walk (yt=0), grass/shallow-water walk (yt=10),
  // and overhead carrying (yt=13 with link_state_bits==0x80 and pick_throw==0).
  uint8_t pose_col = kHdLinkCol_Idle;
  if (in->pose_yt == 13 && (in->state_bits & 0x80) != 0 &&
      in->pick_throw_state == 0) {
    pose_col = kHdLinkCol_Carry;
  } else if (in->pose_yt == 0 || in->pose_yt == 10) {
    if (in->anim_step == 0) {
      pose_col = kHdLinkCol_Idle;
    } else if (in->pose_yt == 10) {
      // Shallow water / tall grass cycles 0..5.
      pose_col = (in->anim_step <= 2) ? kHdLinkCol_WalkA : kHdLinkCol_WalkB;
    } else {
      // Standard land walk cycles 1..8 (1..4 = WalkA, 5..8 = WalkB).
      pose_col = (((in->anim_step - 1) >> 2) & 1) ? kHdLinkCol_WalkB
                                                  : kHdLinkCol_WalkA;
    }
  } else {
    return;
  }

  uint8_t pose_row = kHdLinkRow_Down;
  bool flip_h = false;
  if (!MapDirection(in->direction_facing, &pose_row, &flip_h)) return;

  // Exact SNES screen coordinate computation matching player_oam.c (incl. widescreen).
  int16_t rel_x = (int16_t)(in->link_x - in->bg2_hofs);
  int16_t rel_y = (int16_t)(in->link_y - in->bg2_vofs);
  uint8_t zt = (in->link_z >= 0 || (uint8_t)in->link_z < 0xf0)
                   ? (uint8_t)in->link_z
                   : 0;
  float lift_z = (float)zt;

  float base_x = (float)rel_x + (float)in->extra_lr;
  float base_y = (float)rel_y;
  float center_x = base_x + 8.0f;
  float feet_y = base_y + 24.0f - lift_z;

  // Bail out if Link wrapped far outside the active viewport.
  if (center_x < -48.0f || center_x > (float)out->snes_w + 48.0f ||
      feet_y < -48.0f || feet_y > (float)out->snes_h + 48.0f) {
    return;
  }

  // Slight horizontal shadow centering matching kOffsToShadowGivenDir_X.
  float sh_dx = (in->direction_facing == 4) ? -1.0f
                : (in->direction_facing == 6) ? 1.0f
                                              : 0.0f;
  float sh_dy = (in->direction_facing == 4 || in->direction_facing == 6) ? 21.0f
                                                                         : 20.0f;

  out->active = true;
  out->screen_x = center_x;
  out->screen_y = feet_y;
  out->shadow_x = center_x + sh_dx;
  out->shadow_y = base_y + sh_dy;
  out->lift_z = lift_z;
  out->pose_row = pose_row;
  out->pose_col = pose_col;
  out->flip_h = flip_h;
  out->oam_first = in->body_oam_first;
  out->oam_last = in->body_oam_last;
  if (in->has_shadow && in->draw_ripples_or_grass == 0) {
    out->has_shadow = true;
    out->shadow_oam_first = in->shadow_oam_first;
    out->shadow_oam_last = in->shadow_oam_last;
  } else {
    out->has_shadow = false;
    out->shadow_oam_first = 0xff;
    out->shadow_oam_last = 0xff;
  }
}

bool HdSprite_ClassifyOamSlot(const HdLinkFrameState *state, int oam_idx,
                              uint8_t *out_tag) {
  if (!state || !state->active || oam_idx < 0 || oam_idx > 127) {
    if (out_tag) *out_tag = kHdSpriteTag_None;
    return false;
  }
  if (oam_idx >= (int)state->oam_first && oam_idx <= (int)state->oam_last) {
    if (out_tag) *out_tag = kHdSpriteTag_Body;
    return true;
  }
  if (state->has_shadow &&
      oam_idx >= (int)state->shadow_oam_first &&
      oam_idx <= (int)state->shadow_oam_last) {
    if (out_tag) *out_tag = kHdSpriteTag_Shadow;
    return true;
  }
  if (out_tag) *out_tag = kHdSpriteTag_None;
  return false;
}

void HdSprite_SelectCellUv(uint8_t pose_row, uint8_t pose_col, bool flip_h,
                           float *out_u0, float *out_v0,
                           float *out_u1, float *out_v1) {
  if (pose_row >= kHdLinkRows) pose_row = kHdLinkRow_Down;
  if (pose_col >= kHdLinkCols) pose_col = kHdLinkCol_Idle;
  float aw = (float)kHdLinkSheetW;
  float ah = (float)kHdLinkSheetH;
  float u0 = ((float)(pose_col * kHdLinkCellSize) + 0.5f) / aw;
  float u1 = ((float)((pose_col + 1) * kHdLinkCellSize) - 0.5f) / aw;
  float v0 = ((float)(pose_row * kHdLinkCellSize) + 0.5f) / ah;
  float v1 = ((float)((pose_row + 1) * kHdLinkCellSize) - 0.5f) / ah;
  if (flip_h) {
    float tmp = u0;
    u0 = u1;
    u1 = tmp;
  }
  if (out_u0) *out_u0 = u0;
  if (out_v0) *out_v0 = v0;
  if (out_u1) *out_u1 = u1;
  if (out_v1) *out_v1 = v1;
}

// ---------------------------------------------------------------------------
// Common sprite sheet registry (matches assets/hd-pack/manifest.json)
// ---------------------------------------------------------------------------

typedef struct HdCommonSheetSpec {
  uint8_t spr_gfx_id;
  bool high_3bit;
  const char *path;
  uint8_t canon_rgb[7][3];
} HdCommonSheetSpec;

static const HdCommonSheetSpec kCommonSheetSpecs[] = {
  {0,  true,  "hd-pack/sprites/common/spr_000_items_weapons.png",        {{255, 255, 255}, {206, 49, 24}, {74, 148, 49}, {156, 214, 115}, {41, 41, 41}, {255, 214, 57}, {189, 140, 33}}},
  {1,  true,  "hd-pack/sprites/common/spr_001_ow_drops_bushes_lw.png",   {{255, 255, 255}, {206, 49, 24}, {74, 148, 49}, {156, 214, 115}, {41, 41, 41}, {255, 214, 57}, {189, 140, 33}}},
  {6,  false, "hd-pack/sprites/common/spr_006_drops_bushes_a.png",       {{255, 255, 255}, {222, 99, 99}, {181, 99, 41}, {247, 165, 107}, {41, 41, 41}, {181, 148, 255}, {82, 115, 206}}},
  {7,  false, "hd-pack/sprites/common/spr_007_drops_bushes_b.png",       {{255, 255, 255}, {181, 189, 49}, {181, 99, 41}, {247, 165, 107}, {41, 41, 41}, {247, 123, 132}, {189, 66, 74}}},
  {19, false, "hd-pack/sprites/common/spr_019_green_knife_guard.png",    {{255, 255, 255}, {181, 189, 49}, {181, 99, 41}, {247, 165, 107}, {41, 41, 41}, {247, 123, 132}, {189, 66, 74}}},
  {70, false, "hd-pack/sprites/common/spr_070_red_knight.png",           {{255, 255, 255}, {206, 49, 16}, {57, 132, 57}, {82, 181, 148}, {41, 41, 41}, {255, 206, 33}, {255, 115, 49}}},
  {72, false, "hd-pack/sprites/common/spr_072_palace_guard.png",         {{255, 255, 255}, {74, 82, 214}, {99, 189, 198}, {165, 255, 222}, {41, 41, 41}, {140, 214, 255}, {123, 148, 255}}},
  {73, false, "hd-pack/sprites/common/spr_073_soldier_bodies.png",       {{255, 255, 255}, {74, 82, 214}, {99, 189, 198}, {165, 255, 222}, {41, 41, 41}, {140, 214, 255}, {123, 148, 255}}},
  {71, false, "hd-pack/sprites/common/spr_071_uncle_priest_knights.png", {{255, 255, 255}, {222, 99, 99}, {181, 99, 41}, {247, 165, 107}, {41, 41, 41}, {181, 148, 255}, {82, 115, 206}}},
  {74, false, "hd-pack/sprites/common/spr_074_villagers_kakariko.png",   {{255, 255, 255}, {222, 99, 99}, {181, 99, 41}, {247, 165, 107}, {41, 41, 41}, {181, 148, 255}, {82, 115, 206}}},
  {80, false, "hd-pack/sprites/common/spr_080_old_woman_villagers.png",  {{255, 255, 255}, {181, 189, 49}, {181, 99, 41}, {247, 165, 107}, {41, 41, 41}, {247, 123, 132}, {189, 66, 74}}},
  {81, false, "hd-pack/sprites/common/spr_081_uncle_house.png",          {{255, 255, 255}, {222, 99, 99}, {181, 99, 41}, {247, 165, 107}, {41, 41, 41}, {181, 148, 255}, {82, 115, 206}}},
};

enum {
  kCommonSheetSpecCount = (int)(sizeof(kCommonSheetSpecs) / sizeof(kCommonSheetSpecs[0])),
};

static const uint8_t kSnesSpriteSizes[8][2] = {
  {8, 16}, {8, 32}, {8, 64}, {16, 32}, {16, 64}, {32, 64}, {16, 32}, {16, 32}
};

static int FindCommonSpecIndex(uint8_t spr_gfx_id) {
  for (int i = 0; i < kCommonSheetSpecCount; i++) {
    if (kCommonSheetSpecs[i].spr_gfx_id == spr_gfx_id) return i;
  }
  return -1;
}

static bool IsBank0StaticSingleTile(uint8_t local_tile) {
  return (local_tile >= 0x26 && local_tile <= 0x2F) ||
         (local_tile >= 0x36 && local_tile <= 0x3F);
}

bool HdSprite_IsBank0StaticTile(uint8_t local_tile, uint8_t size) {
  if (size == 8) {
    return IsBank0StaticSingleTile(local_tile);
  }
  if (size == 16) {
    uint8_t tx = local_tile & 0x0f;
    uint8_t ty = (local_tile >> 4) & 0x03;
    if (tx >= 15 || ty >= 3) return false;
    return IsBank0StaticSingleTile(local_tile) &&
           IsBank0StaticSingleTile((uint8_t)(local_tile + 1)) &&
           IsBank0StaticSingleTile((uint8_t)(local_tile + 16)) &&
           IsBank0StaticSingleTile((uint8_t)(local_tile + 17));
  }
  return false;
}

void HdSprite_SelectCommonTileUv(uint8_t local_tile, uint8_t size,
                                 bool flip_h, bool flip_v,
                                 float *out_u0, float *out_v0,
                                 float *out_u1, float *out_v1) {
  uint8_t tx = local_tile & 0x0f;
  uint8_t ty = (local_tile >> 4) & 0x03;
  uint8_t span = (size == 16) ? 2 : 1;
  float aw = (float)kHdCommonSheetW;
  float ah = (float)kHdCommonSheetH;
  float u0 = (float)(tx * kHdCommonTileSize) / aw;
  float u1 = (float)((tx + span) * kHdCommonTileSize) / aw;
  float v0 = (float)(ty * kHdCommonTileSize) / ah;
  float v1 = (float)((ty + span) * kHdCommonTileSize) / ah;
  if (flip_h) {
    float tmp = u0;
    u0 = u1;
    u1 = tmp;
  }
  if (flip_v) {
    float tmp = v0;
    v0 = v1;
    v1 = tmp;
  }
  if (out_u0) *out_u0 = u0;
  if (out_v0) *out_v0 = v0;
  if (out_u1) *out_u1 = u1;
  if (out_v1) *out_v1 = v1;
}

// ---------------------------------------------------------------------------
// Per-frame runtime state & PPU occlusion mask
// ---------------------------------------------------------------------------

static bool g_enabled = true;
static HdLinkFrameState g_link_state;
static HdLinkPoseInput g_last_input;
static bool g_has_last_input;
static bool g_composited_post_xbr;

static HdCommonSpriteEntry g_common_sprites[kHdCommonMaxSprites];
static int g_common_sprite_count;
static uint8_t g_oam_common_slot[128];
static float g_common_brightness = 1.0f;
static uint8_t g_cgram_rgba[128 * 4];
static bool g_cgram_dirty;

static uint8_t *g_vis_mask;
static uint8_t *g_common_vis_mask;
static int g_mask_w;
static int g_mask_h;
static bool g_mask_dirty;
static bool g_common_mask_dirty;

static uint16_t g_line_z[kHdSpriteLineBufSize];
static uint8_t g_line_tag[kHdSpriteLineBufSize];
static uint8_t g_line_common_oam[kHdSpriteLineBufSize];
static uint8_t g_line_link_occluded[kHdSpriteLineBufSize];
static bool g_line_has_link;
static bool g_line_has_common;

#ifndef HD_SPRITE_NO_GL
typedef struct HdCommonSheetGl {
  GLuint tex;
  bool loaded;
  bool indexed;
} HdCommonSheetGl;

typedef struct HdSpriteGl {
  bool ready;
  bool link_ready;
  bool common_ready;
  bool opengl_es;
  GLuint sheet_tex;
  GLuint mask_tex;
  GLuint common_mask_tex;
  GLuint cgram_tex;
  GLuint prog;
  GLuint vao;
  GLuint vbo;
  int mask_tex_w;
  int mask_tex_h;
  int common_mask_tex_w;
  int common_mask_tex_h;
  HdCommonSheetGl common_sheets[kCommonSheetSpecCount];
  int8_t common_slot_by_id[256];
  GLint u_sheet_tex;
  GLint u_vis_mask_tex;
  GLint u_common_mask_tex;
  GLint u_cgram_tex;
  GLint u_snes_size;
  GLint u_pass_mode;
  GLint u_tunic_tier;
  GLint u_brightness;
  GLint u_shadow_params;  // x=cx, y=cy, z=inv_rx, w=inv_ry
  GLint u_shadow_alpha;
  GLint u_common_owner_id;
  GLint u_common_palette;
} HdSpriteGl;

static HdSpriteGl g_spr_gl;
#endif

void HdSprite_SetEnabled(bool enabled) {
  g_enabled = enabled;
  if (!enabled) {
    g_link_state.active = false;
  } else if (g_has_last_input) {
    HdLinkPoseInput effective = g_last_input;
    effective.enabled = effective.enabled && g_enabled;
    effective.asset_ready = effective.asset_ready && HdSprite_IsReady();
    HdSprite_BuildLinkState(&effective, &g_link_state);
  }
}

bool HdSprite_IsEnabled(void) {
  return g_enabled;
}

bool HdSprite_IsReady(void) {
#ifndef HD_SPRITE_NO_GL
  return g_spr_gl.link_ready;
#else
  return true;
#endif
}

bool HdSprite_HasCommonSheet(uint8_t spr_gfx_id) {
#ifndef HD_SPRITE_NO_GL
  return g_spr_gl.common_ready && g_spr_gl.common_slot_by_id[spr_gfx_id] >= 0;
#else
  return FindCommonSpecIndex(spr_gfx_id) >= 0;
#endif
}

void HdSprite_BeginFrame(void) {
  g_link_state.active = false;
  g_has_last_input = false;
  g_common_sprite_count = 0;
  memset(g_oam_common_slot, 0, sizeof(g_oam_common_slot));
  g_line_has_link = false;
  g_line_has_common = false;
}

void HdSprite_SetLinkState(const HdLinkPoseInput *in) {
  if (!in) {
    g_link_state.active = false;
    g_has_last_input = false;
    return;
  }
  g_last_input = *in;
  g_has_last_input = true;
  HdLinkPoseInput effective = *in;
  effective.enabled = effective.enabled && g_enabled;
  effective.asset_ready = effective.asset_ready && HdSprite_IsReady();
  HdSprite_BuildLinkState(&effective, &g_link_state);
}

const HdLinkFrameState *HdSprite_GetLinkState(void) {
  return &g_link_state;
}

bool HdSprite_IsLinkActive(void) {
  return g_enabled && g_link_state.active && HdSprite_IsReady();
}

void HdSprite_SyncCommonFrame(const HdCommonFrameInput *in) {
  g_common_sprite_count = 0;
  memset(g_oam_common_slot, 0, sizeof(g_oam_common_slot));
  if (!in || !in->enabled || !g_enabled || !in->oam) return;
#ifndef HD_SPRITE_NO_GL
  if (!g_spr_gl.common_ready) return;
#endif
  if ((in->inidisp & 0x80) != 0 || (in->inidisp & 0x0f) == 0) return;
  if (!IsGameplayModuleAllowed(in->main_mod, in->sub_mod, in->saved_mod)) return;
  if (in->obj_tile_adr1 != 0x4000 || in->obj_tile_adr2 != 0x5000) return;

  g_common_brightness = (float)(in->inidisp & 0x0f) / 15.0f;
  int snes_h = in->snes_h > 0 ? in->snes_h : 224;
  int extra_lr = in->extra_lr;
  uint8_t obj_size = in->obj_size & 7;
  uint8_t size0 = kSnesSpriteSizes[obj_size][0];
  uint8_t size1 = kSnesSpriteSizes[obj_size][1];
  bool link_active = HdSprite_IsLinkActive();

  for (int oam_idx = 0; oam_idx < 128; oam_idx++) {
    if (link_active && HdSprite_ClassifyOamSlot(&g_link_state, oam_idx, NULL)) {
      continue;
    }
    int index = oam_idx * 2;
    int yy = in->oam[index] >> 8;
    if (yy == 0xf0) continue;

    int high_oam = in->oam[0x100 + (index >> 4)] >> (index & 15);
    uint8_t sprite_size = ((high_oam >> 1) & 1) ? size1 : size0;
    if (sprite_size != 8 && sprite_size != 16) continue;

    int x = (in->oam[index] & 0xff) + (high_oam & 1) * 256;
    x -= (x >= 256 + extra_lr) * 512;
    if (x <= -(int)sprite_size - extra_lr || x >= 256 + extra_lr) continue;

    int16_t sy = (yy >= 241) ? (int16_t)(yy - 256) : (int16_t)yy;
    if (sy + (int)sprite_size <= 0 || sy >= snes_h) continue;

    uint16_t oam1 = in->oam[index + 1];
    uint16_t tile9 = oam1 & 0x1ff;
    uint8_t bank = (uint8_t)(tile9 >> 6);
    uint8_t local_tile = (uint8_t)(tile9 & 0x3f);

    if (sprite_size == 16 &&
        ((local_tile & 0x0f) == 15 || (local_tile >> 4) == 3)) {
      continue;
    }
    if (bank == 0 && !HdSprite_IsBank0StaticTile(local_tile, sprite_size)) {
      continue;
    }

    uint8_t spr_gfx_id = in->bank_spr_gfx[bank];
    if (!HdSprite_HasCommonSheet(spr_gfx_id)) continue;

    if (g_common_sprite_count >= kHdCommonMaxSprites) break;
    HdCommonSpriteEntry *e = &g_common_sprites[g_common_sprite_count++];
    e->oam_idx = (uint8_t)oam_idx;
    e->spr_gfx_id = spr_gfx_id;
    e->local_tile = local_tile;
    e->size = sprite_size;
    e->palette = (uint8_t)((oam1 >> 9) & 7);
    e->prio = (uint8_t)((oam1 >> 12) & 3);
    e->flip_h = (oam1 & 0x4000) != 0;
    e->flip_v = (oam1 & 0x8000) != 0;
    e->screen_x = (int16_t)(x + extra_lr);
    e->screen_y = sy;
    g_oam_common_slot[oam_idx] = 1;
  }

  if (g_common_sprite_count > 0 && in->cgram) {
    for (int i = 0; i < 128; i++) {
      uint16_t c = in->cgram[128 + i];
      uint8_t r5 = (uint8_t)(c & 0x1f);
      uint8_t g5 = (uint8_t)((c >> 5) & 0x1f);
      uint8_t b5 = (uint8_t)((c >> 10) & 0x1f);
      g_cgram_rgba[i * 4 + 0] = (uint8_t)((r5 << 3) | (r5 >> 2));
      g_cgram_rgba[i * 4 + 1] = (uint8_t)((g5 << 3) | (g5 >> 2));
      g_cgram_rgba[i * 4 + 2] = (uint8_t)((b5 << 3) | (b5 >> 2));
      g_cgram_rgba[i * 4 + 3] = 255;
    }
    g_cgram_dirty = true;
  }
}

int HdSprite_GetCommonSpriteCount(void) {
  return g_enabled ? g_common_sprite_count : 0;
}

const HdCommonSpriteEntry *HdSprite_GetCommonSprites(void) {
  return g_common_sprites;
}

bool HdSprite_HasCommonSprites(void) {
#ifndef HD_SPRITE_NO_GL
  return g_enabled && g_spr_gl.common_ready && g_common_sprite_count > 0;
#else
  return g_enabled && g_common_sprite_count > 0;
#endif
}

bool HdSprite_IsAnyActive(void) {
  return HdSprite_IsLinkActive() || HdSprite_HasCommonSprites();
}

void HdSprite_PrepareMask(int snes_w, int snes_h) {
  bool link_active = HdSprite_IsLinkActive();
  bool common_active = HdSprite_HasCommonSprites();
  if ((!link_active && !common_active) || snes_w <= 0 || snes_h <= 0) {
    g_mask_dirty = false;
    g_common_mask_dirty = false;
    return;
  }
  size_t sz = (size_t)snes_w * (size_t)snes_h;
  if (snes_w != g_mask_w || snes_h != g_mask_h) {
    free(g_vis_mask);
    free(g_common_vis_mask);
    g_vis_mask = NULL;
    g_common_vis_mask = NULL;
    g_mask_w = snes_w;
    g_mask_h = snes_h;
  }
  if (link_active) {
    if (!g_vis_mask) {
      g_vis_mask = (uint8_t *)calloc(sz, 1);
    } else {
      memset(g_vis_mask, 0, sz);
    }
    g_mask_dirty = (g_vis_mask != NULL);
  } else {
    g_mask_dirty = false;
  }
  if (common_active) {
    if (!g_common_vis_mask) {
      g_common_vis_mask = (uint8_t *)calloc(sz, 1);
    } else {
      memset(g_common_vis_mask, 0, sz);
    }
    g_common_mask_dirty = (g_common_vis_mask != NULL);
  } else {
    g_common_mask_dirty = false;
  }
}

void HdSprite_BeginLine(int line) {
  (void)line;
  g_line_has_link = false;
  g_line_has_common = false;
  if (!HdSprite_IsAnyActive()) return;
  memset(g_line_z, 0, sizeof(g_line_z));
  memset(g_line_tag, 0, sizeof(g_line_tag));
  memset(g_line_common_oam, 0, sizeof(g_line_common_oam));
  memset(g_line_link_occluded, 0, sizeof(g_line_link_occluded));
}

void HdSprite_ClearLine(int line) {
  if (line < 0 || line >= g_mask_h) return;
  if (g_vis_mask) {
    memset(g_vis_mask + (size_t)line * (size_t)g_mask_w, 0, (size_t)g_mask_w);
  }
  if (g_common_vis_mask) {
    memset(g_common_vis_mask + (size_t)line * (size_t)g_mask_w, 0, (size_t)g_mask_w);
  }
}

bool HdSprite_IsLineOccupiedByBody(int buf_x) {
  if ((!g_line_has_link && !g_line_has_common) ||
      (unsigned)buf_x >= (unsigned)kHdSpriteLineBufSize) {
    return false;
  }
  uint8_t tag = g_line_tag[buf_x];
  return tag == kHdSpriteTag_Body || tag == kHdSpriteTag_Common;
}

bool HdSprite_LineHasLink(void) {
  return g_line_has_link;
}

bool HdSprite_LineHasAny(void) {
  return g_line_has_link || g_line_has_common;
}

bool HdSprite_TryConsumeOamPixel(int oam_idx, int buf_x, uint16_t z_val) {
  if (!HdSprite_IsAnyActive() ||
      (unsigned)buf_x >= (unsigned)kHdSpriteLineBufSize ||
      oam_idx < 0 || oam_idx > 127) {
    return false;
  }

  uint8_t tag = kHdSpriteTag_None;
  bool is_link = HdSprite_IsLinkActive() &&
                 HdSprite_ClassifyOamSlot(&g_link_state, oam_idx, &tag);
  bool is_common = !is_link && HdSprite_HasCommonSprites() &&
                   (g_oam_common_slot[oam_idx] != 0);
  if (!is_link && !is_common) {
    return false;
  }

  // Exact SNES front-to-back OAM priority: first non-zero pixel wins.
  uint8_t existing = g_line_tag[buf_x];
  if (is_link) {
    if (existing == kHdSpriteTag_Body || existing == kHdSpriteTag_BodyOccluded) {
      return true;
    }
    if (existing == kHdSpriteTag_Common || existing == kHdSpriteTag_CommonOccluded) {
      // Link is behind an already-drawn foreground common HD sprite.
      if (tag == kHdSpriteTag_Body) {
        g_line_link_occluded[buf_x] = kHdSpriteMask_BodyOccluded;
        g_line_has_link = true;
      } else if (tag == kHdSpriteTag_Shadow && g_line_link_occluded[buf_x] == 0) {
        g_line_link_occluded[buf_x] = kHdSpriteMask_ShadowOccluded;
        g_line_has_link = true;
      }
      return true;
    }
    if ((existing == kHdSpriteTag_Shadow || existing == kHdSpriteTag_ShadowOccluded) &&
        tag == kHdSpriteTag_Shadow) {
      return true;
    }
    g_line_z[buf_x] = z_val;
    g_line_tag[buf_x] = tag;
    g_line_has_link = true;
    return true;
  }

  // Common HD sprite pixel.
  if (existing == kHdSpriteTag_Body || existing == kHdSpriteTag_BodyOccluded ||
      existing == kHdSpriteTag_Common || existing == kHdSpriteTag_CommonOccluded) {
    return true;
  }
  g_line_z[buf_x] = z_val;
  g_line_tag[buf_x] = kHdSpriteTag_Common;
  g_line_common_oam[buf_x] = (uint8_t)(oam_idx + 1);
  g_line_has_common = true;
  return true;
}

void HdSprite_MarkLineSpriteOccluded(int oam_idx, int buf_x) {
  if (!HdSprite_IsAnyActive() ||
      (unsigned)buf_x >= (unsigned)kHdSpriteLineBufSize ||
      oam_idx < 0 || oam_idx > 127) {
    return;
  }
  uint8_t tag = kHdSpriteTag_None;
  if (HdSprite_IsLinkActive() &&
      HdSprite_ClassifyOamSlot(&g_link_state, oam_idx, &tag)) {
    if (g_line_tag[buf_x] == kHdSpriteTag_None ||
        (g_line_tag[buf_x] == kHdSpriteTag_Shadow && tag == kHdSpriteTag_Body)) {
      g_line_tag[buf_x] = (tag == kHdSpriteTag_Body)
                              ? kHdSpriteTag_BodyOccluded
                              : kHdSpriteTag_ShadowOccluded;
      g_line_has_link = true;
    } else if (g_line_tag[buf_x] == kHdSpriteTag_Common ||
               g_line_tag[buf_x] == kHdSpriteTag_CommonOccluded) {
      if (tag == kHdSpriteTag_Body) {
        g_line_link_occluded[buf_x] = kHdSpriteMask_BodyOccluded;
        g_line_has_link = true;
      }
    }
    return;
  }
  if (HdSprite_HasCommonSprites() && g_oam_common_slot[oam_idx] != 0) {
    if (g_line_tag[buf_x] == kHdSpriteTag_None ||
        g_line_tag[buf_x] == kHdSpriteTag_Shadow ||
        g_line_tag[buf_x] == kHdSpriteTag_ShadowOccluded) {
      g_line_tag[buf_x] = kHdSpriteTag_CommonOccluded;
      g_line_has_common = true;
    }
  }
}

void HdSprite_ResolveLineMask(int line, int snes_w, int buf_base,
                              const uint16_t *bg_buf) {
  if ((!g_line_has_link && !g_line_has_common) || !bg_buf) return;
  if (line < 0 || line >= g_mask_h || snes_w <= 0) return;
  int copy_w = snes_w;
  if (copy_w > g_mask_w) copy_w = g_mask_w;
  if (buf_base < 0 || buf_base >= kHdSpriteLineBufSize) return;
  if (buf_base + copy_w > kHdSpriteLineBufSize) {
    copy_w = kHdSpriteLineBufSize - buf_base;
  }

  uint8_t *link_dst = (g_line_has_link && g_vis_mask)
                          ? (g_vis_mask + (size_t)line * (size_t)g_mask_w)
                          : NULL;
  uint8_t *common_dst = (g_line_has_common && g_common_vis_mask)
                            ? (g_common_vis_mask + (size_t)line * (size_t)g_mask_w)
                            : NULL;

  for (int x = 0; x < copy_w; x++) {
    int bx = buf_base + x;
    uint8_t tag = g_line_tag[bx];
    if (link_dst) {
      if (g_line_link_occluded[bx] != 0) {
        link_dst[x] = g_line_link_occluded[bx];
      } else if (tag == kHdSpriteTag_BodyOccluded) {
        link_dst[x] = kHdSpriteMask_BodyOccluded;
      } else if (tag == kHdSpriteTag_ShadowOccluded) {
        link_dst[x] = kHdSpriteMask_ShadowOccluded;
      } else if (tag == kHdSpriteTag_Body) {
        link_dst[x] = (g_line_z[bx] > bg_buf[bx])
                          ? kHdSpriteMask_BodyVisible
                          : kHdSpriteMask_BodyOccluded;
      } else if (tag == kHdSpriteTag_Shadow) {
        link_dst[x] = (g_line_z[bx] > bg_buf[bx])
                          ? kHdSpriteMask_ShadowVisible
                          : kHdSpriteMask_ShadowOccluded;
      }
    }
    if (common_dst) {
      if (tag == kHdSpriteTag_Common) {
        common_dst[x] = (g_line_z[bx] > bg_buf[bx])
                            ? g_line_common_oam[bx]
                            : kHdCommonMask_Occluded;
      } else if (tag == kHdSpriteTag_CommonOccluded ||
                 tag == kHdSpriteTag_Body ||
                 tag == kHdSpriteTag_BodyOccluded) {
        common_dst[x] = kHdCommonMask_Occluded;
      }
    }
  }
  if (link_dst) g_mask_dirty = true;
  if (common_dst) g_common_mask_dirty = true;
}

const uint8_t *HdSprite_GetVisMask(int *out_w, int *out_h) {
  if (out_w) *out_w = g_mask_w;
  if (out_h) *out_h = g_mask_h;
  return g_vis_mask;
}

const uint8_t *HdSprite_GetCommonVisMask(int *out_w, int *out_h) {
  if (out_w) *out_w = g_mask_w;
  if (out_h) *out_h = g_mask_h;
  return g_common_vis_mask;
}

void HdSprite_ResetFrameComposite(void) {
  g_composited_post_xbr = false;
}

bool HdSprite_DidCompositePostXbr(void) {
  return g_composited_post_xbr;
}

// ---------------------------------------------------------------------------
// OpenGL ES 3.0 compositor (soft ground shadow + 4x HD Link + tunic remap)
// ---------------------------------------------------------------------------

#ifndef HD_SPRITE_NO_GL

static GLuint CompileShader(GLenum type, const char *src) {
  GLuint s = glCreateShader(type);
  glShaderSource(s, 1, &src, NULL);
  glCompileShader(s);
  GLint ok = 0;
  glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
  if (!ok) {
    char log[512];
    glGetShaderInfoLog(s, sizeof(log), NULL, log);
    HD_SPR_LOGW("HD sprite shader compile error: %s", log);
    glDeleteShader(s);
    return 0;
  }
  return s;
}

static GLuint LinkProgram(const char *vs_src, const char *fs_src) {
  GLuint vs = CompileShader(GL_VERTEX_SHADER, vs_src);
  GLuint fs = CompileShader(GL_FRAGMENT_SHADER, fs_src);
  if (!vs || !fs) {
    if (vs) glDeleteShader(vs);
    if (fs) glDeleteShader(fs);
    return 0;
  }
  GLuint prog = glCreateProgram();
  glAttachShader(prog, vs);
  glAttachShader(prog, fs);
  glLinkProgram(prog);
  glDeleteShader(vs);
  glDeleteShader(fs);
  GLint ok = 0;
  glGetProgramiv(prog, GL_LINK_STATUS, &ok);
  if (!ok) {
    char log[512];
    glGetProgramInfoLog(prog, sizeof(log), NULL, log);
    HD_SPR_LOGW("HD sprite program link error: %s", log);
    glDeleteProgram(prog);
    return 0;
  }
  return prog;
}

static const char kSpriteVsEs[] =
    "#version 300 es\n"
    "layout(location = 0) in vec2 aPos;\n"
    "layout(location = 1) in vec2 aUv;\n"
    "layout(location = 2) in vec2 aSnesPos;\n"
    "out vec2 vUv;\n"
    "out vec2 vSnesPos;\n"
    "void main() {\n"
    "  gl_Position = vec4(aPos, 0.0, 1.0);\n"
    "  vUv = aUv;\n"
    "  vSnesPos = aSnesPos;\n"
    "}\n";

static const char kSpriteFsEs[] =
    "#version 300 es\n"
    "precision highp float;\n"
    "precision highp int;\n"
    "in vec2 vUv;\n"
    "in vec2 vSnesPos;\n"
    "uniform sampler2D uSheetTex;\n"
    "uniform sampler2D uVisMaskTex;\n"
    "uniform sampler2D uCommonMaskTex;\n"
    "uniform sampler2D uCgramTex;\n"
    "uniform ivec2 uSnesSize;\n"
    "uniform int uPassMode;\n"       // 0=shadow, 1=HD Link, 2=common indexed, 3=common RGBA
    "uniform int uTunicTier;\n"      // 0 = Green, 1 = Blue, 2 = Red
    "uniform float uBrightness;\n"
    "uniform vec4 uShadowParams;\n"  // x=cx, y=cy, z=inv_rx, w=inv_ry
    "uniform float uShadowAlpha;\n"
    "uniform int uCommonOwnerId;\n"  // oam_idx + 1 (1..128)
    "uniform int uCommonPalette;\n"  // OAM palette row (0..7)
    "out vec4 FragColor;\n"
    "void main() {\n"
    "  ivec2 maxC = max(uSnesSize - ivec2(1), ivec2(0));\n"
    "  ivec2 p = clamp(ivec2(floor(vSnesPos)), ivec2(0), maxC);\n"
    "  if (uPassMode == 2 || uPassMode == 3) {\n"
    "    int owner = int(floor(texelFetch(uCommonMaskTex, p, 0).r * 255.0 + 0.5));\n"
    "    bool vis = (owner == uCommonOwnerId);\n"
    "    if (!vis && owner == 0) {\n"
    "      ivec2 n0 = clamp(p + ivec2(-1, 0), ivec2(0), maxC);\n"
    "      ivec2 n1 = clamp(p + ivec2( 1, 0), ivec2(0), maxC);\n"
    "      ivec2 n2 = clamp(p + ivec2( 0,-1), ivec2(0), maxC);\n"
    "      ivec2 n3 = clamp(p + ivec2( 0, 1), ivec2(0), maxC);\n"
    "      if (int(floor(texelFetch(uCommonMaskTex, n0, 0).r * 255.0 + 0.5)) == uCommonOwnerId ||\n"
    "          int(floor(texelFetch(uCommonMaskTex, n1, 0).r * 255.0 + 0.5)) == uCommonOwnerId ||\n"
    "          int(floor(texelFetch(uCommonMaskTex, n2, 0).r * 255.0 + 0.5)) == uCommonOwnerId ||\n"
    "          int(floor(texelFetch(uCommonMaskTex, n3, 0).r * 255.0 + 0.5)) == uCommonOwnerId) {\n"
    "        vis = true;\n"
    "      }\n"
    "    }\n"
    "    if (!vis) discard;\n"
    "    if (uPassMode == 2) {\n"
    "      int cidx = int(floor(texture(uSheetTex, vUv).r * 255.0 + 0.5));\n"
    "      if (cidx == 0) discard;\n"
    "      vec3 rgb = texelFetch(uCgramTex, ivec2(cidx, uCommonPalette), 0).rgb;\n"
    "      FragColor = vec4(rgb * uBrightness, 1.0);\n"
    "    } else {\n"
    "      vec4 tex = texture(uSheetTex, vUv);\n"
    "      if (tex.a < 0.05) discard;\n"
    "      FragColor = vec4(tex.rgb * uBrightness, tex.a);\n"
    "    }\n"
    "    return;\n"
    "  }\n"
    "  float m = texelFetch(uVisMaskTex, p, 0).r;\n"
    "  if (uPassMode == 0) {\n"
    "    // Soft elliptical ground shadow clipped behind BG/sprite occluders.\n"
    "    if (m >= 0.08 && m < 0.35) discard;\n"
    "    vec2 d = (vSnesPos - uShadowParams.xy) * uShadowParams.zw;\n"
    "    float dist2 = dot(d, d);\n"
    "    if (dist2 >= 1.0) discard;\n"
    "    float falloff = smoothstep(1.0, 0.12, dist2);\n"
    "    FragColor = vec4(vec3(0.05, 0.07, 0.12) * uBrightness, falloff * uShadowAlpha);\n"
    "    return;\n"
    "  }\n"
    "  // 4x HD Link pass: hard-occlude behind trees/roofs/doorways/bridges/sprites,\n"
    "  // expand visible body mask by 1 SNES px (3x3) in open air so crisp outlines hold.\n"
    "  bool vis = false;\n"
    "  if (m >= 0.85) {\n"
    "    vis = true;\n"
    "  } else if (m >= 0.20 && m < 0.35) {\n"
    "    discard;\n"
    "  } else {\n"
    "    for (int dy = -1; dy <= 1 && !vis; dy++) {\n"
    "      for (int dx = -1; dx <= 1; dx++) {\n"
    "        if (dx == 0 && dy == 0) continue;\n"
    "        ivec2 np = clamp(p + ivec2(dx, dy), ivec2(0), maxC);\n"
    "        if (texelFetch(uVisMaskTex, np, 0).r >= 0.85) {\n"
    "          vis = true;\n"
    "          break;\n"
    "        }\n"
    "      }\n"
    "    }\n"
    "  }\n"
    "  if (!vis) discard;\n"
    "  vec4 tex = texture(uSheetTex, vUv);\n"
    "  if (tex.a < 0.05) discard;\n"
    "  vec3 rgb = tex.rgb;\n"
    "  // Smooth emerald-green tunic/cap hue remap preserving highlights & shading.\n"
    "  if (uTunicTier == 1 || uTunicTier == 2) {\n"
    "    float greenExcess = rgb.g - max(rgb.r, rgb.b);\n"
    "    float isGreen = smoothstep(0.06, 0.12, greenExcess) *\n"
    "                    smoothstep(1.08, 1.22, rgb.g / max(rgb.r, 0.001)) *\n"
    "                    smoothstep(1.08, 1.22, rgb.g / max(rgb.b, 0.001));\n"
    "    if (uTunicTier == 1) {\n"
    "      vec3 blueMail = vec3(rgb.r * 0.72 + rgb.g * 0.08,\n"
    "                           rgb.r * 0.78 + rgb.g * 0.34,\n"
    "                           rgb.g * 1.02 + rgb.b * 0.25);\n"
    "      rgb = mix(rgb, clamp(blueMail, 0.0, 1.0), isGreen);\n"
    "    } else {\n"
    "      vec3 redMail = vec3(rgb.g * 1.02 + rgb.r * 0.22,\n"
    "                          rgb.r * 0.65 + rgb.g * 0.16,\n"
    "                          rgb.b * 0.85 + rgb.g * 0.12);\n"
    "      rgb = mix(rgb, clamp(redMail, 0.0, 1.0), isGreen);\n"
    "    }\n"
    "  }\n"
    "  // Subtle bottom grounding so boots sit naturally into the soft shadow.\n"
    "  float footFade = smoothstep(0.82, 1.0, fract(vUv.y * 3.0));\n"
    "  rgb *= (1.0 - 0.06 * footFade);\n"
    "  FragColor = vec4(clamp(rgb, 0.0, 1.0) * uBrightness, tex.a);\n"
    "}\n";

static bool TryConvertSheetToIndexed(const unsigned char *rgba, int w, int h,
                                     const HdCommonSheetSpec *spec,
                                     uint8_t *out_idx) {
  int n = w * h;
  uint8_t base_offset = spec->high_3bit ? 8 : 0;
  for (int i = 0; i < n; i++) {
    uint8_t r = rgba[i * 4 + 0];
    uint8_t g = rgba[i * 4 + 1];
    uint8_t b = rgba[i * 4 + 2];
    uint8_t a = rgba[i * 4 + 3];
    if (a < 128) {
      out_idx[i] = 0;
      continue;
    }
    uint8_t found = 0;
    for (int k = 0; k < 7; k++) {
      if (r == spec->canon_rgb[k][0] &&
          g == spec->canon_rgb[k][1] &&
          b == spec->canon_rgb[k][2]) {
        found = (uint8_t)(base_offset + k + 1);
        break;
      }
    }
    if (found == 0) {
      return false;
    }
    out_idx[i] = found;
  }
  return true;
}

void HdSprite_GlInit(bool opengl_es) {
  HdSprite_GlDestroy();
  g_spr_gl.opengl_es = opengl_es;
  memset(g_spr_gl.common_slot_by_id, -1, sizeof(g_spr_gl.common_slot_by_id));
  if (!opengl_es) return;

  g_spr_gl.prog = LinkProgram(kSpriteVsEs, kSpriteFsEs);
  if (!g_spr_gl.prog) {
    HdSprite_GlDestroy();
    return;
  }
  g_spr_gl.u_sheet_tex = glGetUniformLocation(g_spr_gl.prog, "uSheetTex");
  g_spr_gl.u_vis_mask_tex = glGetUniformLocation(g_spr_gl.prog, "uVisMaskTex");
  g_spr_gl.u_common_mask_tex = glGetUniformLocation(g_spr_gl.prog, "uCommonMaskTex");
  g_spr_gl.u_cgram_tex = glGetUniformLocation(g_spr_gl.prog, "uCgramTex");
  g_spr_gl.u_snes_size = glGetUniformLocation(g_spr_gl.prog, "uSnesSize");
  g_spr_gl.u_pass_mode = glGetUniformLocation(g_spr_gl.prog, "uPassMode");
  g_spr_gl.u_tunic_tier = glGetUniformLocation(g_spr_gl.prog, "uTunicTier");
  g_spr_gl.u_brightness = glGetUniformLocation(g_spr_gl.prog, "uBrightness");
  g_spr_gl.u_shadow_params = glGetUniformLocation(g_spr_gl.prog, "uShadowParams");
  g_spr_gl.u_shadow_alpha = glGetUniformLocation(g_spr_gl.prog, "uShadowAlpha");
  g_spr_gl.u_common_owner_id = glGetUniformLocation(g_spr_gl.prog, "uCommonOwnerId");
  g_spr_gl.u_common_palette = glGetUniformLocation(g_spr_gl.prog, "uCommonPalette");

  // 1) Load 4x HD Link core sheet (optional: common sprites still work if absent).
  const char *link_path = "hd-pack/sprites/link/link_core.png";
  int w = 0, h = 0, ch = 0;
  unsigned char *pix = stbi_load(link_path, &w, &h, &ch, 4);
  if (pix && w == kHdLinkSheetW && h == kHdLinkSheetH) {
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glGenTextures(1, &g_spr_gl.sheet_tex);
    glBindTexture(GL_TEXTURE_2D, g_spr_gl.sheet_tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pix);
    g_spr_gl.link_ready = true;
  } else {
    HD_SPR_LOGW("HD Link sprite sheet unavailable or invalid: %s (%dx%d, expected %dx%d)",
                link_path, w, h, kHdLinkSheetW, kHdLinkSheetH);
  }
  if (pix) stbi_image_free(pix);

  // 2) Load 4x HD common sprite sheets (Scale2x indexed CGRAM or custom full-RGBA).
  int loaded_common = 0;
  uint8_t *idx_buf = (uint8_t *)malloc((size_t)kHdCommonSheetW * (size_t)kHdCommonSheetH);
  for (int i = 0; i < kCommonSheetSpecCount; i++) {
    const HdCommonSheetSpec *spec = &kCommonSheetSpecs[i];
    int cw = 0, ch_h = 0, ccomp = 0;
    unsigned char *cpix = stbi_load(spec->path, &cw, &ch_h, &ccomp, 4);
    if (!cpix || cw != kHdCommonSheetW || ch_h != kHdCommonSheetH) {
      HD_SPR_LOGW("HD common sprite sheet unavailable or invalid: %s (%dx%d)",
                  spec->path, cw, ch_h);
      if (cpix) stbi_image_free(cpix);
      continue;
    }
    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    bool indexed = idx_buf != NULL &&
                   TryConvertSheetToIndexed(cpix, cw, ch_h, spec, idx_buf);
    if (indexed) {
      glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
      glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, cw, ch_h, 0, GL_RED, GL_UNSIGNED_BYTE, idx_buf);
      glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    } else {
      glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, cw, ch_h, 0, GL_RGBA, GL_UNSIGNED_BYTE, cpix);
    }
    stbi_image_free(cpix);
    g_spr_gl.common_sheets[i].tex = tex;
    g_spr_gl.common_sheets[i].loaded = true;
    g_spr_gl.common_sheets[i].indexed = indexed;
    g_spr_gl.common_slot_by_id[spec->spr_gfx_id] = (int8_t)i;
    loaded_common++;
  }
  free(idx_buf);
  g_spr_gl.common_ready = (loaded_common > 0);

  if (!g_spr_gl.link_ready && !g_spr_gl.common_ready) {
    HdSprite_GlDestroy();
    return;
  }

  glGenTextures(1, &g_spr_gl.mask_tex);
  glBindTexture(GL_TEXTURE_2D, g_spr_gl.mask_tex);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  glGenTextures(1, &g_spr_gl.common_mask_tex);
  glBindTexture(GL_TEXTURE_2D, g_spr_gl.common_mask_tex);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  glGenTextures(1, &g_spr_gl.cgram_tex);
  glBindTexture(GL_TEXTURE_2D, g_spr_gl.cgram_tex);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 16, 8, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);

  glGenVertexArrays(1, &g_spr_gl.vao);
  glGenBuffers(1, &g_spr_gl.vbo);
  glBindVertexArray(g_spr_gl.vao);
  glBindBuffer(GL_ARRAY_BUFFER, g_spr_gl.vbo);
  glBufferData(GL_ARRAY_BUFFER, 4 * 6 * sizeof(float), NULL, GL_DYNAMIC_DRAW);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(2 * sizeof(float)));
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(4 * sizeof(float)));
  glEnableVertexAttribArray(2);
  glBindVertexArray(0);

  g_spr_gl.ready = true;
  HD_SPR_LOGI("HD sprite layer ready (link=%d, common_sheets=%d/%d, PPU occlusion + dynamic CGRAM enabled)",
              g_spr_gl.link_ready ? 1 : 0, loaded_common, kCommonSheetSpecCount);
}

void HdSprite_GlDestroy(void) {
  if (g_spr_gl.sheet_tex) glDeleteTextures(1, &g_spr_gl.sheet_tex);
  if (g_spr_gl.mask_tex) glDeleteTextures(1, &g_spr_gl.mask_tex);
  if (g_spr_gl.common_mask_tex) glDeleteTextures(1, &g_spr_gl.common_mask_tex);
  if (g_spr_gl.cgram_tex) glDeleteTextures(1, &g_spr_gl.cgram_tex);
  for (int i = 0; i < kCommonSheetSpecCount; i++) {
    if (g_spr_gl.common_sheets[i].tex) {
      glDeleteTextures(1, &g_spr_gl.common_sheets[i].tex);
    }
  }
  if (g_spr_gl.prog) glDeleteProgram(g_spr_gl.prog);
  if (g_spr_gl.vao) glDeleteVertexArrays(1, &g_spr_gl.vao);
  if (g_spr_gl.vbo) glDeleteBuffers(1, &g_spr_gl.vbo);
  memset(&g_spr_gl, 0, sizeof(g_spr_gl));
  memset(g_spr_gl.common_slot_by_id, -1, sizeof(g_spr_gl.common_slot_by_id));
  free(g_vis_mask);
  free(g_common_vis_mask);
  g_vis_mask = NULL;
  g_common_vis_mask = NULL;
  g_mask_w = 0;
  g_mask_h = 0;
  g_mask_dirty = false;
  g_common_mask_dirty = false;
  g_cgram_dirty = false;
  g_link_state.active = false;
  g_common_sprite_count = 0;
  memset(g_oam_common_slot, 0, sizeof(g_oam_common_slot));
  g_line_has_link = false;
  g_line_has_common = false;
  g_composited_post_xbr = false;
}

static void UploadQuad(float sx0, float sy0, float sx1, float sy1,
                       float u0, float v0, float u1, float v1,
                       int snes_w, int snes_h, bool flip_y) {
  float sw = (float)(snes_w > 0 ? snes_w : 256);
  float sh = (float)(snes_h > 0 ? snes_h : 224);
  float x0 = (sx0 / sw) * 2.0f - 1.0f;
  float x1 = (sx1 / sw) * 2.0f - 1.0f;
  float y0 = flip_y ? ((sy0 / sh) * 2.0f - 1.0f) : (1.0f - (sy0 / sh) * 2.0f);
  float y1 = flip_y ? ((sy1 / sh) * 2.0f - 1.0f) : (1.0f - (sy1 / sh) * 2.0f);

  const float verts[4 * 6] = {
    x0, y0, u0, v0, sx0, sy0,
    x0, y1, u0, v1, sx0, sy1,
    x1, y0, u1, v0, sx1, sy0,
    x1, y1, u1, v1, sx1, sy1,
  };
  glBindBuffer(GL_ARRAY_BUFFER, g_spr_gl.vbo);
  glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(verts), verts);
}

static void RenderSpritePasses(int vp_x, int vp_y, int vp_w, int vp_h,
                               bool post_xbr_mode) {
  const HdLinkFrameState *st = &g_link_state;
  bool link_active = HdSprite_IsLinkActive() && g_vis_mask != NULL;
  bool common_active = HdSprite_HasCommonSprites() && g_common_vis_mask != NULL;
  if (!g_spr_gl.ready || (!link_active && !common_active) ||
      g_mask_w <= 0 || g_mask_h <= 0) {
    return;
  }

  GLint prev_fbo = 0, prev_vao = 0, prev_vbo = 0, prev_prog = 0;
  GLint prev_active_tex = GL_TEXTURE0;
  GLboolean prev_blend = glIsEnabled(GL_BLEND);

  glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prev_fbo);
  glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &prev_vao);
  glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &prev_vbo);
  glGetIntegerv(GL_CURRENT_PROGRAM, &prev_prog);
  glGetIntegerv(GL_ACTIVE_TEXTURE, &prev_active_tex);

  if (link_active) {
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, g_spr_gl.mask_tex);
    if (g_mask_dirty) {
      glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
      if (g_spr_gl.mask_tex_w == g_mask_w && g_spr_gl.mask_tex_h == g_mask_h) {
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, g_mask_w, g_mask_h,
                        GL_RED, GL_UNSIGNED_BYTE, g_vis_mask);
      } else {
        g_spr_gl.mask_tex_w = g_mask_w;
        g_spr_gl.mask_tex_h = g_mask_h;
        glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, g_mask_w, g_mask_h, 0,
                     GL_RED, GL_UNSIGNED_BYTE, g_vis_mask);
      }
      glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
      g_mask_dirty = false;
    }
  }

  if (common_active) {
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, g_spr_gl.common_mask_tex);
    if (g_common_mask_dirty) {
      glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
      if (g_spr_gl.common_mask_tex_w == g_mask_w &&
          g_spr_gl.common_mask_tex_h == g_mask_h) {
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, g_mask_w, g_mask_h,
                        GL_RED, GL_UNSIGNED_BYTE, g_common_vis_mask);
      } else {
        g_spr_gl.common_mask_tex_w = g_mask_w;
        g_spr_gl.common_mask_tex_h = g_mask_h;
        glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, g_mask_w, g_mask_h, 0,
                     GL_RED, GL_UNSIGNED_BYTE, g_common_vis_mask);
      }
      glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
      g_common_mask_dirty = false;
    }

    glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D, g_spr_gl.cgram_tex);
    if (g_cgram_dirty) {
      glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
      glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 16, 8,
                      GL_RGBA, GL_UNSIGNED_BYTE, g_cgram_rgba);
      g_cgram_dirty = false;
    }
  }

  glActiveTexture(GL_TEXTURE0);

  if (!post_xbr_mode) {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
  }
  glViewport(vp_x, vp_y, vp_w, vp_h);
  glEnable(GL_BLEND);
  if (post_xbr_mode) {
    // Match HdTile_GlRenderPostXbr: write HD RGB into pre-lighting FBO and
    // drive alpha toward 0 so lighting.glsl skips mixing raw OrigTexture.
    glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA,
                        GL_ZERO, GL_ONE_MINUS_SRC_ALPHA);
  } else {
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  }
  glDisable(GL_DEPTH_TEST);
  glDisable(GL_SCISSOR_TEST);

  glUseProgram(g_spr_gl.prog);
  glUniform1i(g_spr_gl.u_sheet_tex, 0);
  glUniform1i(g_spr_gl.u_vis_mask_tex, 1);
  glUniform1i(g_spr_gl.u_common_mask_tex, 2);
  glUniform1i(g_spr_gl.u_cgram_tex, 3);
  glUniform2i(g_spr_gl.u_snes_size, g_mask_w, g_mask_h);

  glBindVertexArray(g_spr_gl.vao);

  // 1) Link soft elliptical ground shadow at (shadow_x, shadow_y).
  if (link_active && st->has_shadow) {
    float scale = 1.0f - st->lift_z * 0.02f;
    if (scale < 0.55f) scale = 0.55f;
    if (scale > 1.0f) scale = 1.0f;
    float rx = 7.5f * scale;
    float ry = 3.8f * scale;
    float alpha = 0.36f * scale;
    glUniform1i(g_spr_gl.u_pass_mode, 0);
    glUniform1f(g_spr_gl.u_brightness, st->brightness);
    glUniform4f(g_spr_gl.u_shadow_params,
                st->shadow_x, st->shadow_y, 1.0f / rx, 1.0f / ry);
    glUniform1f(g_spr_gl.u_shadow_alpha, alpha);
    UploadQuad(st->shadow_x - rx - 1.0f, st->shadow_y - ry - 1.0f,
               st->shadow_x + rx + 1.0f, st->shadow_y + ry + 1.0f,
               0.0f, 0.0f, 1.0f, 1.0f,
               g_mask_w, g_mask_h, post_xbr_mode);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
  }

  // 2) Batched 4x HD Common Sprites (soldiers, drops, pot/bush effects, villagers).
  if (common_active) {
    glUniform1f(g_spr_gl.u_brightness, g_common_brightness);
    GLuint bound_tex = 0;
    for (int i = 0; i < g_common_sprite_count; i++) {
      const HdCommonSpriteEntry *e = &g_common_sprites[i];
      int8_t slot = g_spr_gl.common_slot_by_id[e->spr_gfx_id];
      if (slot < 0) continue;
      const HdCommonSheetGl *sheet = &g_spr_gl.common_sheets[slot];
      if (!sheet->loaded) continue;
      if (sheet->tex != bound_tex) {
        glBindTexture(GL_TEXTURE_2D, sheet->tex);
        bound_tex = sheet->tex;
      }
      glUniform1i(g_spr_gl.u_pass_mode, sheet->indexed ? 2 : 3);
      glUniform1i(g_spr_gl.u_common_owner_id, (int)e->oam_idx + 1);
      glUniform1i(g_spr_gl.u_common_palette, (int)e->palette);
      float u0 = 0.0f, v0 = 0.0f, u1 = 1.0f, v1 = 1.0f;
      HdSprite_SelectCommonTileUv(e->local_tile, e->size, e->flip_h, e->flip_v,
                                  &u0, &v0, &u1, &v1);
      float sx0 = (float)e->screen_x;
      float sy0 = (float)e->screen_y;
      float sx1 = sx0 + (float)e->size;
      float sy1 = sy0 + (float)e->size;
      UploadQuad(sx0, sy0, sx1, sy1, u0, v0, u1, v1,
                 g_mask_w, g_mask_h, post_xbr_mode);
      glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }
  }

  // 3) 4x HD Link sprite quad anchored at (screen_x, screen_y).
  if (link_active) {
    glBindTexture(GL_TEXTURE_2D, g_spr_gl.sheet_tex);
    float u0 = 0.0f, v0 = 0.0f, u1 = 1.0f, v1 = 1.0f;
    HdSprite_SelectCellUv(st->pose_row, st->pose_col, st->flip_h,
                          &u0, &v0, &u1, &v1);
    float sx0 = st->screen_x - kHdLinkAnchorOffsetX;
    float sy0 = st->screen_y - kHdLinkAnchorOffsetY;
    float sx1 = sx0 + kHdLinkSnesCellW;
    float sy1 = sy0 + kHdLinkSnesCellH;
    glUniform1i(g_spr_gl.u_pass_mode, 1);
    glUniform1i(g_spr_gl.u_tunic_tier, (int)st->tunic_tier);
    glUniform1f(g_spr_gl.u_brightness, st->brightness);
    UploadQuad(sx0, sy0, sx1, sy1, u0, v0, u1, v1,
               g_mask_w, g_mask_h, post_xbr_mode);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
  }

  glBindVertexArray((GLuint)prev_vao);
  glBindBuffer(GL_ARRAY_BUFFER, (GLuint)prev_vbo);
  glUseProgram((GLuint)prev_prog);
  if (!prev_blend) glDisable(GL_BLEND);
  glActiveTexture((GLenum)prev_active_tex);
  if (!post_xbr_mode) {
    glBindFramebuffer(GL_FRAMEBUFFER, (GLuint)prev_fbo);
  }
}

bool HdSprite_GlRenderPostXbr(int fbo_w, int fbo_h) {
  if (!g_spr_gl.ready || !HdSprite_IsAnyActive() ||
      g_mask_w <= 0 || g_mask_h <= 0 || fbo_w <= 0 || fbo_h <= 0) {
    return false;
  }
  RenderSpritePasses(0, 0, fbo_w, fbo_h, true);
  g_composited_post_xbr = true;
  return true;
}

void HdSprite_GlRender(int drawable_w, int drawable_h,
                       int vp_x, int vp_y, int vp_w, int vp_h) {
  (void)drawable_w;
  (void)drawable_h;
  if (g_composited_post_xbr) return;
  if (!g_spr_gl.ready || !HdSprite_IsAnyActive() ||
      g_mask_w <= 0 || g_mask_h <= 0 || vp_w <= 0 || vp_h <= 0) {
    return;
  }
  RenderSpritePasses(vp_x, vp_y, vp_w, vp_h, false);
}

#endif  // HD_SPRITE_NO_GL
