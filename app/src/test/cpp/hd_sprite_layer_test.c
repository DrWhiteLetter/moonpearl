// Host unit tests for hd_sprite_layer.c (pose mapping across all 4 directions
// x Idle/WalkA/WalkB/Carry + flip_h, widescreen coordinate projection, custom
// ZSPR override fallback, uncovered pose fallbacks, tunic/shield tier
// propagation, OAM slot classification, UV cell math, and per-pixel occlusion
// mask resolution).
//
// Compile & run (from moonpearl/):
//   cc -std=c11 -Wall -Wextra -Werror -DHD_SPRITE_NO_GL -Iapp/src/main/cpp \
//     app/src/main/cpp/hd_sprite_layer.c app/src/test/cpp/hd_sprite_layer_test.c -lm \
//     -o /tmp/hd_sprite_layer_test && /tmp/hd_sprite_layer_test

#include "hd_sprite_layer.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static void AssertNear(float actual, float expected, float eps, const char *label) {
  if (fabsf(actual - expected) > eps) {
    fprintf(stderr, "FAIL %s: expected %.6f, got %.6f\n", label, expected, actual);
    assert(0);
  }
}

static HdLinkPoseInput MakeValidBaseInput(void) {
  HdLinkPoseInput in;
  memset(&in, 0, sizeof(in));
  in.enabled = true;
  in.custom_zspr = false;
  in.asset_ready = true;
  in.main_mod = 9;          // overworld
  in.sub_mod = 0;           // active gameplay
  in.saved_mod = 9;
  in.inidisp = 0x0f;        // full brightness, no force blank
  in.player_state = 0;      // kPlayerState_Ground
  in.pose_yt = 0;           // standard idle/walk
  in.direction_facing = 2;  // Down
  in.anim_step = 0;         // Idle
  in.link_x = 120;
  in.link_y = 100;
  in.link_z = 0;
  in.bg2_hofs = 20;
  in.bg2_vofs = 10;
  in.extra_lr = 70;         // widescreen 396x224
  in.snes_w = 396;
  in.snes_h = 224;
  in.armor = 0;
  in.shield = 1;
  in.body_oam_first = 105;
  in.body_oam_last = 106;
  in.shadow_oam_first = 110;
  in.shadow_oam_last = 111;
  in.has_shadow = true;
  return in;
}

static void TestPoseMappingAllDirectionsAndActions(void) {
  const struct {
    uint8_t dir;
    uint8_t exp_row;
    bool exp_flip;
    float exp_sh_dx;
    float exp_sh_dy;
  } dirs[] = {
    {2, kHdLinkRow_Down, false,  0.0f, 20.0f},  // Down
    {0, kHdLinkRow_Up,   false,  0.0f, 20.0f},  // Up
    {6, kHdLinkRow_Side, false,  1.0f, 21.0f},  // Right
    {4, kHdLinkRow_Side, true,  -1.0f, 21.0f},  // Left (mirrors Side)
  };
  const struct {
    uint8_t yt;
    uint8_t anim_step;
    uint8_t state_bits;
    uint8_t pick_throw;
    uint8_t exp_col;
  } poses[] = {
    { 0, 0, 0x00, 0, kHdLinkCol_Idle},
    { 0, 1, 0x00, 0, kHdLinkCol_WalkA},
    { 0, 4, 0x00, 0, kHdLinkCol_WalkA},
    { 0, 5, 0x00, 0, kHdLinkCol_WalkB},
    { 0, 8, 0x00, 0, kHdLinkCol_WalkB},
    {13, 0, 0x80, 0, kHdLinkCol_Carry},
    {13, 3, 0x80, 0, kHdLinkCol_Carry},
  };

  for (size_t d = 0; d < sizeof(dirs) / sizeof(dirs[0]); d++) {
    for (size_t p = 0; p < sizeof(poses) / sizeof(poses[0]); p++) {
      HdLinkPoseInput in = MakeValidBaseInput();
      in.direction_facing = dirs[d].dir;
      in.pose_yt = poses[p].yt;
      in.anim_step = poses[p].anim_step;
      in.state_bits = poses[p].state_bits;
      in.pick_throw_state = poses[p].pick_throw;
      if (poses[p].exp_col == kHdLinkCol_Carry) {
        in.player_state = 24;  // kPlayerState_HoldingBigRock
      }

      HdLinkFrameState st;
      HdSprite_BuildLinkState(&in, &st);
      assert(st.active);
      assert(st.pose_row == dirs[d].exp_row);
      assert(st.pose_col == poses[p].exp_col);
      assert(st.flip_h == dirs[d].exp_flip);

      // base_x = (120 - 20) + 70 = 170 -> center = 178
      // base_y = (100 - 10) = 90 -> feet = 114
      AssertNear(st.screen_x, 178.0f, 1e-5f, "screen_x");
      AssertNear(st.screen_y, 114.0f, 1e-5f, "screen_y");
      AssertNear(st.shadow_x, 178.0f + dirs[d].exp_sh_dx, 1e-5f, "shadow_x");
      AssertNear(st.shadow_y, 90.0f + dirs[d].exp_sh_dy, 1e-5f, "shadow_y");
      AssertNear(st.lift_z, 0.0f, 1e-5f, "lift_z");
    }
  }

  // Vertical jump lift affects screen_y but NOT shadow_y.
  HdLinkPoseInput lift = MakeValidBaseInput();
  lift.link_z = 9;
  HdLinkFrameState st;
  HdSprite_BuildLinkState(&lift, &st);
  assert(st.active);
  AssertNear(st.screen_y, 105.0f, 1e-5f, "lifted screen_y");
  AssertNear(st.shadow_y, 110.0f, 1e-5f, "grounded shadow_y");
  AssertNear(st.lift_z, 9.0f, 1e-5f, "lift_z");

  // Tall grass / shallow water (yt=10) keeps foot ripples visible (has_shadow=false).
  HdLinkPoseInput grass = MakeValidBaseInput();
  grass.pose_yt = 10;
  grass.draw_ripples_or_grass = 1;
  grass.anim_step = 4;
  HdSprite_BuildLinkState(&grass, &st);
  assert(st.active);
  assert(st.pose_col == kHdLinkCol_WalkB);
  assert(!st.has_shadow);
  assert(st.shadow_oam_first == 0xff && st.shadow_oam_last == 0xff);
}

static void TestZsprAndAssetFallbacks(void) {
  HdLinkFrameState st;

  // Custom ZSPR active -> inactive (100% untouched SNES/ZSPR path).
  HdLinkPoseInput zspr = MakeValidBaseInput();
  zspr.custom_zspr = true;
  HdSprite_BuildLinkState(&zspr, &st);
  assert(!st.active);

  // Disabled or missing sprite sheet -> inactive.
  HdLinkPoseInput dis = MakeValidBaseInput();
  dis.enabled = false;
  HdSprite_BuildLinkState(&dis, &st);
  assert(!st.active);

  HdLinkPoseInput missing = MakeValidBaseInput();
  missing.asset_ready = false;
  HdSprite_BuildLinkState(&missing, &st);
  assert(!st.active);
}

static void TestUncoveredPoseFallbacks(void) {
  HdLinkFrameState st;

  // Bunny (both player_state and mirror flag).
  HdLinkPoseInput in = MakeValidBaseInput();
  in.is_bunny = 1;
  HdSprite_BuildLinkState(&in, &st);
  assert(!st.active);

  in = MakeValidBaseInput();
  in.player_state = 23;  // kPlayerState_PermaBunny
  in.pose_yt = 0x21;
  HdSprite_BuildLinkState(&in, &st);
  assert(!st.active);

  // Swimming.
  in = MakeValidBaseInput();
  in.player_state = 4;   // kPlayerState_Swimming
  in.pose_yt = 0x11;
  HdSprite_BuildLinkState(&in, &st);
  assert(!st.active);

  // Sleeping in bed.
  in = MakeValidBaseInput();
  in.player_state = 22;  // kPlayerState_AsleepInBed
  in.pose_yt = 0x1f;
  HdSprite_BuildLinkState(&in, &st);
  assert(!st.active);

  // Falling into pit, hookshot, sword swing, blink-off, transitions, force-blank.
  in = MakeValidBaseInput();
  in.player_state = 1;   // kPlayerState_FallingIntoHole
  HdSprite_BuildLinkState(&in, &st);
  assert(!st.active);

  in = MakeValidBaseInput();
  in.player_state = 19;  // kPlayerState_Hookshot
  HdSprite_BuildLinkState(&in, &st);
  assert(!st.active);

  in = MakeValidBaseInput();
  in.pose_yt = 0x27;     // sword swing
  HdSprite_BuildLinkState(&in, &st);
  assert(!st.active);

  in = MakeValidBaseInput();
  in.pose_yt = 13;
  in.state_bits = 0x80;
  in.pick_throw_state = 1;  // lifting bend-down
  HdSprite_BuildLinkState(&in, &st);
  assert(!st.active);

  in = MakeValidBaseInput();
  in.hidden = true;      // blinking off / invisible / doorway
  HdSprite_BuildLinkState(&in, &st);
  assert(!st.active);

  in = MakeValidBaseInput();
  in.sub_mod = 1;        // room transition
  HdSprite_BuildLinkState(&in, &st);
  assert(!st.active);

  in = MakeValidBaseInput();
  in.main_mod = 14;
  in.sub_mod = 1;        // pause inventory
  HdSprite_BuildLinkState(&in, &st);
  assert(!st.active);

  in = MakeValidBaseInput();
  in.main_mod = 14;
  in.sub_mod = 2;        // dialogue overlay over gameplay -> stays active!
  in.saved_mod = 9;
  HdSprite_BuildLinkState(&in, &st);
  assert(st.active);

  in = MakeValidBaseInput();
  in.inidisp = 0x8f;     // force blank
  HdSprite_BuildLinkState(&in, &st);
  assert(!st.active);
}

static void TestTunicAndShieldTierPropagation(void) {
  HdLinkFrameState st;
  for (uint8_t armor = 0; armor <= 3; armor++) {
    HdLinkPoseInput in = MakeValidBaseInput();
    in.armor = armor;
    HdSprite_BuildLinkState(&in, &st);
    assert(st.active);
    assert(st.tunic_tier == (armor >= 2 ? 2 : armor));
  }
  for (uint8_t shield = 0; shield <= 4; shield++) {
    HdLinkPoseInput in = MakeValidBaseInput();
    in.shield = shield;
    HdSprite_BuildLinkState(&in, &st);
    assert(st.active);
    assert(st.shield_tier == (shield >= 3 ? 3 : shield));
  }
}

static void TestOamClassificationUvAndMaskResolution(void) {
  HdLinkPoseInput in = MakeValidBaseInput();
  HdSprite_SetEnabled(true);
  HdSprite_SetLinkState(&in);
  assert(HdSprite_IsLinkActive());

  const HdLinkFrameState *st = HdSprite_GetLinkState();
  uint8_t tag = 0;
  assert(HdSprite_ClassifyOamSlot(st, 105, &tag) && tag == kHdSpriteTag_Body);
  assert(HdSprite_ClassifyOamSlot(st, 106, &tag) && tag == kHdSpriteTag_Body);
  assert(HdSprite_ClassifyOamSlot(st, 110, &tag) && tag == kHdSpriteTag_Shadow);
  assert(HdSprite_ClassifyOamSlot(st, 111, &tag) && tag == kHdSpriteTag_Shadow);
  // Sword (102..104) and shield (107..109) MUST stay dynamic (not classified).
  assert(!HdSprite_ClassifyOamSlot(st, 102, &tag) && tag == kHdSpriteTag_None);
  assert(!HdSprite_ClassifyOamSlot(st, 108, &tag) && tag == kHdSpriteTag_None);

  // UV cell math for Side row (2), WalkB col (2), H-flipped vs normal.
  float u0, v0, u1, v1;
  HdSprite_SelectCellUv(kHdLinkRow_Side, kHdLinkCol_WalkB, false, &u0, &v0, &u1, &v1);
  assert(u0 < u1 && v0 < v1);
  AssertNear(u0, 256.5f / 512.0f, 1e-6f, "uv u0");
  AssertNear(u1, 383.5f / 512.0f, 1e-6f, "uv u1");
  AssertNear(v0, 256.5f / 384.0f, 1e-6f, "uv v0");
  AssertNear(v1, 383.5f / 384.0f, 1e-6f, "uv v1");

  float fu0, fv0, fu1, fv1;
  HdSprite_SelectCellUv(kHdLinkRow_Side, kHdLinkCol_WalkB, true, &fu0, &fv0, &fu1, &fv1);
  AssertNear(fu0, u1, 1e-6f, "flip u0");
  AssertNear(fu1, u0, 1e-6f, "flip u1");
  AssertNear(fv0, v0, 1e-6f, "flip v0");
  AssertNear(fv1, v1, 1e-6f, "flip v1");

  // Per-pixel PPU occlusion mask resolution.
  HdSprite_PrepareMask(32, 8);
  HdSprite_BeginLine(3);
  uint16_t bg_buf[kHdSpriteLineBufSize];
  memset(bg_buf, 0, sizeof(bg_buf));
  // Visible body pixel (z=0xA000 > bg=0x7000) at bx=10 -> screen x=2.
  bg_buf[10] = 0x7000;
  assert(HdSprite_TryConsumeOamPixel(105, 10, 0xA000));
  // Occluded body pixel behind BG tree (z=0x6000 <= bg=0xC000) at bx=11 -> screen x=3.
  bg_buf[11] = 0xC000;
  assert(HdSprite_TryConsumeOamPixel(105, 11, 0x6000));
  // Occluded body pixel behind higher-priority sprite at bx=12 -> screen x=4.
  HdSprite_MarkLineSpriteOccluded(106, 12);
  // Visible shadow pixel at bx=13 -> screen x=5.
  bg_buf[13] = 0x7000;
  assert(HdSprite_TryConsumeOamPixel(110, 13, 0xA000));
  // Sword slot (102) MUST NOT be consumed.
  assert(!HdSprite_TryConsumeOamPixel(102, 14, 0xA000));
  assert(HdSprite_IsLineOccupiedByBody(10));
  assert(!HdSprite_IsLineOccupiedByBody(13));
  HdSprite_ResolveLineMask(3, 32, 8, bg_buf);

  int mw = 0, mh = 0;
  const uint8_t *mask = HdSprite_GetVisMask(&mw, &mh);
  assert(mask != NULL && mw == 32 && mh == 8);
  assert(mask[3 * 32 + 2] == kHdSpriteMask_BodyVisible);
  assert(mask[3 * 32 + 3] == kHdSpriteMask_BodyOccluded);
  assert(mask[3 * 32 + 4] == kHdSpriteMask_BodyOccluded);
  assert(mask[3 * 32 + 5] == kHdSpriteMask_ShadowVisible);
  assert(mask[3 * 32 + 6] == kHdSpriteMask_None);

  HdSprite_BeginFrame();
  assert(!HdSprite_IsLinkActive());
}

static void TestLiveToggleAndZsprFallback(void) {
  HdLinkPoseInput in = MakeValidBaseInput();
  HdSprite_SetEnabled(true);
  assert(HdSprite_IsEnabled());
  HdSprite_BeginFrame();
  HdSprite_SetLinkState(&in);
  assert(HdSprite_IsLinkActive());

  // Toggling OFF disables HD Link immediately; toggling back ON while paused restores it.
  HdSprite_SetEnabled(false);
  assert(!HdSprite_IsEnabled());
  assert(!HdSprite_IsLinkActive());

  HdSprite_SetEnabled(true);
  assert(HdSprite_IsEnabled());
  assert(HdSprite_IsLinkActive());

  // Custom ZSPR still takes precedence even when HD Characters toggle is ON.
  in.custom_zspr = true;
  HdSprite_SetLinkState(&in);
  assert(!HdSprite_IsLinkActive());
  HdSprite_SetEnabled(false);
  HdSprite_SetEnabled(true);
  assert(!HdSprite_IsLinkActive());

  HdSprite_BeginFrame();
  assert(!HdSprite_IsLinkActive());
}

static void SetOamEntry(uint16_t *oam, int oam_idx, int x, int y,
                        uint16_t tile9, uint8_t palette, uint8_t prio,
                        bool flip_h, bool flip_v, bool large) {
  int idx = oam_idx * 2;
  uint8_t x_lo = (uint8_t)(x & 0xff);
  uint8_t y_lo = (uint8_t)(y & 0xff);
  oam[idx] = (uint16_t)x_lo | ((uint16_t)y_lo << 8);
  uint16_t oam1 = (tile9 & 0x1ff) |
                  ((uint16_t)(palette & 7) << 9) |
                  ((uint16_t)(prio & 3) << 12) |
                  (flip_h ? 0x4000 : 0) |
                  (flip_v ? 0x8000 : 0);
  oam[idx + 1] = oam1;
  uint16_t hi_bits = ((x < 0 || x >= 256) ? 1 : 0) | (large ? 2 : 0);
  int word_idx = 0x100 + (idx >> 4);
  int shift = idx & 15;
  oam[word_idx] = (uint16_t)((oam[word_idx] & ~(3u << shift)) | (hi_bits << shift));
}

static void TestCommonSpriteSheetLookupAndBank0Safety(void) {
  const uint8_t loaded_ids[] = {0, 1, 6, 7, 19, 70, 71, 72, 73, 74, 80, 81};
  for (size_t i = 0; i < sizeof(loaded_ids); i++) {
    assert(HdSprite_HasCommonSheet(loaded_ids[i]));
  }
  const uint8_t unloaded_ids[] = {12, 23, 28, 75, 99, 255};
  for (size_t i = 0; i < sizeof(unloaded_ids); i++) {
    assert(!HdSprite_HasCommonSheet(unloaded_ids[i]));
  }

  // Bank 0 dynamic slots (Link/sword/shield/tools) must never match.
  assert(!HdSprite_IsBank0StaticTile(0x00, 16));
  assert(!HdSprite_IsBank0StaticTile(0x08, 8));
  assert(!HdSprite_IsBank0StaticTile(0x24, 16));
  assert(!HdSprite_IsBank0StaticTile(0x32, 8));
  // Bank 0 static item slots match cleanly.
  assert(HdSprite_IsBank0StaticTile(0x26, 8));
  assert(HdSprite_IsBank0StaticTile(0x3F, 8));
  assert(HdSprite_IsBank0StaticTile(0x26, 16));
  assert(!HdSprite_IsBank0StaticTile(0x2F, 16));  // wraps past row end

  // Common tile UV math (16x16 at local_tile=0x12 => col 2, row 1).
  float u0, v0, u1, v1;
  HdSprite_SelectCommonTileUv(0x12, 16, false, false, &u0, &v0, &u1, &v1);
  AssertNear(u0, 64.0f / 512.0f, 1e-6f, "common u0");
  AssertNear(u1, 128.0f / 512.0f, 1e-6f, "common u1");
  AssertNear(v0, 32.0f / 128.0f, 1e-6f, "common v0");
  AssertNear(v1, 96.0f / 128.0f, 1e-6f, "common v1");

  float fu0, fv0, fu1, fv1;
  HdSprite_SelectCommonTileUv(0x12, 16, true, true, &fu0, &fv0, &fu1, &fv1);
  AssertNear(fu0, u1, 1e-6f, "common flip u0");
  AssertNear(fu1, u0, 1e-6f, "common flip u1");
  AssertNear(fv0, v1, 1e-6f, "common flip v0");
  AssertNear(fv1, v0, 1e-6f, "common flip v1");
}

static void TestCommonMultiSpriteBatchingAndDialogue(void) {
  uint16_t oam[272];
  memset(oam, 0, sizeof(oam));
  for (int i = 0; i < 128; i++) {
    oam[i * 2] = 0xf000;  // hidden by default
  }
  uint16_t cgram[256];
  memset(cgram, 0, sizeof(cgram));
  cgram[128 + 1] = 0x7fff;

  // Populate multiple simultaneous characters + drops + unloaded fallback.
  SetOamEntry(oam, 10, 80, 60, 0x100 + 0x02, 3, 2, false, false, true);  // Green guard (bank 4 = 19)
  SetOamEntry(oam, 12, 96, 60, 0x140 + 0x04, 2, 2, true,  false, true);  // Soldier body (bank 5 = 73)
  SetOamEntry(oam, 20, 40, 100, 0x080 + 0x0A, 1, 2, false, false, false); // Heart drop (bank 2 = 6)
  SetOamEntry(oam, 22, 52, 100, 0x040 + 0x06, 3, 2, false, false, false); // Rupee drop (bank 1 = 1)
  SetOamEntry(oam, 30, 140, 80, 0x180 + 0x00, 4, 2, false, false, true);  // Kakariko villager (bank 6 = 74)
  SetOamEntry(oam, 40, 180, 90, 0x1C0 + 0x00, 1, 2, false, false, true);  // Unloaded moblin (bank 7 = 23) -> fallback
  SetOamEntry(oam, 102, 100, 90, 0x000 + 0x08, 4, 2, false, false, false); // Link sword dynamic Bank 0 -> fallback
  SetOamEntry(oam, 105, 100, 90, 0x000 + 0x00, 0, 2, false, false, true);  // Link body -> handled by Link pass

  HdSprite_SetEnabled(true);
  HdSprite_BeginFrame();
  HdLinkPoseInput link_in = MakeValidBaseInput();
  link_in.main_mod = 14;
  link_in.sub_mod = 2;   // Dialogue modal over Overworld
  link_in.saved_mod = 9;
  HdSprite_SetLinkState(&link_in);
  assert(HdSprite_IsLinkActive());

  HdCommonFrameInput cin;
  memset(&cin, 0, sizeof(cin));
  cin.enabled = true;
  cin.main_mod = 14;
  cin.sub_mod = 2;       // Dialogue modal keeps characters HD!
  cin.saved_mod = 9;
  cin.inidisp = 0x0f;
  cin.extra_lr = 70;
  cin.snes_w = 396;
  cin.snes_h = 224;
  cin.bank_spr_gfx[0] = 0;
  cin.bank_spr_gfx[1] = 1;
  cin.bank_spr_gfx[2] = 6;
  cin.bank_spr_gfx[3] = 7;
  cin.bank_spr_gfx[4] = 19;
  cin.bank_spr_gfx[5] = 73;
  cin.bank_spr_gfx[6] = 74;
  cin.bank_spr_gfx[7] = 23;  // unloaded -> seamless SNES fallback
  cin.oam = oam;
  cin.obj_size = 0;          // 8x8 / 16x16
  cin.obj_tile_adr1 = 0x4000;
  cin.obj_tile_adr2 = 0x5000;
  cin.cgram = cgram;

  HdSprite_SyncCommonFrame(&cin);
  assert(HdSprite_HasCommonSprites());
  assert(HdSprite_GetCommonSpriteCount() == 5);
  const HdCommonSpriteEntry *list = HdSprite_GetCommonSprites();
  assert(list[0].oam_idx == 10 && list[0].spr_gfx_id == 19 && list[0].size == 16 && list[0].screen_x == 150);
  assert(list[1].oam_idx == 12 && list[1].spr_gfx_id == 73 && list[1].flip_h);
  assert(list[2].oam_idx == 20 && list[2].spr_gfx_id == 6 && list[2].size == 8);
  assert(list[3].oam_idx == 22 && list[3].spr_gfx_id == 1 && list[3].size == 8);
  assert(list[4].oam_idx == 30 && list[4].spr_gfx_id == 74 && list[4].size == 16);

  // Per-pixel PPU occlusion & multi-sprite priority resolution.
  HdSprite_PrepareMask(32, 8);
  HdSprite_BeginLine(2);
  uint16_t bg_buf[kHdSpriteLineBufSize];
  memset(bg_buf, 0, sizeof(bg_buf));

  // bx=10 (screen x=2): Soldier (10) in front of Villager (30) and unmatched (40).
  bg_buf[10] = 0x7000;
  assert(HdSprite_TryConsumeOamPixel(10, 10, 0xA000));
  assert(HdSprite_TryConsumeOamPixel(30, 10, 0xA000));
  assert(!HdSprite_TryConsumeOamPixel(40, 10, 0xA000));
  assert(HdSprite_IsLineOccupiedByBody(10));  // blocks background unmatched sprite bleed-through

  // bx=11 (screen x=3): Villager (30) behind BG tree/dialogue box (z <= bg_buf).
  bg_buf[11] = 0xC000;
  assert(HdSprite_TryConsumeOamPixel(30, 11, 0x8000));

  // bx=12 (screen x=4): Soldier (10) in front of Link (105) -> Soldier visible, Link occluded.
  bg_buf[12] = 0x7000;
  assert(HdSprite_TryConsumeOamPixel(10, 12, 0xA000));
  assert(HdSprite_TryConsumeOamPixel(105, 12, 0xA000));

  // bx=13 (screen x=5): Unmatched foreground sprite occludes Heart (20).
  HdSprite_MarkLineSpriteOccluded(20, 13);

  assert(HdSprite_LineHasAny());
  HdSprite_ResolveLineMask(2, 32, 8, bg_buf);

  int cw = 0, ch = 0, lw = 0, lh = 0;
  const uint8_t *cmask = HdSprite_GetCommonVisMask(&cw, &ch);
  const uint8_t *lmask = HdSprite_GetVisMask(&lw, &lh);
  assert(cmask != NULL && cw == 32 && ch == 8);
  assert(lmask != NULL && lw == 32 && lh == 8);
  assert(cmask[2 * 32 + 2] == 11);                      // Soldier (oam_idx 10 + 1)
  assert(cmask[2 * 32 + 3] == kHdCommonMask_Occluded);  // Villager behind BG
  assert(cmask[2 * 32 + 4] == 11);                      // Soldier in front of Link
  assert(lmask[2 * 32 + 4] == kHdSpriteMask_BodyOccluded);
  assert(cmask[2 * 32 + 5] == kHdCommonMask_Occluded);  // Heart behind unmatched sprite
  assert(cmask[2 * 32 + 6] == kHdCommonMask_None);

  // Live toggle OFF disables both Link and Common sprites; ON restores both.
  HdSprite_SetEnabled(false);
  assert(!HdSprite_IsLinkActive());
  assert(!HdSprite_HasCommonSprites());
  assert(!HdSprite_IsAnyActive());
  assert(HdSprite_GetCommonSpriteCount() == 0);

  HdSprite_SetEnabled(true);
  assert(HdSprite_IsLinkActive());
  assert(HdSprite_HasCommonSprites());
  assert(HdSprite_GetCommonSpriteCount() == 5);

  HdSprite_BeginFrame();
  assert(!HdSprite_IsAnyActive());
}

int main(void) {
  TestPoseMappingAllDirectionsAndActions();
  TestZsprAndAssetFallbacks();
  TestUncoveredPoseFallbacks();
  TestTunicAndShieldTierPropagation();
  TestOamClassificationUvAndMaskResolution();
  TestLiveToggleAndZsprFallback();
  TestCommonSpriteSheetLookupAndBank0Safety();
  TestCommonMultiSpriteBatchingAndDialogue();
  printf("hd_sprite_layer_test: ALL PASSED\n");
  return 0;
}
