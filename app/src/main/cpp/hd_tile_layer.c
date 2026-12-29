// Native OpenGL ES 3.0 deterministic BG1/BG2 4x HD tile lookup & compositor.
//
// Loads `hd-pack/manifest.json` and packs 64x64 RGBA terrain tiles into a single
// GL_TEXTURE_2D atlas with 1-pixel edge-clamped gutters (zero neighbor bleed).
// Per-pixel winning-layer provenance is recorded by snes/ppu.c into a compact
// RGBA8 buffer (tile_slot, local_x, local_y, flags) at SNES resolution and
// composited at native OpenGL ES output resolution with continuous subpixel UV
// interpolation, H/V flip support, INIDISP brightness fade, and exact fallback
// to stock/Diorama pixels for unmapped tiles, sprites, BG3 HUD, and color math.
//
// Rooms use a second texture with the tiles that are in VRAM, taken from the
// shape library (hd_shape_store.h): every 8x8 tile of the game as 32x32 pairs of
// palette indices. Tiles are recognized by their VRAM content and coloured with
// the current palette, so animated tiles, doors, switches and palette changes
// need no entries of their own.

#include "hd_tile_layer.h"

#include <ctype.h>
#include <math.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <time.h>
#ifndef HD_TILE_NO_GL
#include "third_party/gl_core/gl_core_3_1.h"
#include "third_party/stb/stb_image.h"
#endif
#ifdef __ANDROID__
#include <android/log.h>
#define HD_TILE_LOGI(...) __android_log_print(ANDROID_LOG_INFO, "moonpearl", __VA_ARGS__)
#define HD_TILE_LOGW(...) __android_log_print(ANDROID_LOG_WARN, "moonpearl", __VA_ARGS__)
#else
#define HD_TILE_LOGI(...) (fprintf(stderr, __VA_ARGS__), fputc('\n', stderr))
#define HD_TILE_LOGW(...) (fprintf(stderr, __VA_ARGS__), fputc('\n', stderr))
#endif

// ---------------------------------------------------------------------------
// Hashing & key packing helpers
// ---------------------------------------------------------------------------

static uint64_t Mix64(uint64_t x) {
  x ^= x >> 30;
  x *= 0xbf58476d1ce4e5b9ULL;
  x ^= x >> 27;
  x *= 0x94d049bb133111ebULL;
  x ^= x >> 31;
  return x;
}

static uint64_t PackMap8Words(uint16_t tl, uint16_t tr, uint16_t bl, uint16_t br) {
  return (uint64_t)tl |
         ((uint64_t)tr << 16) |
         ((uint64_t)bl << 32) |
         ((uint64_t)br << 48);
}

static void FlipBlockH(const uint16_t in[4], uint16_t out[4]) {
  out[0] = in[1] ^ 0x4000u;
  out[1] = in[0] ^ 0x4000u;
  out[2] = in[3] ^ 0x4000u;
  out[3] = in[2] ^ 0x4000u;
}

static void FlipBlockV(const uint16_t in[4], uint16_t out[4]) {
  out[0] = in[2] ^ 0x8000u;
  out[1] = in[3] ^ 0x8000u;
  out[2] = in[0] ^ 0x8000u;
  out[3] = in[1] ^ 0x8000u;
}

static inline uint16_t ReadTilemapWord(const uint16_t *vram, uint16_t tilemap_adr,
                                       bool wider, bool higher, int tx, int ty) {
  tx &= wider ? 0x3f : 0x1f;
  ty &= higher ? 0x3f : 0x1f;
  int addr = (int)tilemap_adr + ((ty & 0x1f) << 5) + (tx & 0x1f);
  if (tx & 0x20) addr += 0x400;
  if (ty & 0x20) addr += wider ? 0x800 : 0x400;
  return vram[addr & 0x7fff];
}

// ---------------------------------------------------------------------------
// Scene group & path validation
// ---------------------------------------------------------------------------

HdTileSceneGroup HdTile_ParseSceneGroup(const char *name) {
  if (!name || !name[0]) return kHdScene_None;
  if (strcmp(name, "overworld_lightworld") == 0) return kHdScene_OverworldLightWorld;
  if (strcmp(name, "overworld_darkworld") == 0) return kHdScene_OverworldDarkWorld;
  if (strcmp(name, "indoor_links_house") == 0) return kHdScene_IndoorLinksHouse;
  if (strcmp(name, "dungeon") == 0) return kHdScene_Dungeon;
  return kHdScene_Other;
}

bool HdTile_ParseAnimKind(const char *name, HdTileAnimKind *out_kind) {
  if (!name || !name[0]) return false;
  HdTileAnimKind kind;
  if (strcmp(name, "none") == 0) kind = kHdAnim_None;
  else if (strcmp(name, "water") == 0) kind = kHdAnim_Water;
  else if (strcmp(name, "flower") == 0) kind = kHdAnim_Flower;
  else if (strcmp(name, "torch") == 0) kind = kHdAnim_Torch;
  else return false;
  if (out_kind) *out_kind = kind;
  return true;
}

int HdTile_TotalAtlasSlots(const HdTileRegistry *reg) {
  if (!reg || reg->entry_count <= 0) return 0;
  int total = 0;
  for (int i = 0; i < reg->entry_count; i++) {
    uint8_t fc = reg->entries[i].frame_count;
    total += (fc > 0) ? (int)fc : 1;
  }
  return total;
}

int HdTile_SelectAnimFrameIndex(uint32_t anim_clock, uint8_t frame_count,
                                uint8_t anim_period) {
  if (frame_count <= 1) return 0;
  uint32_t period = (anim_period > 0) ? (uint32_t)anim_period : 16u;
  return (int)((anim_clock / period) % (uint32_t)frame_count);
}

bool HdTile_IsSafeRelativePath(const char *path) {
  if (!path || !path[0]) return false;
  if (path[0] == '/') return false;
  size_t len = strlen(path);
  if (isspace((unsigned char)path[0]) || isspace((unsigned char)path[len - 1]))
    return false;
  const char *seg = path;
  for (const char *p = path;; p++) {
    if (*p == '\\') return false;
    if (*p == '/' || *p == '\0') {
      size_t slen = (size_t)(p - seg);
      if (slen == 0) return false;
      if (slen == 1 && seg[0] == '.') return false;
      if (slen == 2 && seg[0] == '.' && seg[1] == '.') return false;
      if (*p == '\0') break;
      seg = p + 1;
    }
  }
  return true;
}

HdTileSceneGroup HdTile_ClassifyScene(const HdTileFrameState *state) {
  if (!state) return kHdScene_None;
  int eff_mod = (int)state->main_mod;
  if (eff_mod == 14 && state->scene_fades) {
    eff_mod = (int)state->saved_mod;
  } else if (eff_mod == 14) {
    // Only allow HD terrain behind overlays that keep gameplay terrain visible.
    switch (state->sub_mod) {
      case 3: return kHdScene_DungeonMap;
      case 1:   // inventory
      case 2:   // dialogue
      case 4:   // potion/text overlay
      case 5:   // desert prayer / overlay
      case 8:   // save & quit box
      case 9:
      case 11:
        eff_mod = (int)state->saved_mod;
        break;
      default:
        return kHdScene_None;
    }
  }

  switch (eff_mod) {
    case 15: case 16:   // the circle on the way through a door shows the same place
    case 17:            // falling into a dungeon
    case 18:            // game over
    case 19: case 22:   // victory over a boss
    case 21: case 24:   // Agahnim's mirror, Ganon flees
    case 23:            // save and quit
      eff_mod = state->is_indoors ? 7 : 9;
      break;
    case 11: eff_mod = 9; break;  // the grove, the bridge, Zora's waterfall: outside of both maps
    case 26:            // the ending visits places first, then the names follow
      if (state->sub_mod >= 32) return kHdScene_Other;
      eff_mod = state->is_indoors ? 7 : 9;
      break;
    case 0: case 1: case 2: case 3: case 4:  // title and file selection
    case 20: case 25:   // the story, the room of the Triforce
      return kHdScene_Other;
  }

  if (eff_mod == 9 && !state->is_indoors) {
    if (state->overworld_screen < 0x40 && state->main_tile_theme == 0x20)
      return kHdScene_OverworldLightWorld;
    if (state->overworld_screen >= 0x40 && state->overworld_screen < 0x80)
      return kHdScene_OverworldDarkWorld;
    return kHdScene_Other;
  }

  if (eff_mod == 7 && state->is_indoors) {
    if (state->dungeon_room == 0x104)
      return kHdScene_IndoorLinksHouse;
    return kHdScene_Dungeon;
  }

  return kHdScene_None;
}

HdTileGroup HdTile_GroupOfScene(HdTileSceneGroup scene) {
  return scene == kHdScene_OverworldDarkWorld ? kHdTileGroup_Dark : kHdTileGroup_Light;
}

HdTileGroup HdTile_WantedGroup(const HdTileFrameState *state, HdTileSceneGroup scene,
                               HdTileGroup current) {
  if (current == kHdTileGroup_None) current = kHdTileGroup_Light;
  switch (scene) {
    case kHdScene_OverworldLightWorld:
    case kHdScene_IndoorLinksHouse: return kHdTileGroup_Light;
    case kHdScene_OverworldDarkWorld: return kHdTileGroup_Dark;
    // Caves and houses of the dark world keep its tiles for the way out.
    case kHdScene_Dungeon: return current;
    default: break;
  }
  // Start while the screen is still dark, and stay in areas without tiles.
  // Screens from 0x80 belong to neither world.
  if (state && !state->is_indoors && state->overworld_screen < 0x80) {
    switch (state->main_mod) {
      case 8: case 9: case 10: case 11: case 16: case 26:
        return state->overworld_screen >= 0x40 ? kHdTileGroup_Dark : kHdTileGroup_Light;
    }
  }
  return current;
}

void HdTile_SwitchInit(HdTileSwitch *s) {
  memset(s, 0, sizeof(*s));
  s->resident = kHdTileGroup_None;
  s->target = kHdTileGroup_None;
}

void HdTile_SwitchFail(HdTileSwitch *s) {
  if (s->target != kHdTileGroup_None) s->failed |= (uint8_t)(1u << s->target);
  s->target = kHdTileGroup_None;
  s->stage = kHdSwitch_Cancel;
}

HdTileSwitchAction HdTile_SwitchStep(HdTileSwitch *s, HdTileGroup wanted,
                                     HdTileDecodeState decode) {
  if (wanted != kHdTileGroup_None && (s->failed & (1u << wanted))) wanted = kHdTileGroup_None;
  // The old atlas stays bound while decoding, so turning back is free.
  if (s->target != kHdTileGroup_None && wanted != kHdTileGroup_None && wanted != s->target) {
    s->target = kHdTileGroup_None;
    s->stage = kHdSwitch_Cancel;
    return kHdSwitchDo_Abort;
  }
  switch (s->stage) {
    case kHdSwitch_Idle:
      if (wanted == kHdTileGroup_None || wanted == s->resident) return kHdSwitchDo_Nothing;
      s->target = wanted;
      s->stage = kHdSwitch_Decode;
      return kHdSwitchDo_Start;
    case kHdSwitch_Decode:
      if (decode == kHdDecode_Running) return kHdSwitchDo_Nothing;
      if (decode == kHdDecode_Failed) {
        HdTile_SwitchFail(s);
        s->stage = kHdSwitch_Idle;
        return kHdSwitchDo_Discard;
      }
      s->resident = kHdTileGroup_None;
      s->stage = kHdSwitch_Alloc;
      return kHdSwitchDo_Release;
    case kHdSwitch_Alloc:
      s->slice = -1;
      s->stage = kHdSwitch_Upload;
      return kHdSwitchDo_Alloc;
    case kHdSwitch_Upload:
      if (++s->slice < s->slices[s->target]) return kHdSwitchDo_Upload;
      s->resident = s->target;
      s->target = kHdTileGroup_None;
      s->stage = kHdSwitch_Idle;
      return kHdSwitchDo_Activate;
    case kHdSwitch_Cancel:
      if (decode == kHdDecode_Running) return kHdSwitchDo_Nothing;
      s->stage = kHdSwitch_Idle;
      return kHdSwitchDo_Discard;
  }
  return kHdSwitchDo_Nothing;
}

// ---------------------------------------------------------------------------
// Lighting & shader composition helpers (pure, host-testable)
// ---------------------------------------------------------------------------

static bool StrContainsNoCase(const char *haystack, const char *needle) {
  if (!haystack || !needle || !needle[0]) return false;
  size_t nlen = strlen(needle);
  for (const char *h = haystack; *h; h++) {
    size_t i = 0;
    while (i < nlen && h[i] &&
           tolower((unsigned char)h[i]) == tolower((unsigned char)needle[i])) {
      i++;
    }
    if (i == nlen) return true;
  }
  return false;
}

HdTileCompositeMode HdTile_SelectCompositeMode(bool is_diorama_shader,
                                               int n_pass,
                                               const char *pass0_file,
                                               const char *pass1_file) {
  if (is_diorama_shader && n_pass >= 2 && pass0_file && pass1_file &&
      StrContainsNoCase(pass0_file, "xbr") &&
      StrContainsNoCase(pass1_file, "lighting.glsl")) {
    return kHdTileComposite_PostXbr;
  }
  return kHdTileComposite_FinalFramebuffer;
}

HdTileMaterialClass HdTile_ClassifyMaterial(const char *tile_id) {
  if (!tile_id || !tile_id[0]) return kHdMat_Default;
  // Flat cut/empty/floor prop states stay on the ground plane (never cast tall shadows).
  if (StrContainsNoCase(tile_id, "bush_cut") ||
      StrContainsNoCase(tile_id, "stump") ||
      StrContainsNoCase(tile_id, "pedestal") ||
      StrContainsNoCase(tile_id, "water") ||
      StrContainsNoCase(tile_id, "switch")) {
    return kHdMat_Ground;
  }
  if (StrContainsNoCase(tile_id, "bush") ||
      StrContainsNoCase(tile_id, "tree") ||
      StrContainsNoCase(tile_id, "hedge") ||
      StrContainsNoCase(tile_id, "leaf")) {
    return kHdMat_Foliage;
  }
  if (StrContainsNoCase(tile_id, "wall") ||
      StrContainsNoCase(tile_id, "cliff") ||
      StrContainsNoCase(tile_id, "pillar") ||
      StrContainsNoCase(tile_id, "door") ||
      StrContainsNoCase(tile_id, "pot") ||
      StrContainsNoCase(tile_id, "chest") ||
      StrContainsNoCase(tile_id, "torch")) {
    return kHdMat_Wall;
  }
  if (StrContainsNoCase(tile_id, "grass") ||
      StrContainsNoCase(tile_id, "dirt") ||
      StrContainsNoCase(tile_id, "path") ||
      StrContainsNoCase(tile_id, "floor") ||
      StrContainsNoCase(tile_id, "sand") ||
      StrContainsNoCase(tile_id, "road") ||
      StrContainsNoCase(tile_id, "tile")) {
    return kHdMat_Ground;
  }
  return kHdMat_Default;
}

static float ClampF(float v, float lo, float hi) {
  if (v < lo) return lo;
  if (v > hi) return hi;
  return v;
}

void HdTile_ComputeLightingParams(HdTileSceneGroup scene,
                                  const HdTileFrameState *state,
                                  bool post_xbr_mode,
                                  HdTileLightingParams *out_params) {
  if (!out_params) return;
  memset(out_params, 0, sizeof(*out_params));
  out_params->post_xbr_mode = post_xbr_mode ? 1.0f : 0.0f;
  out_params->lamp_u = 0.5f;
  out_params->lamp_v = 0.5f;
  out_params->lamp_radius = 0.40f;

  uint8_t fc = state ? state->anim_frame : 0;
  float shimmer = 0.010f * sinf((float)fc * 0.14f) +
                  0.005f * sinf((float)fc * 0.37f);

  if (state && (state->link_u != 0.0f || state->link_v != 0.0f)) {
    out_params->lamp_u = ClampF(state->link_u, -0.25f, 1.25f);
    out_params->lamp_v = ClampF(state->link_v, -0.25f, 1.25f);
  }

  switch (scene) {
    case kHdScene_OverworldLightWorld:
    case kHdScene_OverworldDarkWorld:
      out_params->harmonize_strength = 0.0f;
      out_params->contact_shadow = 0.0f;
      out_params->material_relief = 0.08f;
      out_params->lamp_strength = 0.0f;
      out_params->ambient_warmth = 0.0f;
      break;
    case kHdScene_IndoorLinksHouse:
      out_params->harmonize_strength = 0.0f;
      out_params->contact_shadow = 0.0f;
      out_params->material_relief = 0.08f;
      out_params->lamp_strength = ClampF(0.12f + shimmer, 0.06f, 0.18f);
      out_params->lamp_radius = 0.48f;
      out_params->ambient_warmth = 0.0f;
      break;
    default:  // Other rooms only show the shape library, which has the game's colours.
      out_params->harmonize_strength = 0.0f;
      out_params->contact_shadow = 0.0f;
      out_params->material_relief = 0.0f;
      out_params->lamp_strength = 0.0f;
      out_params->ambient_warmth = 0.0f;
      break;
  }
}

// Match only the background shades shared by separately painted Light World
// sheets. Fade the correction out before reaching ink, highlights and shadows.
static float GroundWeight(const uint8_t *pixel, const int base[3], int inner, int outer) {
  int dr = pixel[0] - base[0];
  int dg = pixel[1] - base[1];
  int db = pixel[2] - base[2];
  int distance2 = dr * dr + dg * dg + db * db;
  float t = ClampF((float)(distance2 - inner * inner) / (outer * outer - inner * inner), 0, 1);
  return 1.0f - t * t * (3.0f - 2.0f * t);
}

static const int grass[] = {138, 179, 85};
static const int path_ground[] = {210, 181, 118};

// These crops contain a cast shadow from a different neighbour in the source
// sheet. Feather the exposed ground while keeping the ink and stone detail.
static void RepairPathEdge(uint8_t *pixel, int id, int x, int y) {
  bool green = pixel[1] > pixel[0];
  const int *base = green ? grass : path_ground;
  float weight = 0;
  if (id == 159 && green) {
    weight = ClampF((12 - y) / 4.0f, 0, 1);
  } else if (id == 161 && green) {
    // The top half is open grass above the descending path edge.
    weight = ClampF((32 - y) / 6.0f, 0, 1);
  } else if (id == 507 || id == 525 || id == 163) {
    weight = ClampF((26 - x) / 6.0f, 0, 1);
  } else if ((id == 518 || id == 514 || id == 379 || id == 381) && !green) {
    // All four sides of the fork use the same sand in the original map.
    // Preserve the texture, but remove the darker base tint of this sheet.
    weight = ClampF((184 - pixel[1]) / 36.0f, 0, 1);
  } else if (id == 197 && !green) {
    // The sand reaches the outline of the vertical and diagonal faces.
    // Avoid extending a triangular crop shadow into the next tile.
    weight = 1;
  } else if (id == 263 && !green) {
    // Keep contact at the diagonal rock lip, then return to plain sand
    // before the shadow hits either of the two exposed tile boundaries.
    weight = ClampF((x + y - 10) / 21.0f, 0, 1);
  } else if (id == 171 && !green) {
    // The stone tile has two different sand exposures on either side.
    weight = 0.65f * GroundWeight(pixel, base, 36, 57);
  }
  if (weight <= 0) return;
  if (green)
    weight *= ClampF((pixel[1] - 98) / 28.0f, 0, 1);
  else
    weight *= ClampF((pixel[1] - 101) / 27.0f, 0, 1);
  for (int c = 0; c < 3; c++)
    pixel[c] = (uint8_t)(pixel[c] + 0.88f * weight * (base[c] - pixel[c]) + 0.5f);
}

// A shadow cut off at a tile boundary looks like a green rectangle. Keep it
// close to the visible roots and let it fade into the surrounding meadow.
static void FeatherRootShadow(uint8_t *rgba, int id) {
  const int size = kHdTileSize;
  for (int y = 0; y < size; y++) {
    // The upper halves of the trunk tiles contain foliage, not ground.
    if ((id == 130 || id == 131) && y < size / 2) continue;
    // On the canopy edge only the grass to the right of the outline is exposed.
    int start = 0;
    if (id == 124) {
      start = size;
      while (start > 0 && rgba[(y * size + start - 1) * 4 + 1] >= 86) start--;
    }
    for (int x = start; x < size; x++) {
      if ((id == 217 && x < 25) || (id == 148 && x < 32)) continue;
      uint8_t *pixel = rgba + (y * size + x) * 4;
      if (pixel[1] <= pixel[0] || pixel[1] < 86 || pixel[1] > 170) continue;
      int nearest = 16 * 16;
      for (int dy = -15; dy <= 15; dy++) {
        if (y + dy < 0 || y + dy >= size || dy * dy >= nearest) continue;
        for (int dx = -15; dx <= 15; dx++) {
          int d2 = dx * dx + dy * dy;
          if (x + dx < 0 || x + dx >= size || d2 >= nearest) continue;
          const uint8_t *other = rgba + ((y + dy) * size + x + dx) * 4;
          if (other[0] >= other[1] || other[1] < 86) nearest = d2;
        }
      }
      float fade = ClampF((sqrtf((float)nearest) - 2) / 14, 0, 1);
      // The centre root and its two flanks meet below the trunk. Bring
      // their shadows to the same grass tone at the exposed seams.
      if (id == 130 || id == 131 || (id >= 134 && id <= 136)) {
        bool trunk = id == 130 || id == 131;
        int edge = x < size / 2 ? x : size - 1 - x;
        float exposed = trunk ? (y - 34) / 12.0f : (y - 14) / 18.0f;
        float edge_weight = 1 - edge / (trunk ? 8.0f : 12.0f);
        fade = fmaxf(fade, ClampF(exposed, 0, 1) * ClampF(edge_weight, 0, 1));
      }
      for (int c = 0; c < 3; c++)
        pixel[c] = (uint8_t)(pixel[c] + fade * (grass[c] - pixel[c]) + 0.5f);
    }
  }
}

// Distance to the wall or cliff in HD pixels, measured at pixel centres.
// Adjacent pieces use the same profile where their edges meet.
static void BlendGrassShadow(uint8_t *pixel, int id, float x, float y) {
  const float size = kHdTileSize;
  float distance;
  float width = 24.0f;
  switch (id) {
    // The wall repeats vertically between two rounded end caps.
    case 236: distance = hypotf(x, size - y); width = 36; break;
    case 1221: distance = hypotf(x, y); width = 36; break;
    case 240: distance = x; width = 36; break;
    case 255: distance = hypotf(x, fmaxf(0, y - (size - 36))); width = 36; break;
    // The upper corners continue the slope of the diagonal below them.
    case 256:
    case 348:
    case 361: distance = (2 * size - x - y) * 0.7071f; break;
    case 360:
    case 352: distance = (size + x - y) * 0.7071f; break;
    case 260:
    case 354: distance = (size - x - y) * 0.7071f; break;
    case 359: distance = (x - y) * 0.7071f; break;
    case 370: distance = fminf(40 - y, (x - y) * 0.7071f); break;
    // On this variant the cliff begins at the top of the next row.
    case 450: distance = size - y; break;
    case 468: case 469: distance = -y; break;
    case 350: distance = 40 - y; break;
    case 349: distance = fmaxf(40 - y, (size - x - y) * 0.7071f); break;
    case 351: distance = fmaxf(40 - y, (x - y) * 0.7071f); break;
    case 372: distance = fminf(40 - y, (size - x - y) * 0.7071f); break;
    default: return;
  }
  // Keep the rock face and its ink outline intact. Suppress the baked-in
  // bands in grass while retaining a little of its painted texture.
  float green = ClampF(((int)pixel[1] - pixel[0] - 4) / 22.0f, 0, 1);
  float blend = green * ClampF((pixel[1] - 90) / 38.0f, 0, 1);
  float t = ClampF(1 - distance / width, 0, 1);
  float shade = t * t * (3 - 2 * t);
  const int shadow[] = {88, 139, 69};
  for (int c = 0; c < 3; c++) {
    float target = grass[c] + shade * (shadow[c] - grass[c]);
    pixel[c] = (uint8_t)(pixel[c] + 0.94f * blend * (target - pixel[c]) + 0.5f);
  }
}

// Blend the two painted edges of a crown in the atlas. Include both side
// gutters and copy the new shared edge to the clamped top/bottom gutters.
void HdTile_JoinCrownRows(uint8_t *upper, uint8_t *lower, int atlas_width) {
  const int pitch = atlas_width * 4;
  uint8_t *top = upper + kHdTileSize * pitch;
  uint8_t *bottom = lower + pitch;
  for (int x = 0; x < kHdTileAtlasStride; x++, top += 4, bottom += 4) {
    for (int c = 0; c < 3; c++) {
      int delta = (int)bottom[c] - top[c];
      for (int y = 0; y < 9; y++) {
        // Fade out quickly at dark outlines to avoid smearing the ink.
        uint8_t *a = top - y * pitch;
        uint8_t *b = bottom + y * pitch;
        float t = 1.0f - y / 9.0f;
        float shift = 0.5f * delta * t * t;
        a[c] = (uint8_t)ClampF(a[c] + shift + 0.5f, 0, 255);
        b[c] = (uint8_t)ClampF(b[c] - shift + 0.5f, 0, 255);
      }
    }
    memcpy(top + pitch, top, 4);
    memcpy(bottom - pitch, bottom, 4);
  }
}

// The castle fence uses the same post as Map16 264. Its two Map8 pieces
// (1988 cap, 1998 base) straddle the grid at the diagonal and at the turn.
static void ComposeFence(uint8_t *rgba, int id) {
  enum { half = kHdTileSubtileSize, size = kHdTileSize };
  uint8_t post[size][half][4];
  for (int y = 0; y < size; y++)
    memcpy(post[y], rgba + y * size * 4, sizeof(post[y]));
  for (int y = 0; y < size; y++) {
    for (int x = 0; x < size; x++) {
      uint8_t *p = rgba + 4 * (y * size + x);
      int py = -1;
      if (x >= half) {
        if (id == 669 || id == 266 || id == 1566) py = y;
        if (id == 935 && y >= half) py = y - half;
      } else {
        if (id == 935) py = y;
        if ((id == 821 || id == 1566) && y >= half) py = y - half;
        if (id == 1567 && y < half) py = y + half;
      }
      if (py >= 0) {
        // The connected vertical post has a narrow rail down to the next cap.
        if (id == 669 && py >= 48 && x >= 42 && x < 54) py = 44;
        memcpy(p, post[py][x % half], 4);
      } else {
        for (int c = 0; c < 3; c++) p[c] = (uint8_t)grass[c];
        if (id == 1567) BlendGrassShadow(p, 256, x + 0.5f, y + 0.5f);
      }
    }
  }
}

// Manifest IDs 4135, 4208, 4533 and 4534 share their art with a map block and
// are chosen by the block below it (see ContextVariant), 4533 by the open path
// above it, where the tower shadow begins. The map itself
// has 3752 block types.
enum { kContextVariant = 3000 };

// Manifest ID 20000 + n is block n on the orange sand of the desert. The
// original draws dry grass and desert sand in the same olive, so both use
// the same blocks and the map area has to decide (see HdTile_DesertVariant).
// List block n first in the manifest: the first entry owns the map words.
enum { kDesertVariant = 20000 };

// Manifest ID 24000 + n is tree block n with an olive crown. Areas 0x16 and
// 0x27 draw the red trees of the sanctuary with another palette.
enum { kOliveVariant = 24000 };

// Dark world blocks with other colours in some areas (see HdTile_DarkVariant):
// Death Mountain, the pyramid, and the golden trees of area 0x67.
enum {
  kMountainVariant = 28000,
  kPyramidVariant = 32000,
  kGoldenVariant = 36000,
  kDarkVariantRange = 4000,
};

// Manifest ID 40000 + n is block n in the south of Kakariko (area 0x21). Its
// tileset draws the lidded jars with the words of a boulder on Death Mountain.
enum { kVillageVariant = 40000 };

// Manifest ID 44000 + n is cliff edge n next to the chasm of the light Death Mountain.
// There its outer side fades into black rings, elsewhere it is rock up to the edge.
enum { kChasmVariant = 44000 };

// The blue rampart is normal ground (Map8 0x10f), shaded on its left
// edge (0x12d). Use one surface across the straight runs and the turns.
// `context` marks the variants picked by ContextVariant: the last shaded
// block above open floor, and a coping whose wall shadow continues below.
static bool BalanceRampart(uint8_t *pixel, int id, int x, int y, bool context) {
  float distance = 32;
  float strength = 1;
  switch (id) {
    case 1135: case 1157: case 1182: distance = x; break;
    case 1208: case 1534:
      if (y >= 56) distance = context ? x : 32;
      else if (id == 1208 && x >= 60) distance = 0;
      break;
    case 1158: distance = hypotf(x, fmaxf(0, 55 - y) * 2); break;
    case 1161: distance = hypotf(x - 32, fmaxf(0, 55 - y) * 2); break;
    case 1169: distance = x - 32; break;
    case 1136: case 1159: case 1160: case 1162: case 1163: case 1164:
    case 1170: case 1209: case 1215: break;
    default: return false;
  }
  if (pixel[2] < pixel[0] + 30 || pixel[1] < pixel[0] + 20) return false;
  // The wall ends beside this block. Let its shadow run out with it.
  if ((id == 1135 && context) || (id == 1208 && y < 56)) {
    float end = ClampF((y - 20) / 36.0f, 0, 1);
    strength = 1 - end * end * (3 - 2 * end);
  }
  float t = ClampF(distance / 32.0f, 0, 1);
  float shade = 1 - strength * 0.22f * (1 - t * t * (3 - 2 * t));
  float grain = ClampF((pixel[1] - 110) * 0.1f, -2, 2);
  const int floor[] = {39, 110, 128};
  for (int c = 0; c < 3; c++)
    pixel[c] = (uint8_t)((floor[c] + grain) * shade + 0.5f);
  return true;
}

// Extend the hand-painted brickwork below the cornice. The source
// strip contains two partial courses, so stagger the joins each row.
static void ExtendMasonry(uint8_t *rgba, const uint8_t *bricks) {
  for (int y = 0; y < 46; y++) {
    int row = (y + 12) / 16;
    int sy = 48 + (y + 12) % 16;
    float shade = 1 - 0.10f * y / 46;
    for (int x = 0; x < kHdTileSize; x++) {
      int sx = (x + (row & 1) * 32) % kHdTileSize;
      if (row == 2) sx = kHdTileSize - 1 - sx;
      uint8_t *dst = rgba + 4 * (y * kHdTileSize + x);
      const uint8_t *src = bricks + 4 * (sy * kHdTileSize + sx);
      for (int c = 0; c < 3; c++)
        dst[c] = (uint8_t)((0.55f * src[c] + 0.45f * dst[c]) * shade + 0.5f);
    }
  }
}

static void ComposeRearParapet(uint8_t *rgba, int id) {
  for (int y = 0; y < kHdTileSubtileSize; y++) {
    uint8_t *src = rgba + 4 * kHdTileSize * y;
    uint8_t *dst = rgba + 4 * kHdTileSize * (kHdTileSize - 1 - y);
    for (int x = 0; x < kHdTileSize; x++) {
      float t = ClampF((y + 1) / 24.0f, 0, 1);
      if (id == 1530) t = fmaxf(t, ClampF(1 - x / 32.0f, 0, 1));
      for (int c = 0; c < 3; c++) {
        dst[x * 4 + c] = (uint8_t)(src[x * 4 + c] * 0.75f);
        src[x * 4 + c] = (uint8_t)(grass[c] * (1 - 0.35f * t));
      }
    }
  }
  // End on the same outline and strip of paving as the turns (1205/1558).
  static const uint8_t foot[][3] = {{150, 134, 106}, {104, 85, 62}, {205, 188, 156}};
  static const uint8_t paving[] = {241, 230, 207};
  for (int y = 56; y < kHdTileSize; y++)
    for (int x = 0; x < kHdTileSize; x++)
      memcpy(rgba + 4 * (y * kHdTileSize + x), y < 59 ? foot[y - 56] : paving, 3);
}

// The west lip casts its shadow to the right, across several Map16
// blocks. Sample the painted edge of the straight run up to the mitre.
static bool UsesRampartShadow(int id) {
  return id == 1156 || id == 1157 || id == 1140 || id == 1166;
}

static void ExtendRampartShadow(uint8_t *rgba, const uint8_t *straight, int id) {
  int first = id == 1157 ? 56 : 0;
  int end = id == 1166 ? 24 : id == 1140 ? 34 : kHdTileSize;
  for (int y = first; y < end; y++) {
    // The corner already contains the shadow where its outline turns.
    float blend = id == 1166 ? ClampF((end - y) / 18.0f, 0, 1) : 1.0f;
    for (int x = 0; x < 15; x++) {
      int i = 4 * (y * kHdTileSize + x);
      float weight = blend * ClampF((15 - x) / 3.0f, 0, 1);
      for (int c = 0; c < 3; c++)
        rgba[i + c] = (uint8_t)(rgba[i + c] + weight * (straight[i + c] - rgba[i + c]) + 0.5f);
    }
  }
}

// The upper corners of the basin were painted with their own profile.
// Rebuild them from the straight wall below (1134/1167) and mitre the
// tan face and both outlines of the coping next to them (1208/1209).
static void ComposeBasinCorner(uint8_t *rgba, const uint8_t *wall, bool west) {
  for (int y = 40; y < kHdTileSize; y++) {
    for (int u = 0; u < 28; u++) {  // Distance from the coping.
      int x = west ? kHdTileSize - 1 - u : u;
      uint8_t *pixel = rgba + 4 * (y * kHdTileSize + x);
      const uint8_t *src = wall + 4 * (y * kHdTileSize + x);
      if (u >= 16 || y < 42) {
        // Let the painted cast shadow run into the one below.
        float t = u >= 16 ? ClampF((y - 42) / 20.0f, 0, 1) * ClampF((28 - u) / 6.0f, 0, 1) : 0;
        if (u >= 16 && u < 19) {
          const uint8_t *floor = rgba + 4 * (y * kHdTileSize + (west ? kHdTileSize - 1 - 20 : 20));
          memcpy(pixel, floor, 3);
        }
        for (int c = 0; c < 3; c++)
          pixel[c] = (uint8_t)(pixel[c] + t * (src[c] - pixel[c]) + 0.5f);
      } else if (y < 44) {
        memcpy(pixel, (uint8_t[]){96, 76, 56}, 3);
      } else if (y < 54 && u <= 57 - y) {
        memcpy(pixel, (uint8_t[]){208, 181, 123}, 3);
      } else if (y >= 54 && y < 56 && u < 4) {
        memcpy(pixel, (uint8_t[]){55, 45, 37}, 3);
      } else {
        memcpy(pixel, src, 3);
      }
    }
  }
}

// Two inner outlines miss the block below by two pixels. Bend the last
// part of the stroke so 1166 meets 1122 and 1218 meets 1179.
static void BendInnerOutline(uint8_t *rgba, int id) {
  const bool west = id == 1166;
  uint8_t row[kHdTileSize * 4];
  for (int y = west ? 46 : 32; y < kHdTileSize; y++) {
    uint8_t *dst = rgba + 4 * y * kHdTileSize;
    memcpy(row, dst, sizeof(row));
    float shift = 2 * ClampF(west ? (y - 45) / 16.0f : (y - 31) / 30.0f, 0, 1);
    for (int x = west ? 46 : 0; x < (west ? kHdTileSize : 16); x++) {
      float weight = west ? fminf((x - 46) / 8.0f, (63 - x) / 5.0f)
                          : fminf(x / 4.0f, (16 - x) / 8.0f);
      float sx = x + (west ? shift : -shift) * ClampF(weight, 0, 1);
      int x0 = (int)sx;
      int x1 = x0 < kHdTileSize - 1 ? x0 + 1 : x0;
      for (int c = 0; c < 3; c++)
        dst[4 * x + c] = (uint8_t)(row[4 * x0 + c] + (sx - x0) * (row[4 * x1 + c] - row[4 * x0 + c]) + 0.5f);
    }
  }
}

// The coping around the opening was painted two pixels below the straight
// run (1160). Lift it and return to the old rows before the lower seam.
static void LiftOpeningCoping(uint8_t *rgba) {
  uint8_t source[kHdTileSize * kHdTileSize * 4];
  memcpy(source, rgba, sizeof(source));
  for (int y = 20; y < kHdTileSize; y++) {
    float sy = y + 2 * fminf(ClampF((y - 20) / 6.0f, 0, 1), ClampF((63 - y) / 5.0f, 0, 1));
    int y0 = (int)sy;
    int y1 = y0 < kHdTileSize - 1 ? y0 + 1 : y0;
    for (int x = 0; x < kHdTileSize; x++) {
      const uint8_t *a = source + 4 * (y0 * kHdTileSize + x);
      const uint8_t *b = source + 4 * (y1 * kHdTileSize + x);
      for (int c = 0; c < 3; c++)
        rgba[4 * (y * kHdTileSize + x) + c] = (uint8_t)(a[c] + (sy - y0) * (b[c] - a[c]) + 0.5f);
    }
  }
}

// The upper half of a wall corner is the same straight wall as the block
// above it (1102/1181). Take it from there and fade into the painted turn.
static bool IsWallTurn(int id) {
  return id == 1204 || id == 1558 || id == 1205 || id == 1529;
}

static void JoinWallTurn(uint8_t *rgba, const uint8_t *wall) {
  for (int y = 0; y < 32; y++) {
    float weight = ClampF((32 - y) / 14.0f, 0, 1);
    for (int i = 4 * y * kHdTileSize; i < 4 * (y + 1) * kHdTileSize; i++)
      rgba[i] = (uint8_t)(rgba[i] + weight * (wall[i] - rgba[i]) + 0.5f);
  }
}

// Around the outer corners the wall shadow on the grass was painted as a
// shrub. Use the profiles of the straight runs: 1531 above the wall, 240
// beside it, and turn one into the other at the corner.
static void PaintCornerShade(uint8_t *pixel, int id, int x, int y) {
  static const int shadow[] = {88, 139, 69};
  float weight = id == 1025 || y < 31 ? 1 : ClampF(((int)pixel[1] - pixel[0] - 4) / 14.0f, 0, 1);
  if (weight <= 0) return;
  float above = ClampF((y + 1) / 24.0f, 0, 1);
  float beside = x + 0.5f;
  float turn = 0;  // 0: shadow above the wall, 1: shadow beside it.
  if (id == 1203) {
    float start = ClampF(x / 30.0f, 0, 1);
    above *= start * start * (3 - 2 * start);
  } else if (id == 1025) {
    float up = fmaxf(0, 40 - y);
    float radius = hypotf(beside, up);
    turn = 1 - atan2f(up, beside) / 1.5707963f;
    above = ClampF((41 - radius) / 24.0f, 0, 1);
    beside = radius;
  }
  float t = ClampF(1 - beside / 36.0f, 0, 1);
  float side = 0.94f * t * t * (3 - 2 * t);
  if (id == 1203 || id == 1531 || id == 1532) side = 0;
  above *= above * (3 - 2 * above);
  for (int c = 0; c < 3; c++) {
    float a = 0.35f * above;
    float b = side * (grass[c] - shadow[c]) / grass[c];
    float dark = id == 1025 ? a + turn * (b - a) : fminf(hypotf(a, b), 0.38f);
    pixel[c] = (uint8_t)(pixel[c] + weight * (grass[c] * (1 - dark) - pixel[c]) + 0.5f);
  }
}

// Shallow water was painted in three blues. Bring the animated surface
// (711, same images on 700 and 706) and the pebbles (730, 733) to the tone of the depth edges.
static bool BalanceShallows(uint8_t *pixel, int id) {
  static const int shallow[] = {94, 155, 199}, mean[] = {77, 173, 213};
  if (id == 711 || id == 700 || id == 706) {
    for (int c = 0; c < 3; c++)
      pixel[c] = (uint8_t)ClampF(shallow[c] + 0.45f * (pixel[c] - mean[c]) + 0.5f, 0, 255);
    return true;
  }
  if (id != 730 && id != 733) return false;
  float weight = 0.8f * GroundWeight(pixel, shallow, 34, 72);
  for (int c = 0; c < 3; c++)
    pixel[c] = (uint8_t)(pixel[c] + weight * (shallow[c] - pixel[c]) + 0.5f);
  return true;
}

static const int deep_water[] = {56, 123, 172};

static bool IsOpenWater(int id) {
  switch (id) {
    case 710: case 717: case 722: case 726: case 727: case 728: case 729:
    case 735: case 740: case 751: case 758: case 761: case 1698:
      return true;
    default: return false;
  }
}

// Open water has no shading of its own, so every tint shows as a square.
// Put it on one tone and keep crests, rings and the shallow rim.
static void LevelOpenWater(uint8_t *rgba, int id) {
  for (int i = 0; i < kHdTileSize * kHdTileSize; i++) {
    uint8_t *pixel = rgba + 4 * i;
    float weight = GroundWeight(pixel, deep_water, 18, 32);
    // The dark water around a single post ends before the tile does.
    if (id == 761 && pixel[2] > pixel[0] + 40) {
      float dx = i % kHdTileSize - 31.5f, dy = i / kHdTileSize - 31.5f;
      float t = ClampF((sqrtf(dx * dx + dy * dy) - 21.0f) / 10.0f, 0, 1);
      weight = fmaxf(weight * t, t * t * (3.0f - 2.0f * t));
    }
    for (int c = 0; c < 3; c++)
      pixel[c] = (uint8_t)(pixel[c] + weight * (deep_water[c] - pixel[c]) + 0.5f);
  }
}

static bool IsRampartEmblem(int id) {
  return id == 1165 || id == 1171 || id == 1172 || id == 1177 ||
         id == 1235 || id == 1236 || id == 1237 || id == 1241;
}

// The eye was painted on a lighter blue. Keep its ink and put it on the
// same surface as the plain rampart (1136).
static void BalanceEmblem(uint8_t *pixel) {
  static const int ink[] = {30, 44, 52};
  static const int floor[] = {40, 111, 129};
  float t = ClampF((pixel[0] + pixel[1] + pixel[2] - 130) / 135.0f, 0, 1);
  for (int c = 0; c < 3; c++)
    pixel[c] = (uint8_t)(ink[c] + t * (floor[c] - ink[c]) + 0.5f);
}

// The inner rampart corners, gate plinths and gates are assembled from tiles that already went
// through HdTile_BalanceGround. A second pass would shift their stone.
static bool IsPrebalanced(int id) {
  if (id >= kDesertVariant) return true;
  // South gate: walls and grating (1535-1565), open passage (3518-3523).
  if ((id >= 1535 && id <= 1546 && id != 1541) || (id >= 1559 && id <= 1565) ||
      id == 1550 || id == 1552 || id == 1555 || (id >= 3518 && id <= 3523))
    return true;
  // Green boulders and the pond ruin, painted in the tones of the statues.
  if ((id >= 2949 && id <= 2966) || id == 3035 || id == 3083 || id == 3085 ||
      (id >= 3055 && id <= 3081))
    return true;
  // Round trees, all composed from one crown with its ground already level.
  if ((id >= 0 && id <= 2) || (id >= 5 && id <= 14) ||
      (id >= 16 && id <= 23) || (id >= 28 && id <= 31) ||
      (id >= 34 && id <= 39) || id == 41 || (id >= 44 && id <= 46) ||
      (id >= 49 && id <= 50) || id == 56 || (id >= 68 && id <= 70) ||
      (id >= 77 && id <= 79) || (id >= 83 && id <= 84) ||
      (id >= 89 && id <= 90) || id == 96 || (id >= 117 && id <= 121) ||
      (id >= 123 && id <= 124) || (id >= 126 && id <= 127) ||
      (id >= 130 && id <= 131) || (id >= 137 && id <= 138) || id == 148 ||
      id == 162 || id == 168 || (id >= 174 && id <= 178) ||
      (id >= 181 && id <= 182) || id == 185 || id == 190 || id == 203 ||
      id == 205 || (id >= 214 && id <= 217) || id == 222 || id == 241 ||
      (id >= 811 && id <= 813) || id == 816 || (id >= 989 && id <= 991) ||
      id == 1092 || (id >= 1094 && id <= 1101) || id == 1527 ||
      (id >= 1553 && id <= 1554) || id == 2470)
    return true;
  // River of area 15: waterfalls, posts and banks built from finished tiles.
  if ((id >= 694 && id <= 708 && id != 700 && id != 706) ||
      (id >= 714 && id <= 716) || (id >= 776 && id <= 779) ||
      (id >= 781 && id <= 788) || id == 797 || id == 718 || id == 762 ||
      id == 763 || id == 767 || id == 768 || id == 769 || id == 772 ||
      (id >= 804 && id <= 808) || id == 928 || id == 933 || id == 1697)
    return true;
  // Dry meadow of area 15 on one ground tone, with its cliffs and stairs.
  if ((id >= 737 && id <= 739) || (id >= 741 && id <= 744) ||
      id == 748 || id == 749 || id == 750 || (id >= 753 && id <= 757) ||
      id == 764 || id == 765 || id == 770 || id == 771 ||
      (id >= 773 && id <= 775) || id == 780 || (id >= 789 && id <= 796) ||
      (id >= 798 && id <= 803) || id == 810 || id == 230 || id == 371 ||
      id == 388 || id == 389 || id == 546 || id == 724 || id == 725 ||
      id == 732 || id == 734 || id == 1932 || id == 1933 ||
      (id >= 3040 && id <= 3042))
    return true;
  // Cliff tops, slopes and their end pieces, built from finished cliffs.
  if (id == 265 || id == 268 || id == 549 || (id >= 1358 && id <= 1360) ||
      id == 1387 || (id >= 1840 && id <= 1843) || (id >= 1872 && id <= 1874) ||
      id == 1917 || id == 1918)
    return true;
  switch (id) {
    // Dry bush and the edges of sand patches in the dry meadow.
    case 1764: case 1765: case 1766: case 1768: case 1775: case 1776:
    case 1784: case 1785: case 1786: case 1797: case 1799: case 1800:
    case 1801: case 1812: case 1825: case 1829: case 1834: case 1877:
    case 1882: case 1883: case 1884: case 1892: case 1901: case 1903:
    case 1904: case 1906: case 1909: case 1910: case 1911: case 1912:
    case 1913: case 1916:
    // Cliff tips and stair sides in the dry meadow.
    case 907: case 1346: case 1642: case 1931: case 1934: case 1935:
    case 1936: case 1937: case 1938: case 2486: case 2487: case 2488:
    case 2489: case 2490:
    // Stair head in green grass and the stone landing in the water.
    case 384: case 385: case 916: case 917: case 918: case 919:
    // Single pieces of areas 21, 23, 54 and 55: junctions, posts, green stones.
    case 195: case 203: case 205: case 214: case 536: case 538: case 550:
    case 551: case 552: case 553: case 569: case 680: case 683: case 853:
    case 902: case 923: case 925: case 927: case 1285: case 1317: case 1839:
    case 1869: case 1870: case 2484: case 2485: case 2491: case 2492:
    case 2493: case 2494: case 3036: case 3037: case 3038: case 3039:
    // Open water and mooring posts beside the bridge of area 45.
    case 926: case 1311: case 1696:
    // Inner court of area 30: paving, palace entrance, ground in the tone of 742.
    // 1927 is plain sand with the art of 198.
    case 1387: case 1320: case 1321: case 1322: case 1323: case 1330: case 1333: case 1335:
    case 1337: case 1338: case 1339: case 1342: case 1345: case 1347: case 1348:
    case 1349: case 1350: case 1351: case 1352: case 1353: case 1354: case 1355:
    case 1356: case 1358: case 1360: case 1362: case 1363: case 1364: case 1365:
    case 1366: case 1370: case 1371: case 1372: case 1373: case 1374: case 1375:
    case 1376: case 1377: case 1378: case 1379: case 1380: case 1381: case 1382:
    case 1383: case 1384: case 1385: case 1388: case 1390: case 1392: case 1393:
    case 1394: case 1399: case 1400: case 1927:
    // Wooden bridge of area 29 with the posts and the tree beside it.
    case 271: case 1094: case 1096: case 1098: case 1100: case 1287: case 1288:
    case 1290: case 1291: case 1292: case 1293: case 1294: case 1295: case 1296:
    case 1297: case 1298: case 1299: case 1300: case 1301: case 1302: case 1303:
    case 1304: case 1305: case 1306: case 1307: case 1308: case 1309: case 1310:
    case 1313: case 1314: case 1315: case 1316:
    // Area 26: tree in front of the cliff and tree roots on the cliff edge.
    case 981: case 982: case 1070: case 1092: case 1093: case 1095: case 1097:
    case 1099: case 1101:
    // Cobbled path east of the castle bridge and the square at its end.
    case 1238: case 1239: case 1240: case 1243: case 1244: case 1245: case 1246:
    case 1247: case 1250:
    // Large liftable rock, and tree crowns below a cliff.
    case 877: case 878: case 884: case 885: case 989: case 990: case 1527:
    case 2470:
    // Witch hut and troughs, graveyard, sanctuary with its red trees, crater
    // centres, small tree and cliff edges of the remaining light world areas.
    case 233: case 234: case 235: case 237: case 238: case 239: case 243:
    case 244: case 245: case 246: case 247: case 539: case 826: case 827:
    case 828: case 829: case 830: case 831: case 833: case 834: case 835:
    case 836: case 838: case 839: case 840: case 841: case 842: case 843:
    case 845: case 846: case 847: case 848: case 849: case 850: case 851:
    case 852: case 854: case 855: case 856: case 857: case 858: case 859:
    case 860: case 861: case 862: case 863: case 864: case 865: case 866:
    case 867: case 868: case 869: case 870: case 871: case 872: case 873:
    case 874: case 875: case 876: case 879: case 880: case 881: case 882:
    case 883: case 886: case 887: case 888: case 889: case 890: case 891:
    case 892: case 895: case 896: case 897: case 908: case 909: case 910:
    case 911: case 912: case 913: case 914: case 1065: case 1066: case 1067:
    case 1068: case 1477: case 1478: case 1481: case 1482: case 1517: case 1518:
    case 1519: case 1520: case 1521: case 1522: case 1523: case 1524: case 1526:
    case 1528: case 2421: case 2796: case 2797: case 2798:
    // Olive trees and cliff shadows of area 39.
    case 1571: case 1572: case 1599: case 1601: case 1602: case 1603: case 1604:
    case 1605: case 1606: case 1607: case 1608: case 1609: case 1610: case 1611:
    case 1612: case 1613: case 1614: case 1615: case 1616: case 1617: case 1618:
    case 1619: case 1620: case 1621: case 1622: case 1623: case 1624: case 1625:
    case 1626: case 1627: case 1628: case 1629: case 1630: case 1631: case 1632:
    case 1633: case 1635: case 1636: case 1637: case 1638: case 1639:
    // Sand around craters and cliff feet, in the tone of 198.
    case 199: case 204: case 485: case 542: case 599: case 1919: case 1921:
    // Death Mountain with its chasm, forest hollows, blue village houses, witch
    // hut in 0x16, stone gate in 0x26 and the last single tiles.
    case 34: case 66: case 74: case 87: case 92: case 93: case 107:
    case 109: case 111: case 112: case 258: case 259: case 319: case 320:
    case 324: case 325: case 338: case 356: case 363:
    case 367: case 375: case 378: case 545: case 547: case 555: case 556:
    case 557: case 558: case 559: case 560: case 561: case 571: case 572:
    case 573: case 574: case 576: case 577: case 578: case 579: case 580:
    case 581: case 582: case 583: case 584: case 585: case 586: case 587:
    case 588: case 589: case 590: case 592: case 593: case 594: case 595:
    case 597: case 598: case 600: case 601: case 602: case 603: case 604:
    case 605: case 606: case 607: case 608: case 609: case 610: case 611:
    case 612: case 613: case 614: case 615: case 616: case 617: case 622:
    case 624: case 625: case 626: case 632: case 633: case 634: case 635:
    case 636: case 637: case 638: case 639: case 640: case 641: case 642:
    case 643: case 644: case 645: case 646: case 647: case 648: case 649:
    case 650: case 651: case 652: case 653: case 654: case 655: case 657:
    case 658: case 659: case 660: case 661: case 662: case 663: case 664:
    case 665: case 666: case 667: case 668: case 670: case 671: case 672:
    case 673: case 674: case 675: case 676: case 677: case 678: case 679:
    case 681: case 682: case 690: case 691: case 692: case 693: case 811:
    case 812: case 813: case 814: case 815: case 816: case 817: case 818:
    case 819: case 936: case 937: case 938: case 939: case 940: case 942:
    case 943: case 944: case 945: case 946: case 947: case 948: case 949:
    case 950: case 951: case 952: case 953: case 954: case 955: case 956:
    case 957: case 958: case 959: case 960: case 961: case 963: case 964:
    case 965: case 967: case 968: case 1064: case 1073: case 1076: case 1077:
    case 1451: case 1452: case 1453: case 1454: case 1455: case 1456: case 1457:
    case 1458: case 1459: case 1460: case 1461: case 1462: case 1463: case 1464:
    case 1465: case 1466: case 1467: case 1468: case 1469: case 1470: case 1471:
    case 1472: case 1473: case 1474: case 1475: case 1476: case 1479: case 1480:
    case 1483: case 1484: case 1485: case 1486: case 1487: case 1488: case 1489:
    case 1490: case 1491: case 1492: case 1493: case 1494: case 1495: case 1496:
    case 1497: case 1498: case 1499: case 1500: case 1501: case 1502: case 1503:
    case 1504: case 1505: case 1506: case 1507: case 1508: case 1509: case 1510:
    case 1511: case 1512: case 1513: case 1514: case 1515: case 1516: case 1573:
    case 1574: case 1575: case 1576: case 1577: case 1578: case 1579: case 1580:
    case 1581: case 1582: case 1583: case 1584: case 1585: case 1586: case 1587:
    case 1588: case 1589: case 1590: case 1591: case 1592: case 1593: case 1594:
    case 1595: case 1596: case 1597: case 1598: case 1643: case 1644: case 1645:
    case 1647: case 1648: case 1649: case 1650: case 1651: case 1652: case 1653:
    case 1655: case 1844: case 1845: case 1846: case 1847: case 1848: case 1849:
    case 1850: case 1851: case 1852: case 1853: case 1854: case 1855: case 1856:
    case 1857: case 1858: case 1859: case 1860: case 1861: case 1862: case 1863:
    case 1864: case 1865: case 1866: case 1867: case 1868: case 2404: case 2405:
    case 2406: case 2407: case 2408: case 2409: case 2410: case 2411: case 2412:
    case 2413: case 2414: case 2415: case 2416: case 2417: case 2418: case 2419:
    case 2420: case 2471: case 2472: case 2826: case 2827: case 2828: case 3082:
    case 3084: case 3086:
    // Desert: edges of sand patches, skeletons, cave head and cliff pieces.
    // The first four had been mirrored copies and need their own entry there.
    case 766: case 1343: case 1832: case 1890:
    case 904: case 905: case 1711: case 1712: case 1713: case 1714: case 1715:
    case 1717: case 1718: case 1819: case 1824: case 1828: case 1835: case 1836:
    case 1837: case 1838: case 1875: case 1876: case 1878: case 1879: case 1880:
    case 1881: case 1885: case 1886: case 1887: case 1888: case 1889: case 1891:
    case 1893: case 1894: case 1895: case 1896: case 1897: case 1898: case 1899:
    case 1900: case 1902: case 1905: case 1907: case 1908: case 1914:
    // Grass banks around shallow water.
    case 712: case 713: case 723: case 731: case 745: case 746: case 747: case 752:
    case 899: case 2819: case 2820: case 2821: case 2822: case 2823:
    case 2967: case 2968: case 2969: case 2970:
    // Depth edges, light side already on the shallow tone.
    case 710: case 722: case 727: case 729: case 735: case 751: case 758: case 1698:
    case 1103: case 1104: case 1107: case 1109: case 1110:
    case 1114: case 1115: case 1124: case 1149: case 1222: case 1223:
    case 1224: case 1225: case 1226: case 1227: case 1228: case 1231:
    case 1234:
    case 1137: case 1138: case 1153: case 1155: case 1232: case 1233:
      return true;
    default: return false;
  }
}

void HdTile_BalanceGround(uint8_t *rgba, const uint8_t *bank, int id) {
  if (IsOpenWater(id)) LevelOpenWater(rgba, id);
  if (IsPrebalanced(id)) return;
  const bool context = id >= kContextVariant + 1135 && id <= kContextVariant + 1534;
  if (context) id -= kContextVariant;
  if (id == 266 || id == 669 || id == 821 || id == 935 || id == 1566 || id == 1567)
    ComposeFence(rgba, id);
  // Align both ends of a tower with the straight run (1102/1181).
  // Walk outwards so the next source pixel is still untouched.
  if (id == 1131 || id == 1179 || id == 1139 || id == 1217) {
    bool west = id == 1131 || id == 1139;
    bool upper = id == 1131 || id == 1179;
    for (int d = 0; d < 24; d++) {
      int y = upper ? kHdTileSize - 1 - d : d;
      for (int u = 5; u <= 10; u++) {
        int x = west ? kHdTileSize - 1 - u : u;
        uint8_t *dst = rgba + 4 * (y * kHdTileSize + x);
        const uint8_t *src = dst + (west ? -4 : 4);
        for (int c = 0; c < 3; c++)
          dst[c] = (src[c] * (24 - d) + dst[c] * d + 12) / 24;
      }
    }
  }
  if ((id == 1207 || id == 1210) && bank) {
    ComposeBasinCorner(rgba, bank, id == 1207);
    bank = NULL;
  }
  if (id == 1166 || id == 1218) BendInnerOutline(rgba, id);
  if (id == 1161 || id == 1162) LiftOpeningCoping(rgba);
  if (IsWallTurn(id) && bank) {
    JoinWallTurn(rgba, bank);
    bank = NULL;
  }
  // The paving and the wall outlines reach down to the basin coping.
  if (id == 1208 || id == 1209 || id == 1534) {
    static const uint8_t rows[] = {30, 29, 28, 29, 30, 31, 30, 29, 28, 29};
    for (int y = 32; y < 42; y++)
      memcpy(rgba + 4 * y * kHdTileSize, rgba + 4 * rows[y - 32] * kHdTileSize, 4 * kHdTileSize);
  }
  if (UsesRampartShadow(id) && bank) {
    ExtendRampartShadow(rgba, bank, id);
    bank = NULL;
  }
  if (id == 1530 || id == 1531) ComposeRearParapet(rgba, id);
  if ((id == 1108 || id == 1132 || id == 1180) && bank) {
    ExtendMasonry(rgba, bank);
    bank = NULL;
  }
  // The two wall blocks under the rampart opening have no central bracket.
  // Continue the plain course of 1116 across both ends of each block.
  if (id == 1175 || id == 1176 || id == 1121 || id == 1229) {
    for (int y = 0; y < kHdTileSize / 2; y++) {
      uint8_t *row = rgba + y * kHdTileSize * 4;
      for (int x = 0; x < 12; x++) {
        if (id != 1121) memcpy(row + 4 * x, row + 4 * (23 - x), 4);
        if (id != 1229) memcpy(row + 4 * (63 - x), row + 4 * (40 + x), 4);
      }
    }
  }
  // The lower half of the descending fence post overlaps the cliff tile.
  if (id == 1525 && bank) {
    const int half = kHdTileSubtileSize;
    for (int y = 0; y < half; y++)
      memcpy(rgba + 4 * (y * kHdTileSize + half),
             bank + 4 * ((y + half) * kHdTileSize), 4 * half);
    bank = NULL;
  }
  // Mirror the west bank fence art (822 and 2818) for the east bank,
  // and the right-hand stone edging (1267) for the left bridge edge.
  // Its Map8 words differ in palette/ground, so auto-flip cannot match it.
  if (id == 270 || id == 823 || id == 1569 || id == 1549) {
    for (int y = 0; y < kHdTileSize; y++) {
      uint8_t *row = rgba + y * kHdTileSize * 4;
      for (int x = 0; x < kHdTileSize / 2; x++) {
        uint8_t *left = row + x * 4;
        uint8_t *right = row + (kHdTileSize - 1 - x) * 4;
        uint8_t tmp[4];
        memcpy(tmp, left, 4);
        memcpy(left, right, 4);
        memcpy(right, tmp, 4);
      }
    }
  }
  // The straight cliff lip and its left approach picked up a sliver of
  // the previous sheet row. Mirror clean grass above the first grass blades.
  if (id == 364 || id == 487) {
    const int row_bytes = kHdTileSize * 4;
    const int clean_row = 5;
    for (int y = 0; y < clean_row; y++)
      memcpy(rgba + y * row_bytes, rgba + (2 * clean_row - 1 - y) * row_bytes, row_bytes);
  }
  if (id == 124 || id == 130 || id == 131 || (id >= 134 && id <= 136) || id == 148 || id == 149 ||
      id == 156 || id == 217 || id == 231 || id == 232)
    FeatherRootShadow(rgba, id);
  // These interior canopy tiles have no exposed ground. Applying the grass
  // curve here flattens the leaf highlights into sharply bounded patches.
  if ((id >= 0 && id <= 2) || (id >= 17 && id <= 22) || (id >= 28 && id <= 30))
    return;
  bool inside_crown[kHdTileSize] = {false};
  for (int i = 0; i < kHdTileSize * kHdTileSize; i++) {
    uint8_t *pixel = rgba + i * 4;
    if (!pixel[3]) continue;
    int x = i % kHdTileSize;
    int y = i / kHdTileSize;
    // Keep the two outlines independent. The outside edge continues
    // down to the lower mitre, while the inset starts at the upper sill.
    if (id == 1156 || id == 1183 || ((id == 1140 || id == 1547) && y <= 34) ||
        ((id == 1157 || id == 1215) && y >= 54)) {
      bool left = id == 1156 || id == 1140 || id == 1157;
      int u = left ? x : kHdTileSize - 1 - x;
      if (u == 1 || u == 2) memcpy(pixel, (uint8_t[]){71, 48, 29}, 3);
    }
    // The straight coping and its two mitred ends share the same bevel.
    if ((id == 1208 || id == 1209 || id == 1534) && y >= 42) {
      int edge = id == 1208 ? 63 - x : (id == 1209 ? x : 64);
      if (y >= 56) {
        memcpy(pixel, (uint8_t[]){39, 110, 128}, 3);
      } else if (edge >= 56 - y) {
        if (y >= 54) memcpy(pixel, (uint8_t[]){55, 45, 37}, 3);
        else if (y >= 44) memcpy(pixel, (uint8_t[]){202, 180, 138}, 3);
        else memcpy(pixel, (uint8_t[]){96, 76, 56}, 3);
      }
    }
    if (IsRampartEmblem(id)) {
      BalanceEmblem(pixel);
      continue;
    }
    if (BalanceShallows(pixel, id)) continue;
    if (BalanceRampart(pixel, id, x, y, context)) continue;
    // The opening ends on a narrow row of capstones above the front wall.
    if ((id == 1175 || id == 1176) && y < 12 && (id == 1175 ? x >= 32 : x < 32)) {
      int seam = x % 16;
      int delta = seam == 0 || y == 0 ? -65 : seam == 1 || y == 1 ? 12 : 0;
      pixel[0] = 220 + delta;
      pixel[1] = 200 + delta;
      pixel[2] = 164 + delta;
    }

    // Carry the brick colour to the edges of the sloping faces.
    if ((id == 1131 || id == 1179 || id == 1122 || id == 1218) &&
        pixel[1] > pixel[0] && pixel[1] > 100) {
      pixel[0] = (uint8_t)ClampF(pixel[1] + 14, 0, 255);
      pixel[2] = pixel[1] - 35;
    }
    // Remove grass colour bleeding into the stone above the plinth.
    if (y >= 30 && y < 46 && pixel[1] > pixel[0] - 6 &&
        ((id == 1178 && x >= 40 && x < 58) || (id == 1220 && x >= 6 && x < 30)))
      memcpy(pixel, rgba + 4 * (y * kHdTileSize + (id == 1178 ? 35 : 2)), 3);
    // The west tower casts a half-tile shadow on the paving. On the last
    // block only its upper left quadrant is in shade (Map8 0x0d2e).
    if ((id == 1533 || id == 1548) && x < 32 && (id == 1533 || y < 32)) {
      float dark = 0.53f + 0.47f * ClampF((x - 26) / 6.0f, 0, 1);
      // Begin with a soft slope, like a shadow cast from the lower left.
      if (id == 1533 && context) dark = fmaxf(dark, 1.0f - 0.47f * ClampF((y - 4 - x * 0.5f) / 10.0f, 0, 1));
      if (id == 1548) dark = fmaxf(dark, 0.53f + 0.47f * ClampF((y - 26) / 6.0f, 0, 1));
      for (int c = 0; c < 3; c++) pixel[c] = (uint8_t)(pixel[c] * dark + 0.5f);
      continue;
    }
    // The left and right ends of the tall grass taper into open meadow.
    if (id == 894 || id == 898 || id == 900) {
      float strength = 0.42f;
      if (id != 894) {
        int dx = id == 900 ? kHdTileSize - 1 - x : x;
        strength *= ClampF((48 - dx - i / kHdTileSize) / 28.0f, 0, 1);
      }
      for (int c = 0; c < 3; c++)
        pixel[c] = (uint8_t)(grass[c] + strength * (pixel[c] - grass[c]) + 0.5f);
      continue;
    }
    // Replace sky-facing grass above the riverbank crown with the bank.
    if (bank && !inside_crown[x]) {
      float background = GroundWeight(pixel, grass, 22, 46);
      if (id >= 929 && id <= 932) {
        // The bright fringe above this crown belongs to the old meadow.
        // Follow the darker outline to keep the highlights inside the leaves.
        background = (pixel[0] < 115 && pixel[1] < 150) ? 0.0f : 1.0f;
      }
      if (background == 0.0f) inside_crown[x] = true;
      for (int c = 0; c < 3; c++)
        pixel[c] = (uint8_t)(pixel[c] + background * (bank[i * 4 + c] - pixel[c]) + 0.5f);
    }
    if (id == 159 || id == 161 || id == 163 || id == 171 || id == 197 || id == 263 ||
        id == 379 || id == 381 || id == 507 || id == 514 || id == 518 || id == 525)
      RepairPathEdge(pixel, id, x, i / kHdTileSize);
    const int *base = pixel[2] > pixel[1] ? deep_water : (pixel[0] > pixel[1] ? path_ground : grass);
    float gain = 0.74f * GroundWeight(pixel, base, 26, 56);
    for (int c = 0; c < 3; c++)
      pixel[c] = (uint8_t)(pixel[c] + gain * (base[c] - pixel[c]) + 0.5f);
    // The inner face of the turn has the lighter stone of the wall above.
    if ((id == 1204 || id == 1558) && x >= 36 && y < 58) {
      static const int face[] = {205, 181, 127}, lit[] = {214, 200, 166};
      float weight = GroundWeight(pixel, face, 16, 44);
      for (int c = 0; c < 3; c++)
        pixel[c] = (uint8_t)(pixel[c] + weight * (lit[c] - face[c]) + 0.5f);
    }
    if ((id >= 236 && id <= 372) || id == 450 || id == 468 || id == 469 || id == 1221)
      BlendGrassShadow(pixel, id, x + 0.5f, i / kHdTileSize + 0.5f);
    if (id == 1203 || id == 1206 || id == 1025 || (id >= 1530 && id <= 1532))
      PaintCornerShade(pixel, id, x, y);
  }
}

void HdTile_ComputeTileMeanRgb(const uint8_t *rgba, int width, int height,
                               uint8_t out_rgb[3]) {
  if (!out_rgb) return;
  if (!rgba || width <= 0 || height <= 0) {
    out_rgb[0] = 128;
    out_rgb[1] = 128;
    out_rgb[2] = 128;
    return;
  }
  uint64_t rs = 0, gs = 0, bs = 0, count = 0;
  size_t total = (size_t)width * (size_t)height;
  for (size_t i = 0; i < total; i++) {
    uint8_t a = rgba[i * 4 + 3];
    if (a >= 128) {
      rs += rgba[i * 4 + 0];
      gs += rgba[i * 4 + 1];
      bs += rgba[i * 4 + 2];
      count++;
    }
  }
  if (count == 0) {
    out_rgb[0] = 128;
    out_rgb[1] = 128;
    out_rgb[2] = 128;
    return;
  }
  out_rgb[0] = (uint8_t)((rs + count / 2) / count);
  out_rgb[1] = (uint8_t)((gs + count / 2) / count);
  out_rgb[2] = (uint8_t)((bs + count / 2) / count);
}

// ---------------------------------------------------------------------------
// Registry & hash table management
// ---------------------------------------------------------------------------

void HdTile_RegistryInit(HdTileRegistry *reg) {
  memset(reg, 0, sizeof(*reg));
  reg->schema_version = 1;
  reg->scale = kHdTileScale;
  reg->tile_size = kHdTileSize;
  reg->subtile_size = kHdTileSubtileSize;
  reg->max_atlas_dim = 2048;
  reg->max_decoded_bytes = 16 * 1024 * 1024;
}

void HdTile_RegistryFree(HdTileRegistry *reg) {
  if (!reg) return;
  free(reg->entries);
  free(reg->map16_table);
  free(reg->map8_table);
  free(reg->corner_table);
  memset(reg, 0, sizeof(*reg));
}

static bool EnsureMap16Capacity(HdTileRegistry *reg, int needed) {
  if (reg->map16_cap >= needed * 2) return true;
  int new_cap = reg->map16_cap ? reg->map16_cap * 2 : 64;
  while (new_cap < needed * 2) new_cap *= 2;
  HdTileMap16Slot *nt = (HdTileMap16Slot *)calloc((size_t)new_cap, sizeof(*nt));
  if (!nt) return false;
  int mask = new_cap - 1;
  for (int i = 0; i < reg->map16_cap; i++) {
    if (!reg->map16_table[i].used) continue;
    int idx = (int)(Mix64(reg->map16_table[i].key) & (uint64_t)mask);
    while (nt[idx].used) idx = (idx + 1) & mask;
    nt[idx] = reg->map16_table[i];
  }
  free(reg->map16_table);
  reg->map16_table = nt;
  reg->map16_cap = new_cap;
  return true;
}

static bool EnsureMap8Capacity(HdTileRegistry *reg, int needed) {
  if (reg->map8_cap >= needed * 2) return true;
  int new_cap = reg->map8_cap ? reg->map8_cap * 2 : 256;
  while (new_cap < needed * 2) new_cap *= 2;
  HdTileMap8Slot *nt = (HdTileMap8Slot *)calloc((size_t)new_cap, sizeof(*nt));
  if (!nt) return false;
  int mask = new_cap - 1;
  for (int i = 0; i < reg->map8_cap; i++) {
    if (!reg->map8_table[i].used) continue;
    uint64_t h = Mix64(reg->map8_table[i].words_key ^ ((uint64_t)reg->map8_table[i].scene * 0x9e3779b97f4a7c15ULL));
    int idx = (int)(h & (uint64_t)mask);
    while (nt[idx].used) idx = (idx + 1) & mask;
    nt[idx] = reg->map8_table[i];
  }
  free(reg->map8_table);
  reg->map8_table = nt;
  reg->map8_cap = new_cap;
  return true;
}

static bool EnsureCornerCapacity(HdTileRegistry *reg, int needed) {
  if (reg->corner_cap >= needed * 2) return true;
  int new_cap = reg->corner_cap ? reg->corner_cap * 2 : 256;
  while (new_cap < needed * 2) new_cap *= 2;
  HdTileCornerSlot *nt = (HdTileCornerSlot *)calloc((size_t)new_cap, sizeof(*nt));
  if (!nt) return false;
  int mask = new_cap - 1;
  for (int i = 0; i < reg->corner_cap; i++) {
    if (!reg->corner_table[i].used) continue;
    int idx = (int)(Mix64((uint64_t)reg->corner_table[i].key) & (uint64_t)mask);
    while (nt[idx].used) idx = (idx + 1) & mask;
    nt[idx] = reg->corner_table[i];
  }
  free(reg->corner_table);
  reg->corner_table = nt;
  reg->corner_cap = new_cap;
  return true;
}

static void InsertMap16(HdTileRegistry *reg, HdTileSceneGroup scene,
                        uint16_t map16_id, uint16_t slot) {
  uint64_t key = ((uint64_t)scene << 32) | (uint64_t)map16_id;
  int mask = reg->map16_cap - 1;
  int idx = (int)(Mix64(key) & (uint64_t)mask);
  while (reg->map16_table[idx].used) {
    if (reg->map16_table[idx].key == key) {
      // Keep the first registered tile when flip variants share a map16_id.
      return;
    }
    idx = (idx + 1) & mask;
  }
  reg->map16_table[idx].key = key;
  reg->map16_table[idx].slot = slot;
  reg->map16_table[idx].used = 1;
}

static void InsertMap8(HdTileRegistry *reg, HdTileSceneGroup scene,
                       const uint16_t words[4], uint16_t slot,
                       uint8_t flags, uint8_t explicit_entry) {
  uint64_t key = PackMap8Words(words[0], words[1], words[2], words[3]);
  int mask = reg->map8_cap - 1;
  uint64_t h = Mix64(key ^ ((uint64_t)scene * 0x9e3779b97f4a7c15ULL));
  int idx = (int)(h & (uint64_t)mask);
  while (reg->map8_table[idx].used) {
    HdTileMap8Slot *s = &reg->map8_table[idx];
    if (s->scene == (uint8_t)scene && s->words_key == key) {
      if (explicit_entry && !s->explicit_entry) {
        s->slot = slot;
        s->flags = flags;
        s->explicit_entry = 1;
      }
      return;
    }
    idx = (idx + 1) & mask;
  }
  reg->map8_table[idx].words_key = key;
  reg->map8_table[idx].scene = (uint8_t)scene;
  reg->map8_table[idx].flags = flags;
  reg->map8_table[idx].used = 1;
  reg->map8_table[idx].explicit_entry = explicit_entry;
  reg->map8_table[idx].slot = slot;
}

static void InsertCornerBit(HdTileRegistry *reg, HdTileSceneGroup scene,
                            uint16_t tile_word, uint8_t corner_bit) {
  uint32_t key = ((uint32_t)scene << 16) | (uint32_t)tile_word;
  int mask = reg->corner_cap - 1;
  int idx = (int)(Mix64((uint64_t)key) & (uint64_t)mask);
  while (reg->corner_table[idx].used) {
    if (reg->corner_table[idx].key == key) {
      reg->corner_table[idx].corner_mask |= corner_bit;
      return;
    }
    idx = (idx + 1) & mask;
  }
  reg->corner_table[idx].key = key;
  reg->corner_table[idx].corner_mask = corner_bit;
  reg->corner_table[idx].used = 1;
}

static uint8_t LookupCornerMask(const HdTileRegistry *reg, HdTileSceneGroup scene,
                                uint16_t tile_word) {
  if (!reg->corner_table || reg->corner_cap <= 0) return 0;
  uint32_t key = ((uint32_t)scene << 16) | (uint32_t)tile_word;
  int mask = reg->corner_cap - 1;
  int idx = (int)(Mix64((uint64_t)key) & (uint64_t)mask);
  while (reg->corner_table[idx].used) {
    if (reg->corner_table[idx].key == key)
      return reg->corner_table[idx].corner_mask;
    idx = (idx + 1) & mask;
  }
  return 0;
}

bool HdTile_RegistryAddTile(HdTileRegistry *reg, const HdTileEntry *entry) {
  if (!reg || !entry || !entry->id[0] || !HdTile_IsSafeRelativePath(entry->file))
    return false;
  if (entry->scene_group == kHdScene_None || (int)entry->scene_group > 5)
    return false;
  const HdTileGroup group = HdTile_GroupOfScene(entry->scene_group);
  if (reg->group_count[group] >= kHdTileMaxEntries)
    return false;
  for (int i = 0; i < reg->entry_count; i++) {
    if (strcmp(reg->entries[i].id, entry->id) == 0)
      return false;  // duplicate ID
  }
  if (reg->entry_count >= reg->entry_cap) {
    int new_cap = reg->entry_cap ? reg->entry_cap * 2 : 32;
    if (new_cap > kHdTileMaxEntries * kHdTileGroupCount)
      new_cap = kHdTileMaxEntries * kHdTileGroupCount;
    HdTileEntry *ne = (HdTileEntry *)realloc(reg->entries, (size_t)new_cap * sizeof(*ne));
    if (!ne) return false;
    reg->entries = ne;
    reg->entry_cap = new_cap;
  }
  int slot_0 = reg->entry_count;
  uint16_t slot_1 = (uint16_t)(slot_0 + 1);
  reg->entries[slot_0] = *entry;
  if (reg->entries[slot_0].frame_count == 0) {
    reg->entries[slot_0].frame_count = 1;
    snprintf(reg->entries[slot_0].frame_files[0], kHdTileMaxPathLen, "%s", entry->file);
  }
  reg->entry_count++;
  reg->group_count[group]++;

  if (entry->map16_count > 0) {
    if (!EnsureMap16Capacity(reg, reg->entry_count * kHdTileMaxMap16Ids))
      return false;
    for (int i = 0; i < entry->map16_count; i++) {
      InsertMap16(reg, entry->scene_group, entry->map16_ids[i], slot_1);
    }
  }

  // Exact + H/V/HV flipped 2x2 word variants (explicit entries win over auto-flips).
  if (!EnsureMap8Capacity(reg, reg->entry_count * 4))
    return false;
  if (!EnsureCornerCapacity(reg, reg->entry_count * 16))
    return false;

  uint16_t variants[4][4];
  memcpy(variants[0], entry->map8_words, sizeof(variants[0]));
  FlipBlockH(entry->map8_words, variants[1]);
  FlipBlockV(entry->map8_words, variants[2]);
  FlipBlockV(variants[1], variants[3]);
  static const uint8_t kVariantFlags[4] = {
    0,
    kHdTileFlag_HFlip,
    kHdTileFlag_VFlip,
    kHdTileFlag_HFlip | kHdTileFlag_VFlip,
  };

  for (int v = 0; v < 4; v++) {
    InsertMap8(reg, entry->scene_group, variants[v], slot_1, kVariantFlags[v], v == 0 ? 1 : 0);
    for (int c = 0; c < 4; c++) {
      uint16_t w = variants[v][c];
      uint16_t tile_idx = w & 0x3ffu;
      reg->tile_idx_filter[entry->scene_group][tile_idx >> 5] |= (1u << (tile_idx & 31));
      InsertCornerBit(reg, entry->scene_group, w, (uint8_t)(1u << c));
    }
  }
  return true;
}

uint16_t HdTile_LookupByMap16(const HdTileRegistry *reg,
                              HdTileSceneGroup scene, uint16_t map16_id) {
  if (!reg || !reg->map16_table || reg->map16_cap <= 0 || scene == kHdScene_None)
    return 0;
  uint64_t key = ((uint64_t)scene << 32) | (uint64_t)map16_id;
  int mask = reg->map16_cap - 1;
  int idx = (int)(Mix64(key) & (uint64_t)mask);
  while (reg->map16_table[idx].used) {
    if (reg->map16_table[idx].key == key)
      return reg->map16_table[idx].slot;
    idx = (idx + 1) & mask;
  }
  return 0;
}

bool HdTile_LookupByMap8Block(const HdTileRegistry *reg,
                              HdTileSceneGroup scene,
                              uint16_t w_tl, uint16_t w_tr,
                              uint16_t w_bl, uint16_t w_br,
                              HdTileMatch *out_match) {
  if (!reg || !reg->map8_table || reg->map8_cap <= 0 || scene == kHdScene_None)
    return false;
  uint64_t key = PackMap8Words(w_tl, w_tr, w_bl, w_br);
  int mask = reg->map8_cap - 1;
  uint64_t h = Mix64(key ^ ((uint64_t)scene * 0x9e3779b97f4a7c15ULL));
  int idx = (int)(h & (uint64_t)mask);
  while (reg->map8_table[idx].used) {
    const HdTileMap8Slot *s = &reg->map8_table[idx];
    if (s->scene == (uint8_t)scene && s->words_key == key) {
      if (out_match) {
        out_match->slot = s->slot;
        out_match->flags = s->flags;
      }
      return true;
    }
    idx = (idx + 1) & mask;
  }
  return false;
}

// Extend grass shadows only where a matching cliff sits directly above.
static int CliffNeighbor(const HdTileRegistry *reg, const uint16_t *vram,
                         uint16_t adr, bool wider, bool higher, int x, int y) {
  uint16_t tl = ReadTilemapWord(vram, adr, wider, higher, x, y);
  if (tl != 0x08a3 && tl != 0x08aa) return -1;
  uint16_t tr = ReadTilemapWord(vram, adr, wider, higher, x + 1, y);
  if (tl == 0x08aa && tr != 0x48a3) return -1;  // Skip common plain grass.
  HdTileMatch match;
  if (!HdTile_LookupByMap8Block(reg, kHdScene_OverworldLightWorld, tl, tr,
          ReadTilemapWord(vram, adr, wider, higher, x, y + 1),
          ReadTilemapWord(vram, adr, wider, higher, x + 1, y + 1), &match) ||
      match.flags != 0) return -1;
  const HdTileEntry *entry = &reg->entries[match.slot - 1];
  return entry->map16_count ? entry->map16_ids[0] : -1;
}

// Some blocks need different art depending on the block below them.
// The parapet above a gate starts over block 1117 and ends over 1120, but
// the map reuses plain wall and battlement blocks there. In the basin, the
// wall shadow ends above open floor and continues below a coping.
static int ContextVariant(int block, const HdTileRegistry *reg, const uint16_t *vram,
                          uint16_t adr, bool wider, bool higher, int x, int y) {
  HdTileMatch match;
  if (!HdTile_LookupByMap8Block(reg, kHdScene_OverworldLightWorld,
          ReadTilemapWord(vram, adr, wider, higher, x, y),
          ReadTilemapWord(vram, adr, wider, higher, x + 1, y),
          ReadTilemapWord(vram, adr, wider, higher, x, y + 1),
          ReadTilemapWord(vram, adr, wider, higher, x + 1, y + 1), &match) ||
      match.flags != 0) return 0;
  const HdTileEntry *entry = &reg->entries[match.slot - 1];
  int id = entry->map16_count ? entry->map16_ids[0] : -1;
  switch (block) {
    case 1111: case 1112: return id == 1117 ? 1184 : id == 1120 ? 1253 : 0;
    case 1135: return id == 1136 ? kContextVariant + block : 0;
    case 1208: case 1534: return id == 1135 ? kContextVariant + block : 0;
    default: return 0;
  }
}

static bool EndsAtChasm(int id) {
  switch (id) {
    case 262: case 325: case 357: case 358: case 435: case 498: case 562: case 563: case 564: case 656: return true;
    default: return false;
  }
}

// Looks at the tiles above and beside a block for the black of the chasm and its first ring.
static bool TouchesChasm(const uint16_t *vram, uint16_t adr, bool wider, bool higher, int x, int y) {
  static const int8_t kAround[6][2] = {{0, -1}, {1, -1}, {-1, 0}, {-1, 1}, {2, 0}, {2, 1}};
  for (int i = 0; i < 6; i++) {
    const uint16_t word = ReadTilemapWord(vram, adr, wider, higher, x + kAround[i][0], y + kAround[i][1]);
    const int tile = word & 0x3ff, row = word >> 10 & 7;
    if ((row == 3 && (tile == 0x1ff || tile == 0x15a || tile == 0x16a)) || (row == 7 && tile == 0x1ff)) return true;
  }
  return false;
}

// The tilemap repeats every 64 tiles. Pick the copy closest to the middle of
// the 256x224 screen; the widescreen picture stays within 32 tiles of it.
static int WorldTile(int cam, int half_screen, int t) {
  int middle = (cam + half_screen) >> 3;
  return middle + (((t - middle + 32) & 63) - 32);
}

int HdTile_AreaAtTile(uint16_t cam_x, uint16_t cam_y, int tx, int ty) {
  int col = WorldTile(cam_x, 128, tx) >> 6;
  int row = WorldTile(cam_y, 112, ty) >> 6;
  col = col < 0 ? 0 : col > 7 ? 7 : col;
  row = row < 0 ? 0 : row > 7 ? 7 : row;
  return row * 8 + col;
}

uint16_t HdTile_DesertVariant(const HdTileRegistry *reg, int overworld_screen,
                              uint16_t slot) {
  int offset;
  switch (overworld_screen) {
    case 0x30: case 0x31: case 0x38: case 0x39: offset = kDesertVariant; break;
    case 0x16: case 0x27: offset = kOliveVariant; break;
    case 0x21: offset = kVillageVariant; break;
    default: return slot;
  }
  if (!reg || slot == 0 || slot > reg->entry_count) return slot;
  const HdTileEntry *entry = &reg->entries[slot - 1];
  if (!entry->map16_count) return slot;
  uint16_t variant = HdTile_LookupByMap16(reg, kHdScene_OverworldLightWorld,
                                          (uint16_t)(offset + entry->map16_ids[0]));
  return variant ? variant : slot;
}

static int DarkVariantOffset(int area) {
  switch (area) {
    case 0x43: case 0x44: case 0x4b: case 0x4c:
    case 0x45: case 0x46: case 0x4d: case 0x4e:
    case 0x47: return kMountainVariant;
    case 0x5b: case 0x5c: case 0x63: case 0x64: return kPyramidVariant;
    case 0x67: return kGoldenVariant;
    default: return 0;
  }
}

uint16_t HdTile_DarkVariant(const HdTileRegistry *reg, int area, uint16_t slot) {
  if (!reg || slot == 0 || slot > reg->entry_count) return slot;
  const HdTileEntry *entry = &reg->entries[slot - 1];
  if (!entry->map16_count) return slot;
  int id = entry->map16_ids[0];
  const bool own = id >= kMountainVariant;
  if (own) id = (id - kMountainVariant) % kDarkVariantRange;
  int offset = DarkVariantOffset(area);
  uint16_t variant = offset ? HdTile_LookupByMap16(reg, kHdScene_OverworldDarkWorld,
                                                   (uint16_t)(offset + id)) : 0;
  if (variant) return variant;
  return own || offset == kMountainVariant ? 0 : slot;
}

bool HdTile_SkipsBackdropMath(int overworld_screen, uint8_t main_layer, uint32_t main_prov) {
  if (main_layer != 5 || main_prov == 0u) return false;
  int offset = DarkVariantOffset(overworld_screen);
  return offset == kMountainVariant || offset == kPyramidVariant;
}

bool HdTile_ResolveAtTilemapPos(const HdTileRegistry *reg,
                                HdTileSceneGroup scene,
                                const uint16_t *vram,
                                uint16_t tilemap_adr,
                                bool wider, bool higher,
                                int tx, int ty,
                                uint16_t tile_word,
                                HdTileMatch *out_match) {
  if (!reg || !vram || scene == kHdScene_None || (int)scene > 5)
    return false;
  uint16_t tile_idx = tile_word & 0x3ffu;
  if (!(reg->tile_idx_filter[scene][tile_idx >> 5] & (1u << (tile_idx & 31))))
    return false;

  // Both overworlds use even-aligned 16x16 Map16 blocks.
  if (scene == kHdScene_OverworldLightWorld || scene == kHdScene_OverworldDarkWorld) {
    int ox = tx & ~1;
    int oy = ty & ~1;
    uint16_t w00 = ReadTilemapWord(vram, tilemap_adr, wider, higher, ox, oy);
    uint16_t w10 = ReadTilemapWord(vram, tilemap_adr, wider, higher, ox + 1, oy);
    uint16_t w01 = ReadTilemapWord(vram, tilemap_adr, wider, higher, ox, oy + 1);
    uint16_t w11 = ReadTilemapWord(vram, tilemap_adr, wider, higher, ox + 1, oy + 1);
    if (HdTile_LookupByMap8Block(reg, scene, w00, w10, w01, w11, out_match)) {
      if (out_match) {
        out_match->origin_x = (uint8_t)(tx & 1);
        out_match->origin_y = (uint8_t)(ty & 1);
        const HdTileEntry *entry = &reg->entries[out_match->slot - 1];
        // The cases below belong to light world blocks.
        int id = scene == kHdScene_OverworldLightWorld && entry->map16_count
            ? entry->map16_ids[0] : -1;
        // A turret flank also occurs in the middle of a straight wall.
        // Only the outside half under a return carries the vertical edge.
        if (!out_match->flags && ((id == 1141 && !(tx & 1)) || (id == 1143 && (tx & 1)))) {
          int inner_x = id == 1141 ? ox + 1 : ox;
          uint16_t above = ReadTilemapWord(vram, tilemap_adr, wider, higher, inner_x, oy - 1);
          if (above == (id == 1141 ? 0x9d03 : 0xdd03)) {
            uint16_t slot = HdTile_LookupByMap16(reg, scene, id == 1141 ? 1140 : 1547);
            if (slot) out_match->slot = slot;
          }
        }
        if (!out_match->flags && (id == 1111 || id == 1112 || id == 1135 || id == 1208 || id == 1534)) {
          int variant = ContextVariant(id, reg, vram, tilemap_adr, wider, higher, ox, oy + 2);
          uint16_t slot = variant ? HdTile_LookupByMap16(reg, scene, variant) : 0;
          if (slot) out_match->slot = slot;
        }
        if (!out_match->flags && id == 1533 &&
            ReadTilemapWord(vram, tilemap_adr, wider, higher, ox, oy - 1) == 0x0d0e) {  // path in the light
          uint16_t slot = HdTile_LookupByMap16(reg, scene, kContextVariant + 1533);
          if (slot) out_match->slot = slot;
        }
        if (EndsAtChasm(id) && TouchesChasm(vram, tilemap_adr, wider, higher, ox, oy)) {
          uint16_t slot = HdTile_LookupByMap16(reg, scene, (uint16_t)(kChasmVariant + id));
          if (slot) out_match->slot = slot;
        }
        if (id == 52 || id == 158 || id == 380) {
          int above = CliffNeighbor(reg, vram, tilemap_adr, wider, higher, ox, oy - 2);
          if (above == 629) out_match->flags |= kHdTileFlag_CliffLeft;
          if (above == 685) out_match->flags |= kHdTileFlag_CliffRight;
        }
      }
      return true;
    }
    return false;
  }

  // Indoors / other scenes may align 2x2 blocks to even or odd coordinates.
  uint8_t cmask = LookupCornerMask(reg, scene, tile_word);
  if (!cmask) return false;

  int pref_c = ((ty & 1) << 1) | (tx & 1);
  int order[4];
  order[0] = pref_c;
  int oi = 1;
  for (int k = 0; k < 4; k++) {
    if (k != pref_c) order[oi++] = k;
  }
  for (int i = 0; i < 4; i++) {
    int c = order[i];
    if (!(cmask & (1u << c))) continue;
    int cx = c & 1;
    int cy = (c >> 1) & 1;
    int ox = tx - cx;
    int oy = ty - cy;
    uint16_t w00 = ReadTilemapWord(vram, tilemap_adr, wider, higher, ox, oy);
    uint16_t w10 = ReadTilemapWord(vram, tilemap_adr, wider, higher, ox + 1, oy);
    uint16_t w01 = ReadTilemapWord(vram, tilemap_adr, wider, higher, ox, oy + 1);
    uint16_t w11 = ReadTilemapWord(vram, tilemap_adr, wider, higher, ox + 1, oy + 1);
    if (HdTile_LookupByMap8Block(reg, scene, w00, w10, w01, w11, out_match)) {
      if (out_match) {
        out_match->origin_x = (uint8_t)cx;
        out_match->origin_y = (uint8_t)cy;
      }
      return true;
    }
  }
  return false;
}

// ---------------------------------------------------------------------------
// Provenance packing & atlas math
// ---------------------------------------------------------------------------

uint32_t HdTile_PackProvenance(uint16_t slot, uint8_t local_x,
                               uint8_t local_y, uint8_t flags) {
  if (slot == 0) return 0u;
  uint32_t r = (uint32_t)(slot & 0xffu);
  uint32_t g = (uint32_t)((local_x & 0x0fu) | ((local_y & 0x0fu) << 4));
  uint32_t b = (uint32_t)((slot >> 8) & 0xffu);
  uint32_t a = (uint32_t)flags;
  return r | (g << 8) | (b << 16) | (a << 24);
}

void HdTile_UnpackProvenance(uint32_t packed, uint16_t *out_slot,
                             uint8_t *out_local_x, uint8_t *out_local_y,
                             uint8_t *out_flags) {
  uint16_t slot = (uint16_t)((packed & 0xffu) | (((packed >> 16) & 0xffu) << 8));
  uint8_t g = (uint8_t)((packed >> 8) & 0xffu);
  uint8_t a = (uint8_t)((packed >> 24) & 0xffu);
  if (out_slot) *out_slot = slot;
  if (out_local_x) *out_local_x = g & 0x0fu;
  if (out_local_y) *out_local_y = (g >> 4) & 0x0fu;
  if (out_flags) *out_flags = a;
}

static inline uint8_t Expand5To8(uint8_t c5) {
  c5 &= 0x1fu;
  return (uint8_t)((c5 << 3) | (c5 >> 2));
}

uint32_t HdTile_PackMath(uint8_t r2_5, uint8_t g2_5, uint8_t b2_5,
                         bool subtract, bool half) {
  uint32_t r = (uint32_t)Expand5To8(r2_5);
  uint32_t g = (uint32_t)Expand5To8(g2_5);
  uint32_t b = (uint32_t)Expand5To8(b2_5);
  uint32_t a = (subtract ? (uint32_t)kHdMathFlag_Subtract : 0u) |
               (half ? (uint32_t)kHdMathFlag_Half : 0u);
  return r | (g << 8) | (b << 16) | (a << 24);
}

uint32_t HdTile_PackShapeOperand(uint32_t sub_prov, bool subtract, bool half) {
  uint32_t flags = sub_prov >> 24;
  uint32_t a = kHdMathFlag_Shape | (subtract ? kHdMathFlag_Subtract : 0u) |
               (half ? kHdMathFlag_Half : 0u);
  const uint32_t ground = (sub_prov >> 11 & 1) | (sub_prov >> 14 & 2) | (flags & kHdTileFlag_Ground4 ? 4 : 0) |
                          (flags & kHdTileFlag_Ground8 ? 8 : 0);
  return (sub_prov & 0x00ff77ffu) |
         (flags & kHdTileFlag_HFlip ? 0x0800u : 0u) |
         (flags & kHdTileFlag_VFlip ? 0x8000u : 0u) | ((a | ground << kHdMathGroundShift) << 24);
}

void HdTile_UnpackMath(uint32_t packed, uint8_t *out_r2_8, uint8_t *out_g2_8,
                       uint8_t *out_b2_8, uint8_t *out_flags) {
  if (out_r2_8) *out_r2_8 = (uint8_t)(packed & 0xffu);
  if (out_g2_8) *out_g2_8 = (uint8_t)((packed >> 8) & 0xffu);
  if (out_b2_8) *out_b2_8 = (uint8_t)((packed >> 16) & 0xffu);
  if (out_flags) *out_flags = (uint8_t)((packed >> 24) & 0xffu);
}

bool HdTile_ResolveMathPixel(uint32_t main_prov, uint32_t sub_prov,
                             uint8_t main_layer, bool clip_main,
                             bool math_applies, bool add_subscreen,
                             bool sub_hit, bool subtract_color,
                             bool half_applied, uint16_t main_bgr555,
                             uint16_t operand_bgr555,
                             uint32_t *out_prov, uint32_t *out_math) {
  const uint32_t math_bit = (uint32_t)kHdTileFlag_Math << 24;
  if (!math_applies) {
    if (out_prov) *out_prov = clip_main ? 0u : (main_prov & ~math_bit);
    if (out_math) *out_math = 0u;
    return false;
  }

  // Case 1: Mainscreen carries HD terrain provenance (e.g. Link's House 0x104
  // at night with COLDATA subtraction, dark rooms with BG1 lantern mask on sub,
  // Overworld 0x2C with BG1 rainstorm overlay/streaks/lightning on sub).
  // The outline of a shape in an empty pixel of the subscreen. Something else
  // may have been drawn there later, then it counts for nothing.
  const uint32_t overhang_bits = (uint32_t)(kHdTileFlag_Shape | kHdTileFlag_Overhang) << 24;
  const bool overhang = (sub_prov & overhang_bits) == overhang_bits;
  if (overhang && sub_hit) sub_prov = 0u;
  // A black pixel does nothing, but the outline of its shape may still cross it.
  const bool sub_shape = add_subscreen && ((sub_prov >> 24) & kHdTileFlag_Shape) &&
                         (overhang ? !sub_hit && !half_applied : sub_hit);
  if (main_prov != 0u && !clip_main) {
    uint8_t r2 = (uint8_t)(operand_bgr555 & 0x1fu);
    uint8_t g2 = (uint8_t)((operand_bgr555 >> 5) & 0x1fu);
    uint8_t b2 = (uint8_t)((operand_bgr555 >> 10) & 0x1fu);
    bool noop = (r2 == 0 && g2 == 0 && b2 == 0 && !half_applied && !sub_shape);
    if (noop) {
      if (out_prov) *out_prov = main_prov & ~math_bit;
      if (out_math) *out_math = 0u;
      return false;
    }
    if (out_prov) *out_prov = main_prov | math_bit;
    if (out_math)
      *out_math = sub_shape
          ? HdTile_PackShapeOperand(sub_prov, subtract_color, half_applied)
          : HdTile_PackMath(r2, g2, b2, subtract_color, half_applied);
    return true;
  }

  // Case 2: Mainscreen has no HD tile (or is clipped to black), while subscreen
  // carries HD terrain blended via addSubscreen. Never replace sprites (layer 4)
  // or BG3 HUD/dialogue (layer 2), and only promote additive blends (subtraction
  // of sub from main/0 yields an inverted mask/black rather than visible terrain).
  if (add_subscreen && sub_hit && sub_prov != 0u && !subtract_color &&
      main_layer != 4 && main_layer != 2 &&
      (clip_main || main_layer == 5 || main_layer == 0)) {
    uint8_t rm = clip_main ? 0u : (uint8_t)(main_bgr555 & 0x1fu);
    uint8_t gm = clip_main ? 0u : (uint8_t)((main_bgr555 >> 5) & 0x1fu);
    uint8_t bm = clip_main ? 0u : (uint8_t)((main_bgr555 >> 10) & 0x1fu);
    bool noop = (rm == 0 && gm == 0 && bm == 0 && !half_applied);
    if (noop) {
      if (out_prov) *out_prov = sub_prov & ~math_bit;
      if (out_math) *out_math = 0u;
      return false;
    }
    if (out_prov) *out_prov = sub_prov | math_bit;
    if (out_math) *out_math = HdTile_PackMath(rm, gm, bm, false, half_applied);
    return true;
  }

  // Case 3: Unmapped, clipped-to-black, sprite/HUD, or subtracted-subscreen pixel.
  if (out_prov) *out_prov = 0u;
  if (out_math) *out_math = 0u;
  return false;
}

// ---------------------------------------------------------------------------
// Shape library of the rooms
// ---------------------------------------------------------------------------

uint64_t HdRoom_ShapeKey(const uint8_t indices[64], uint8_t *out_flags) {
  uint8_t best[64], cand[64];
  uint8_t flags = 0;
  memcpy(best, indices, 64);
  for (int f = 1; f < 4; f++) {
    const int fx = f & kHdTileFlag_HFlip ? 7 : 0;
    const int fy = f & kHdTileFlag_VFlip ? 7 : 0;
    for (int i = 0; i < 64; i++) cand[i] = indices[((i >> 3) ^ fy) * 8 + ((i & 7) ^ fx)];
    if (memcmp(cand, best, 64) < 0) {
      memcpy(best, cand, 64);
      flags = (uint8_t)f;
    }
  }
  if (out_flags) *out_flags = flags;
  return HdShape_Hash(best);
}

void HdRoom_PaletteRgba(const uint16_t *cgram, uint8_t out[kHdRoomPaletteColors * 4]) {
  for (int i = 0; i < kHdRoomPaletteColors; i++, out += 4) {
    out[0] = Expand5To8((uint8_t)(cgram[i] & 0x1f));
    out[1] = Expand5To8((uint8_t)((cgram[i] >> 5) & 0x1f));
    out[2] = Expand5To8((uint8_t)((cgram[i] >> 10) & 0x1f));
    out[3] = 255;
  }
}

void HdTile_ComputeAtlasDims(int tile_count, int tile_size, int gutter,
                             int max_atlas_dim, int *out_cols, int *out_rows,
                             int *out_w, int *out_h) {
  if (tile_count <= 0) {
    if (out_cols) *out_cols = 0;
    if (out_rows) *out_rows = 0;
    if (out_w) *out_w = 0;
    if (out_h) *out_h = 0;
    return;
  }
  int stride = tile_size + gutter * 2;
  int cols = (int)ceil(sqrt((double)tile_count));
  if (cols < 1) cols = 1;
  int max_cols = max_atlas_dim / stride;
  if (max_cols > 0 && cols > max_cols) cols = max_cols;
  int rows = (tile_count + cols - 1) / cols;
  if (out_cols) *out_cols = cols;
  if (out_rows) *out_rows = rows;
  if (out_w) *out_w = cols * stride;
  if (out_h) *out_h = rows * stride;
}

bool HdTile_AtlasLayout(const HdTileRegistry *reg, int gl_max_texture_size,
                        int *out_cols, int *out_w, int *out_h) {
  int rows = 0;
  HdTile_ComputeAtlasDims(HdTile_TotalAtlasSlots(reg), kHdTileSize, kHdTileAtlasGutter,
                          reg->max_atlas_dim, out_cols, &rows, out_w, out_h);
  return *out_cols > 0 && rows > 0 &&
         *out_w <= reg->max_atlas_dim && *out_h <= reg->max_atlas_dim &&
         (size_t)*out_w * (size_t)*out_h * 4 <= reg->max_decoded_bytes &&
         HdTile_FitsTextureLimit(*out_w, *out_h, reg->entry_count, gl_max_texture_size);
}

bool HdTile_FitsTextureLimit(int atlas_w, int atlas_h, int entry_count,
                             int gl_max_texture_size) {
  return atlas_w <= gl_max_texture_size && atlas_h <= gl_max_texture_size &&
         entry_count <= gl_max_texture_size;
}

void HdTile_ComputeAtlasUv(int slot_0based, int atlas_cols,
                           int atlas_w, int atlas_h,
                           float local_x, float local_y,
                           uint8_t flags, float *out_u, float *out_v) {
  float tx = local_x * (1.0f / 16.0f);
  float ty = local_y * (1.0f / 16.0f);
  if (flags & kHdTileFlag_HFlip) tx = 1.0f - tx;
  if (flags & kHdTileFlag_VFlip) ty = 1.0f - ty;
  if (tx < 0.0f) tx = 0.0f;
  if (tx > 1.0f) tx = 1.0f;
  if (ty < 0.0f) ty = 0.0f;
  if (ty > 1.0f) ty = 1.0f;

  int col = slot_0based % atlas_cols;
  int row = slot_0based / atlas_cols;
  float px = (float)(col * kHdTileAtlasStride + kHdTileAtlasGutter) + tx * (float)kHdTileSize;
  float py = (float)(row * kHdTileAtlasStride + kHdTileAtlasGutter) + ty * (float)kHdTileSize;
  if (out_u) *out_u = px / (float)atlas_w;
  if (out_v) *out_v = py / (float)atlas_h;
}

// ---------------------------------------------------------------------------
// Minimal strict JSON manifest parser (zero external dependencies)
// ---------------------------------------------------------------------------

typedef struct JsonCursor {
  const char *p;
  char *err;
  size_t err_size;
} JsonCursor;

static void JsonFail(JsonCursor *c, const char *msg) {
  if (c->err && c->err_size > 0 && !c->err[0]) {
    snprintf(c->err, c->err_size, "%s", msg);
  }
}

static void JsonSkipWs(JsonCursor *c) {
  while (*c->p == ' ' || *c->p == '\t' || *c->p == '\r' || *c->p == '\n') c->p++;
}

static bool JsonParseString(JsonCursor *c, char *out, size_t out_size) {
  JsonSkipWs(c);
  if (*c->p != '"') {
    JsonFail(c, "expected string");
    return false;
  }
  c->p++;
  size_t len = 0;
  while (*c->p && *c->p != '"') {
    char ch = *c->p++;
    if (ch == '\\') {
      char e = *c->p++;
      switch (e) {
        case '"': case '\\': case '/': ch = e; break;
        case 'b': ch = '\b'; break;
        case 'f': ch = '\f'; break;
        case 'n': ch = '\n'; break;
        case 'r': ch = '\r'; break;
        case 't': ch = '\t'; break;
        default:
          JsonFail(c, "unsupported escape sequence");
          return false;
      }
    } else if ((unsigned char)ch < 0x20) {
      JsonFail(c, "control character in string");
      return false;
    }
    if (out && out_size > 0) {
      if (len + 1 >= out_size) {
        JsonFail(c, "string exceeds buffer limit");
        return false;
      }
      out[len] = ch;
    }
    len++;
  }
  if (*c->p != '"') {
    JsonFail(c, "unterminated string");
    return false;
  }
  c->p++;
  if (out && out_size > 0) out[len] = '\0';
  return true;
}

static bool JsonParseInt64(JsonCursor *c, int64_t *out) {
  JsonSkipWs(c);
  const char *start = c->p;
  if (*c->p == '-') c->p++;
  if (!isdigit((unsigned char)*c->p)) {
    JsonFail(c, "expected integer");
    return false;
  }
  while (isdigit((unsigned char)*c->p)) c->p++;
  if (*c->p == '.' || *c->p == 'e' || *c->p == 'E') {
    JsonFail(c, "expected integer, got float");
    return false;
  }
  char buf[32];
  size_t n = (size_t)(c->p - start);
  if (n >= sizeof(buf)) {
    JsonFail(c, "integer too long");
    return false;
  }
  memcpy(buf, start, n);
  buf[n] = '\0';
  *out = strtoll(buf, NULL, 10);
  return true;
}

static bool JsonParseBool(JsonCursor *c, bool *out) {
  JsonSkipWs(c);
  if (strncmp(c->p, "true", 4) == 0) {
    c->p += 4;
    *out = true;
    return true;
  }
  if (strncmp(c->p, "false", 5) == 0) {
    c->p += 5;
    *out = false;
    return true;
  }
  JsonFail(c, "expected boolean");
  return false;
}

static bool JsonSkipValue(JsonCursor *c, int depth) {
  if (depth > 32) {
    JsonFail(c, "JSON nesting too deep");
    return false;
  }
  JsonSkipWs(c);
  if (*c->p == '"') return JsonParseString(c, NULL, 0);
  if (*c->p == '{') {
    c->p++;
    JsonSkipWs(c);
    if (*c->p == '}') { c->p++; return true; }
    for (;;) {
      if (!JsonParseString(c, NULL, 0)) return false;
      JsonSkipWs(c);
      if (*c->p != ':') { JsonFail(c, "expected ':'"); return false; }
      c->p++;
      if (!JsonSkipValue(c, depth + 1)) return false;
      JsonSkipWs(c);
      if (*c->p == ',') { c->p++; continue; }
      if (*c->p == '}') { c->p++; return true; }
      JsonFail(c, "expected ',' or '}'");
      return false;
    }
  }
  if (*c->p == '[') {
    c->p++;
    JsonSkipWs(c);
    if (*c->p == ']') { c->p++; return true; }
    for (;;) {
      if (!JsonSkipValue(c, depth + 1)) return false;
      JsonSkipWs(c);
      if (*c->p == ',') { c->p++; continue; }
      if (*c->p == ']') { c->p++; return true; }
      JsonFail(c, "expected ',' or ']'");
      return false;
    }
  }
  if (strncmp(c->p, "true", 4) == 0) { c->p += 4; return true; }
  if (strncmp(c->p, "false", 5) == 0) { c->p += 5; return true; }
  if (strncmp(c->p, "null", 4) == 0) { c->p += 4; return true; }
  if (*c->p == '-' || isdigit((unsigned char)*c->p)) {
    if (*c->p == '-') c->p++;
    while (isdigit((unsigned char)*c->p)) c->p++;
    if (*c->p == '.') { c->p++; while (isdigit((unsigned char)*c->p)) c->p++; }
    if (*c->p == 'e' || *c->p == 'E') {
      c->p++;
      if (*c->p == '+' || *c->p == '-') c->p++;
      while (isdigit((unsigned char)*c->p)) c->p++;
    }
    return true;
  }
  JsonFail(c, "unexpected JSON token");
  return false;
}

static bool ParseHexU16(const char *s, uint16_t *out) {
  if (!s || !s[0]) return false;
  char *end = NULL;
  unsigned long val = strtoul(s, &end, 0);
  if (end == s || *end != '\0' || val > 0xffffUL) return false;
  *out = (uint16_t)val;
  return true;
}

static bool ParseTerrainTileObject(JsonCursor *c, HdTileEntry *entry) {
  memset(entry, 0, sizeof(*entry));
  JsonSkipWs(c);
  if (*c->p != '{') { JsonFail(c, "terrain_tile must be object"); return false; }
  c->p++;
  char scene_str[64] = {0};
  bool has_id = false, has_file = false, has_scene = false;
  bool has_map16 = false, has_map8 = false, has_rep = false, has_alpha = false;

  JsonSkipWs(c);
  if (*c->p == '}') { JsonFail(c, "empty terrain_tile object"); return false; }
  for (;;) {
    char key[64];
    if (!JsonParseString(c, key, sizeof(key))) return false;
    JsonSkipWs(c);
    if (*c->p != ':') { JsonFail(c, "expected ':'"); return false; }
    c->p++;
    JsonSkipWs(c);
    if (strcmp(key, "id") == 0) {
      if (!JsonParseString(c, entry->id, sizeof(entry->id))) return false;
      has_id = entry->id[0] != '\0';
    } else if (strcmp(key, "file") == 0) {
      if (!JsonParseString(c, entry->file, sizeof(entry->file))) return false;
      has_file = entry->file[0] != '\0';
    } else if (strcmp(key, "scene_group") == 0) {
      if (!JsonParseString(c, scene_str, sizeof(scene_str))) return false;
      entry->scene_group = HdTile_ParseSceneGroup(scene_str);
      has_scene = (entry->scene_group != kHdScene_None);
    } else if (strcmp(key, "map16_ids") == 0) {
      if (*c->p != '[') { JsonFail(c, "map16_ids must be array"); return false; }
      c->p++;
      JsonSkipWs(c);
      has_map16 = true;
      if (*c->p != ']') {
        for (;;) {
          int64_t id = 0;
          if (!JsonParseInt64(c, &id) || id < 0 || id > 0xffff) {
            JsonFail(c, "invalid map16_id");
            return false;
          }
          if (entry->map16_count < kHdTileMaxMap16Ids) {
            entry->map16_ids[entry->map16_count++] = (uint16_t)id;
          }
          JsonSkipWs(c);
          if (*c->p == ',') { c->p++; continue; }
          if (*c->p == ']') break;
          JsonFail(c, "expected ',' or ']' in map16_ids");
          return false;
        }
      }
      c->p++;
    } else if (strcmp(key, "map8_words") == 0) {
      if (*c->p != '[') { JsonFail(c, "map8_words must be array"); return false; }
      c->p++;
      int count = 0;
      for (;;) {
        char wbuf[32];
        if (!JsonParseString(c, wbuf, sizeof(wbuf))) return false;
        if (count >= 4 || !ParseHexU16(wbuf, &entry->map8_words[count])) {
          JsonFail(c, "invalid map8_words entry");
          return false;
        }
        count++;
        JsonSkipWs(c);
        if (*c->p == ',') { c->p++; continue; }
        if (*c->p == ']') break;
        JsonFail(c, "expected ',' or ']' in map8_words");
        return false;
      }
      c->p++;
      if (count != 4) { JsonFail(c, "map8_words must have 4 entries"); return false; }
      has_map8 = true;
    } else if (strcmp(key, "repeatable") == 0) {
      if (!JsonParseBool(c, &entry->repeatable)) return false;
      has_rep = true;
    } else if (strcmp(key, "alpha_cutout") == 0) {
      if (!JsonParseBool(c, &entry->alpha_cutout)) return false;
      has_alpha = true;
    } else if (strcmp(key, "anim_kind") == 0) {
      char akbuf[32];
      if (!JsonParseString(c, akbuf, sizeof(akbuf))) return false;
      if (!HdTile_ParseAnimKind(akbuf, &entry->anim_kind)) {
        JsonFail(c, "invalid anim_kind");
        return false;
      }
    } else if (strcmp(key, "anim_period") == 0) {
      int64_t ap = 0;
      if (!JsonParseInt64(c, &ap) || ap < 1 || ap > kHdTileMaxAnimPeriod) {
        JsonFail(c, "invalid anim_period");
        return false;
      }
      entry->anim_period = (uint8_t)ap;
    } else if (strcmp(key, "frames") == 0) {
      if (*c->p != '[') { JsonFail(c, "frames must be array"); return false; }
      c->p++;
      JsonSkipWs(c);
      if (*c->p == ']') { JsonFail(c, "frames array must not be empty"); return false; }
      int fcount = 0;
      for (;;) {
        char fbuf[kHdTileMaxPathLen];
        if (!JsonParseString(c, fbuf, sizeof(fbuf))) return false;
        if (fcount >= kHdTileMaxAnimFrames || !HdTile_IsSafeRelativePath(fbuf)) {
          JsonFail(c, "invalid or unsafe frames entry");
          return false;
        }
        snprintf(entry->frame_files[fcount], kHdTileMaxPathLen, "%s", fbuf);
        fcount++;
        JsonSkipWs(c);
        if (*c->p == ',') { c->p++; continue; }
        if (*c->p == ']') break;
        JsonFail(c, "expected ',' or ']' in frames");
        return false;
      }
      c->p++;
      entry->frame_count = (uint8_t)fcount;
    } else {
      if (!JsonSkipValue(c, 1)) return false;
    }
    JsonSkipWs(c);
    if (*c->p == ',') { c->p++; continue; }
    if (*c->p == '}') { c->p++; break; }
    JsonFail(c, "expected ',' or '}' in terrain_tile");
    return false;
  }

  if (!has_id || !has_file || !has_scene || !has_map16 || !has_map8 || !has_rep || !has_alpha) {
    JsonFail(c, "terrain_tile missing required field");
    return false;
  }
  if (!HdTile_IsSafeRelativePath(entry->file)) {
    JsonFail(c, "unsafe terrain_tile path");
    return false;
  }
  if (entry->frame_count == 0) {
    entry->frame_count = 1;
    snprintf(entry->frame_files[0], kHdTileMaxPathLen, "%s", entry->file);
  }
  if (entry->anim_kind != kHdAnim_None && entry->anim_period == 0) {
    entry->anim_period = 16;
  }
  entry->align_even_only = entry->scene_group == kHdScene_OverworldLightWorld ||
                           entry->scene_group == kHdScene_OverworldDarkWorld;
  return true;
}

// {"file": path} of a shape library.
static bool ParseShapes(JsonCursor *c, char *out_path) {
  if (*c->p != '{') {
    JsonFail(c, "shapes must be object");
    return false;
  }
  c->p++;
  for (;;) {
    char key[64];
    JsonSkipWs(c);
    if (!JsonParseString(c, key, sizeof(key))) return false;
    JsonSkipWs(c);
    if (*c->p != ':') {
      JsonFail(c, "expected ':'");
      return false;
    }
    c->p++;
    JsonSkipWs(c);
    if (strcmp(key, "file") == 0 ? !JsonParseString(c, out_path, kHdTileMaxPathLen)
                                 : !JsonSkipValue(c, 2)) return false;
    JsonSkipWs(c);
    if (*c->p == ',') { c->p++; continue; }
    if (*c->p == '}') break;
    JsonFail(c, "expected ',' or '}' in shapes");
    return false;
  }
  c->p++;
  if (!HdTile_IsSafeRelativePath(out_path)) {
    JsonFail(c, "invalid path of shapes");
    return false;
  }
  return true;
}

// `dark` receives the tiles of the dark world. NULL keeps all in `reg`.
static bool LoadManifest(HdTileRegistry *reg, HdTileRegistry *dark, const char *json_text,
                         char *err_buf, size_t err_size) {
  if (err_buf && err_size > 0) err_buf[0] = '\0';
  if (!reg || !json_text) {
    if (err_buf && err_size > 0) snprintf(err_buf, err_size, "null manifest input");
    return false;
  }
  HdTile_RegistryFree(reg);
  HdTile_RegistryInit(reg);
  if (dark) {
    HdTile_RegistryFree(dark);
    HdTile_RegistryInit(dark);
  }

  JsonCursor c = {json_text, err_buf, err_size};
  JsonSkipWs(&c);
  if (*c.p != '{') {
    JsonFail(&c, "manifest root must be object");
    HdTile_RegistryFree(reg);
    return false;
  }
  c.p++;

  bool has_schema = false, has_scale = false, has_tile_size = false;
  bool has_subtile_size = false, has_max_atlas = false, has_max_bytes = false;

  JsonSkipWs(&c);
  if (*c.p != '}') {
    for (;;) {
      char key[64];
      if (!JsonParseString(&c, key, sizeof(key))) goto fail;
      JsonSkipWs(&c);
      if (*c.p != ':') { JsonFail(&c, "expected ':'"); goto fail; }
      c.p++;
      JsonSkipWs(&c);
      if (strcmp(key, "schema_version") == 0) {
        int64_t v = 0;
        if (!JsonParseInt64(&c, &v)) goto fail;
        reg->schema_version = (int)v;
        has_schema = true;
      } else if (strcmp(key, "scale") == 0) {
        int64_t v = 0;
        if (!JsonParseInt64(&c, &v)) goto fail;
        reg->scale = (int)v;
        has_scale = true;
      } else if (strcmp(key, "tile_size") == 0) {
        int64_t v = 0;
        if (!JsonParseInt64(&c, &v)) goto fail;
        reg->tile_size = (int)v;
        has_tile_size = true;
      } else if (strcmp(key, "subtile_size") == 0) {
        int64_t v = 0;
        if (!JsonParseInt64(&c, &v)) goto fail;
        reg->subtile_size = (int)v;
        has_subtile_size = true;
      } else if (strcmp(key, "max_atlas_dimension") == 0) {
        int64_t v = 0;
        if (!JsonParseInt64(&c, &v)) goto fail;
        reg->max_atlas_dim = (int)v;
        has_max_atlas = true;
      } else if (strcmp(key, "max_total_decoded_bytes") == 0) {
        int64_t v = 0;
        if (!JsonParseInt64(&c, &v) || v < 1) {
          JsonFail(&c, "invalid max_total_decoded_bytes");
          goto fail;
        }
        reg->max_decoded_bytes = (size_t)v;
        has_max_bytes = true;
      } else if (strcmp(key, "room_shapes") == 0) {
        if (!ParseShapes(&c, reg->room_shapes_file)) goto fail;
      } else if (strcmp(key, "sprite_shapes") == 0) {
        if (!ParseShapes(&c, reg->sprite_shapes_file)) goto fail;
      } else if (strcmp(key, "terrain_tiles") == 0) {
        if (*c.p != '[') { JsonFail(&c, "terrain_tiles must be array"); goto fail; }
        c.p++;
        JsonSkipWs(&c);
        if (*c.p != ']') {
          for (;;) {
            HdTileEntry e;
            if (!ParseTerrainTileObject(&c, &e)) goto fail;
            bool in_dark = dark && HdTile_GroupOfScene(e.scene_group) == kHdTileGroup_Dark;
            if (!HdTile_RegistryAddTile(in_dark ? dark : reg, &e)) {
              JsonFail(&c, "duplicate or invalid terrain_tile entry");
              goto fail;
            }
            JsonSkipWs(&c);
            if (*c.p == ',') { c.p++; continue; }
            if (*c.p == ']') break;
            JsonFail(&c, "expected ',' or ']' in terrain_tiles");
            goto fail;
          }
        }
        c.p++;
      } else {
        if (!JsonSkipValue(&c, 1)) goto fail;
      }
      JsonSkipWs(&c);
      if (*c.p == ',') { c.p++; continue; }
      if (*c.p == '}') { c.p++; break; }
      JsonFail(&c, "expected ',' or '}' in manifest root");
      goto fail;
    }
  } else {
    c.p++;
  }

  if (!has_schema || reg->schema_version != 1 ||
      !has_scale || reg->scale != kHdTileScale ||
      !has_tile_size || reg->tile_size != kHdTileSize ||
      !has_subtile_size || reg->subtile_size != kHdTileSubtileSize ||
      !has_max_atlas || reg->max_atlas_dim < kHdTileSize || reg->max_atlas_dim > kHdTileMaxAtlasDim ||
      !has_max_bytes || reg->max_decoded_bytes > kHdTileMaxDecodedBytes) {
    JsonFail(&c, "unsupported manifest schema/scale/budget");
    goto fail;
  }
  if (dark) {
    dark->max_atlas_dim = reg->max_atlas_dim;
    dark->max_decoded_bytes = reg->max_decoded_bytes;
  }
  return true;

fail:
  HdTile_RegistryFree(reg);
  HdTile_RegistryFree(dark);
  return false;
}

bool HdTile_RegistryLoadManifestString(HdTileRegistry *reg, const char *json_text,
                                       char *err_buf, size_t err_size) {
  return LoadManifest(reg, NULL, json_text, err_buf, err_size);
}

static bool LoadManifestFile(HdTileRegistry *reg, HdTileRegistry *dark, const char *path,
                             char *err_buf, size_t err_size) {
  FILE *f = fopen(path, "rb");
  if (!f) {
    if (err_buf && err_size > 0) snprintf(err_buf, err_size, "cannot open %s", path);
    return false;
  }
  fseek(f, 0, SEEK_END);
  long sz = ftell(f);
  fseek(f, 0, SEEK_SET);
  if (sz <= 0 || sz > 2 * 1024 * 1024) {
    fclose(f);
    if (err_buf && err_size > 0) snprintf(err_buf, err_size, "invalid manifest size");
    return false;
  }
  char *buf = (char *)malloc((size_t)sz + 1);
  if (!buf) {
    fclose(f);
    return false;
  }
  size_t nread = fread(buf, 1, (size_t)sz, f);
  fclose(f);
  if (nread != (size_t)sz) {
    free(buf);
    return false;
  }
  buf[sz] = '\0';
  bool ok = LoadManifest(reg, dark, buf, err_buf, err_size);
  free(buf);
  return ok;
}

bool HdTile_RegistryLoadManifestFile(HdTileRegistry *reg, const char *path,
                                     char *err_buf, size_t err_size) {
  return LoadManifestFile(reg, NULL, path, err_buf, err_size);
}

bool HdTile_LoadManifestGroups(HdTileRegistry regs[kHdTileGroupCount], const char *path,
                               char *err_buf, size_t err_size) {
  return LoadManifestFile(&regs[kHdTileGroup_Light], &regs[kHdTileGroup_Dark], path,
                          err_buf, err_size);
}

// ---------------------------------------------------------------------------
// Per-frame runtime state & provenance buffer
// ---------------------------------------------------------------------------

static HdTileRegistry g_regs[kHdTileGroupCount];
static HdTileSwitch g_switch = {.resident = kHdTileGroup_None, .target = kHdTileGroup_None};
// The registry of the resident group. It borrows the tables of g_regs, and its
// slot numbers only fit the bound atlas.
static HdTileRegistry g_reg;
static bool g_reg_loaded;
static HdTileFrameState g_frame;
static HdTileSceneGroup g_active_scene = kHdScene_None;
static bool g_tile_enabled = true;
static bool g_tile_active;
static bool g_atlas_active;  // tiles of the resident group may be drawn
static bool g_rooms_active;  // shapes may be drawn
static bool g_force_blank;
static float g_brightness = 1.0f;

static uint32_t g_line_prov[kHdTileLineBufSize];
static uint32_t g_line_prov_sub[kHdTileLineBufSize];
static uint32_t g_line_math[kHdTileLineBufSize];
static bool g_line_has_math;
static uint32_t *g_prov_buf;
static uint32_t *g_math_buf;
static int g_prov_w;
static int g_prov_h;
static int g_math_w;
static int g_math_h;
static bool g_prov_dirty;
static bool g_math_dirty;
static bool g_frame_has_math;
static bool g_composited_post_xbr;
static uint32_t g_anim_clock;
static uint8_t g_prev_anim_frame;
static bool g_has_anim_frame;

typedef struct HdRooms {
  HdShapeStore *store;  // NULL if the pack has none, or it is broken
  bool ready;
  uint8_t palette[(kHdRoomPaletteColors + kHdTextPalettes * 16) * 4];
  bool palette_dirty;
  bool synced;  // HdTile_SyncGraphics has seen this frame
} HdRooms;

static HdRooms g_rooms;
static bool g_ground_shapes;

// Ground that shows through the furniture of this frame. A pixel only has four
// free bits for it, so it names an entry (1-based) instead of a tile.
static uint16_t g_grounds[kHdRoomGrounds][2];  // slot, flips
static int g_ground_count;
enum { kNoGround = 255 };
static uint8_t g_ground_of[2][64][64];  // entry per layer and position, 0 = not searched yet
static bool g_first_picture;  // of this scene, it must not show stock tiles
static char g_sprite_shapes_path[kHdTileMaxPathLen + 64];

void HdTile_ResetFrameComposite(void) {
  g_composited_post_xbr = false;
}

bool HdTile_DidCompositePostXbr(void) {
  return g_composited_post_xbr;
}

#ifndef HD_TILE_NO_GL
static int g_last_logged_mode = -1;
typedef struct HdTileGl {
  bool ready;
  bool opengl_es;
  GLuint atlas_tex;
  GLuint prov_tex;
  GLuint meta_tex;
  GLuint math_tex;
  GLuint shape_tex;
  GLuint palette_tex;
  GLuint prog;
  GLuint vao;
  GLuint vbo;
  int atlas_cols;
  int atlas_w;
  int atlas_h;
  int prov_tex_w;
  int prov_tex_h;
  int math_tex_w;
  int math_tex_h;
  int meta_count;
  GLint u_prov_tex;
  GLint u_atlas_tex;
  GLint u_snes_tex;
  GLint u_meta_tex;
  GLint u_math_tex;
  GLint u_has_snes_tex;
  GLint u_has_math_tex;
  GLint u_snes_size;
  GLint u_atlas_size;
  GLint u_atlas_cols;
  GLint u_tile_size;
  GLint u_cell_stride;
  GLint u_brightness;
  GLint u_math_backdrop;
  GLint u_fade_add, u_fade_lo, u_fade_hi;
  GLint u_flip_y;
  GLint u_harmonize;
  GLint u_contact_shadow;
  GLint u_material_relief;
  GLint u_lamp_pos;
  GLint u_lamp_params;
  GLint u_ambient_warmth;
  GLint u_anim_frame;
  GLint u_scene_group;
  GLint u_shape_tex;
  GLint u_palette_tex;
  GLint u_grounds;
  GLint u_camera;
} HdTileGl;

static HdTileGl g_tile_gl;
#endif

static void StepGroups(HdTileGroup wanted);
static void StepRooms(void);
static void WaitForGraphics(HdTileGroup wanted);

static void EnsureProvBuffer(int w, int h) {
  if (w <= 0 || h <= 0) return;
  if (w == g_prov_w && h == g_prov_h && g_prov_buf) return;
  free(g_prov_buf);
  g_prov_buf = (uint32_t *)calloc((size_t)w * (size_t)h, sizeof(uint32_t));
  g_prov_w = g_prov_buf ? w : 0;
  g_prov_h = g_prov_buf ? h : 0;
}

static void EnsureMathBuffer(int w, int h) {
  if (w <= 0 || h <= 0) return;
  if (w == g_math_w && h == g_math_h && g_math_buf) return;
  free(g_math_buf);
  g_math_buf = (uint32_t *)calloc((size_t)w * (size_t)h, sizeof(uint32_t));
  g_math_w = g_math_buf ? w : 0;
  g_math_h = g_math_buf ? h : 0;
}

void HdTile_SetEnabled(bool enabled) {
  g_tile_enabled = enabled;
  if (!enabled) {
    g_tile_active = false;
    g_prov_dirty = false;
  }
}

bool HdTile_IsEnabled(void) {
  return g_tile_enabled;
}

// The sky and the lava of both Death Mountains are animated and change
// their colours. Shapes follow the video memory and the palette by themselves.
// The inventory, with the place it was opened in behind it, and the dungeon map.
static bool TextLayerHasShapes(void) {
  // Title, file selection and story, and the lettering over every scene of the ending.
  if (g_frame.main_mod == 26) return true;
  if (g_active_scene == kHdScene_Other) return g_frame.main_mod <= 4 || g_frame.main_mod == 20;
  return g_frame.main_mod == 14 && (g_frame.sub_mod == 1 || g_frame.sub_mod == 3);
}

// The floor number next to the status display when Link changes the floor. It is
// the only lettering in a room that neither the display nor the dialogue draws.
static bool IsFloorNumber(int tile) {
  return g_frame.is_indoors && ((tile >= 0x108 && tile <= 0x10f) || (tile >= 0x118 && tile <= 0x120));
}

// The dungeon map draws its rooms and digits with background tiles 0x300-0x37f.
// They take the place of the status bar's tiles, which the map does not show.
enum { kMapTile = 0x300, kMapTiles = 128 };

static bool MapTilesFrom(uint16_t tile_adr) {
  return g_active_scene == kHdScene_DungeonMap && tile_adr <= 0x8000 - (kMapTile + kMapTiles) * 16;
}

// The pictures of the story use text tiles 0x180-0x1ff, its text is drawn by hd_dialogue_font.c.
enum { kStoryTile = 0x180, kStoryTiles = 128 };

static bool IsStory(void) {
  return g_active_scene == kHdScene_Other && g_frame.main_mod == 20;
}

static bool SceneShowsShapes(void) {
  const int screen = g_frame.overworld_screen & 0x3f;
  switch (g_active_scene) {
    case kHdScene_IndoorLinksHouse:
    case kHdScene_DungeonMap:
    case kHdScene_Other:
    case kHdScene_Dungeon: return true;
    case kHdScene_OverworldLightWorld:
    case kHdScene_OverworldDarkWorld: return screen == 0x03 || screen == 0x05 || screen == 0x07;
    default: return false;
  }
}

static bool SceneUsesShapes(void) {
  return SceneShowsShapes() || (g_active_scene != kHdScene_None && TextLayerHasShapes());
}

static HdTilePaletteEffect g_effect = {.hi = {1, 1, 1}};

static uint8_t ApplyPaletteEffect(const HdTilePaletteEffect *e, int c, uint8_t v);
static bool LookupAtlasTile(const uint16_t *vram, uint16_t tilemap_adr, bool wider, bool higher, int tx, int ty,
                            uint16_t tile_word, bool sub, uint8_t layer, HdTileMatch *out_match);

// Mean colour of each entry of g_reg in bytes 1 to 3, see DecodeAtlas.
static uint8_t *g_means;
static bool g_has_tone;
static float g_tone[3];

void HdTile_StepTone(float tone[3], bool known, const uint8_t mean[3]) {
  // Link walks from tile to tile, his grass must not blink.
  for (int c = 0; c < 3; c++) tone[c] = known ? tone[c] + (mean[c] - tone[c]) * 0.25f : mean[c];
}

bool HdTile_GroundTone(uint8_t out_rgb[3]) {
  if (!g_has_tone) return false;
  for (int c = 0; c < 3; c++) out_rgb[c] = ApplyPaletteEffect(&g_effect, c, (uint8_t)(g_tone[c] + 0.5f));
  return true;
}

// The drawn ground below Link. The ground of the overworld lies at 0 in video memory.
static void SyncTone(const uint16_t *vram) {
  const int x = g_frame.cam_x + (int)(g_frame.link_u * g_frame.snes_w) - (g_frame.snes_w - 256) / 2;
  const int y = g_frame.cam_y + (int)(g_frame.link_v * g_frame.snes_h) + 8;
  HdTileMatch m;
  if (!g_tile_active || !g_atlas_active || !g_means || g_frame.is_indoors) {
    g_has_tone = false;
    return;
  }
  const int tx = x >> 3 & 63, ty = y >> 3 & 63;
  if (!LookupAtlasTile(vram, 0, true, true, tx, ty, ReadTilemapWord(vram, 0, true, true, tx, ty), false, 1, &m) ||
      m.flags & kHdTileFlag_Shape || !m.slot || m.slot > g_reg.entry_count) return;
  HdTile_StepTone(g_tone, g_has_tone, g_means + (size_t)(m.slot - 1) * 4u + 1);
  g_has_tone = true;
}

void HdTile_SyncFrame(const HdTileFrameState *state) {
  if (!state) return;
  g_frame = *state;
  if (!g_has_anim_frame) {
    g_anim_clock = state->anim_frame;
    g_prev_anim_frame = state->anim_frame;
    g_has_anim_frame = true;
  } else {
    uint8_t delta = (uint8_t)(state->anim_frame - g_prev_anim_frame);
    g_anim_clock += (uint32_t)delta;
    g_prev_anim_frame = state->anim_frame;
  }
  if (g_frame.snes_w <= 0) g_frame.snes_w = 256;
  if (g_frame.snes_h <= 0) g_frame.snes_h = 224;
  g_force_blank = (state->inidisp & 0x80) != 0;
  g_brightness = (float)(state->inidisp & 0x0f) / 15.0f;
  g_active_scene = HdTile_ClassifyScene(&g_frame);

  // Change groups only here: the picture and its atlas belong together.
  HdTileGroup current = g_switch.target != kHdTileGroup_None ? g_switch.target : g_switch.resident;
  const HdTileGroup wanted = g_tile_enabled ? HdTile_WantedGroup(&g_frame, g_active_scene, current)
                                            : kHdTileGroup_None;
  StepGroups(wanted);
  StepRooms();
  WaitForGraphics(wanted);

#ifndef HD_TILE_NO_GL
  bool gl_ok = g_tile_gl.ready;
#else
  bool gl_ok = true;
#endif

  g_atlas_active = g_reg_loaded && g_reg.entry_count > 0 &&
                   g_switch.resident == HdTile_GroupOfScene(g_active_scene) &&
                   (g_active_scene == kHdScene_OverworldLightWorld ||
                    g_active_scene == kHdScene_IndoorLinksHouse ||
                    g_active_scene == kHdScene_OverworldDarkWorld);
  g_rooms_active = g_rooms.ready && SceneUsesShapes();
  g_ground_shapes = SceneShowsShapes();
  g_rooms.synced = false;
  g_ground_count = 0;
  memset(g_ground_of, 0, sizeof(g_ground_of));
  g_tile_active = g_tile_enabled && gl_ok && (g_atlas_active || g_rooms_active) &&
                  !g_force_blank && g_brightness > 0.001f;
  if (g_tile_active) {
    EnsureProvBuffer(g_frame.snes_w, g_frame.snes_h);
    if (!g_prov_buf) g_tile_active = false;
  }
  g_prov_dirty = g_tile_active;
  g_frame_has_math = false;
  g_math_dirty = false;
}

// Follows PaletteFilter_BlindingWhite and PaletteFilter_Whirlpool*. The live
// palette has to agree, because the counters keep old values between effects.
void HdTile_GetPaletteEffect(const HdTileFrameState *state, const uint16_t *cgram,
                             HdTilePaletteEffect *out) {
  *out = (HdTilePaletteEffect){.hi = {1, 1, 1}};
  const float n = state->fade_count / 31.0f;
  if ((state->main_mod == 9 && (state->sub_mod == 35 || state->sub_mod == 44)) ||
      state->main_mod == 21) {
    int darkest = 31;
    for (int i = 0x20; i < kHdRoomPaletteColors; i++) {
      if (!(i & 15)) continue;
      for (int c = 0; c < 3; c++) {
        int v = (cgram[i] >> (5 * c)) & 31;
        if (v < darkest) darkest = v;
      }
    }
    const bool rising = state->fade_dir == 2;
    if (state->fade_dir != 0 && !rising) return;
    int step = rising ? state->fade_count : 62 - state->fade_count;
    if (step <= 0 || step > 31 || darkest + 2 < step) return;
    // On the way back the darkest colour is the exact step of this picture.
    if (!rising && darkest <= step + 2) step = darkest;
    for (int c = 0; c < 3; c++) (rising ? out->add : out->lo)[c] = step / 31.0f;
    out->active = true;
  } else if (state->main_mod == 9 && (state->sub_mod == 46 || state->sub_mod == 45) &&
             state->fade_step >= 1 && state->fade_step <= 11 && state->fade_count <= 31) {
    switch (state->fade_step) {
      case 1: out->add[2] = n; break;
      case 2: out->add[0] = out->add[1] = -n; out->lo[2] = 1; break;
      case 10: out->hi[0] = out->hi[1] = n; out->lo[2] = 1; break;
      case 11: out->lo[2] = 1 - n; break;
      default: out->hi[0] = out->hi[1] = 0; out->lo[2] = 1; break;
    }
    out->active = true;
  }
}

static uint8_t ApplyPaletteEffect(const HdTilePaletteEffect *e, int c, uint8_t v) {
  float x = v / 255.0f + e->add[c];
  if (x < e->lo[c]) x = e->lo[c];
  if (x > e->hi[c]) x = e->hi[c];
  return (uint8_t)(ClampF(x, 0, 1) * 255 + 0.5f);
}

// The drawn cliffs of the light Death Mountain are brighter than the game's. The
// animated edges between cliff and clouds come from the library and take the
// average colours of the drawn ones. Row 3 holds the cliffs above the chasm.
void HdTile_MatchMountainColours(int overworld_screen, const HdTilePaletteEffect *effect,
                                 const uint16_t *cgram, uint8_t *rgba) {
  static const struct { bool chasm; uint16_t game; uint8_t drawn[3]; } kColours[] = {
    {false, 0x0c87, {89, 67, 39}},
    {false, 0x10ca, {117, 87, 46}},
    {false, 0x112d, {155, 121, 67}},
    {false, 0x1d90, {197, 167, 107}},
    {false, 0x158d, {109, 146, 67}},
    {false, 0x19cf, {138, 179, 85}},
    {false, 0x0c63, {57, 50, 31}},
    {true, 0x0c87, {66, 42, 29}},
    {true, 0x10ca, {97, 60, 38}},
    {true, 0x112d, {130, 95, 53}},
    {true, 0x1d90, {179, 144, 88}},
  };
  if (overworld_screen != 0x03 && overworld_screen != 0x05 && overworld_screen != 0x07) return;
  for (int i = 0; i < kHdRoomPaletteColors; i++)
    // Row 7 holds the sky and the stars, whose black has to match the chasm around them.
    for (size_t k = 0; i >> 4 != 7 && k < sizeof(kColours) / sizeof(kColours[0]); k++)
      if ((i >> 4 == 3) == kColours[k].chasm) {
        bool same = true;
        uint8_t drawn[3];
        for (int c = 0; c < 3; c++) {
          uint8_t game = Expand5To8((kColours[k].game >> (5 * c)) & 31);
          uint8_t live = Expand5To8((cgram[i] >> (5 * c)) & 31);
          drawn[c] = kColours[k].drawn[c];
          if (effect->active) {  // the live palette may be a step behind
            game = ApplyPaletteEffect(effect, c, game);
            drawn[c] = ApplyPaletteEffect(effect, c, drawn[c]);
          }
          same &= abs(game - live) <= (effect->active ? 12 : 0);
        }
        if (same) {
          memcpy(rgba + i * 4, drawn, 3);
          break;
        }
      }
}

void HdTile_SyncGraphics(const uint16_t *vram, uint16_t tile_adr, uint16_t text_adr,
                         const uint16_t *cgram) {
  if (cgram) HdTile_GetPaletteEffect(&g_frame, cgram, &g_effect);
  if (!vram || !cgram || tile_adr > 0x8000 - kHdShapeTiles * 16) return;
  SyncTone(vram);
  HdRooms *r = &g_rooms;
  const uint16_t *lo = vram + tile_adr, *hi = lo + kHdShapeTiles / 2 * 16;
  if (!g_tile_active || !g_rooms_active) {
    // A room that loads behind a dark screen is complete before it shows up.
    if (g_tile_enabled && r->ready && g_frame.is_indoors && (g_force_blank || g_brightness <= 0.001f))
      HdShapeStore_Sync(r->store, lo, hi, NULL, true);
    return;
  }
  // The text layer has 2 bits per pixel. The upper two are empty for the library.
  static uint16_t text[kHdShapeTextTiles * 16];
  const bool has_text = (TextLayerHasShapes() || g_frame.is_indoors) &&
                        text_adr <= 0x8000 - kHdShapeTextTiles * 8;
  if (has_text)
    for (int i = 0; i < kHdShapeTextTiles; i++) memcpy(text + i * 16, vram + text_adr + i * 8, 16);
  if (has_text && IsStory() && text_adr <= 0x8000 - (kStoryTile + kStoryTiles) * 8)
    for (int i = 0; i < kStoryTiles; i++)
      memcpy(text + i * 16, vram + text_adr + (kStoryTile + i) * 8, 16);
  if (has_text && MapTilesFrom(tile_adr)) memcpy(text, vram + tile_adr + kMapTile * 16, kMapTiles * 32);
  HdShapeStore_Sync(r->store, lo, hi, has_text ? text : NULL, g_first_picture);
  uint8_t palette[sizeof(r->palette)];
  HdRoom_PaletteRgba(cgram, palette);
  if (g_active_scene == kHdScene_OverworldLightWorld)
    HdTile_MatchMountainColours(g_frame.overworld_screen, &g_effect, cgram, palette);
  uint8_t *out = palette + kHdRoomPaletteColors * 4;
  memset(out, 0, kHdTextPalettes * 16 * 4);
  for (int i = 0; i < kHdTextPalettes; i++) memcpy(out + i * 64, palette + i * 16, 16);
  if (memcmp(palette, r->palette, sizeof(palette)) != 0) {
    memcpy(r->palette, palette, sizeof(palette));
    r->palette_dirty = true;
  }
  r->synced = true;
}

bool HdTile_RoomShapesReady(void) {
  return g_rooms.ready;
}

static bool LookupShape(uint16_t tile_word, int tile, int palette_row, HdTileMatch *out_match) {
  if (!g_rooms_active || !g_rooms.synced) return false;
  const int cell = HdShapeStore_Cell(g_rooms.store, tile);
  if (!cell) return false;
  if (out_match) {
    out_match->slot = (uint16_t)(cell | palette_row << 12);
    out_match->origin_x = 0;
    out_match->origin_y = 0;
    // Bits 14 and 15 of the tilemap word are the H and V flip.
    out_match->flags = (uint8_t)(kHdTileFlag_Shape |
                                 (HdShapeStore_Flags(g_rooms.store, tile) ^ (tile_word >> 14)));
  }
  return true;
}

static int GroundKind(uint16_t tile_word) {
  const int tile = tile_word & 0x3ff;
  const int cell = tile < kHdShapeTiles ? HdShapeStore_Cell(g_rooms.store, tile) : 0;
  return cell ? HdShapeStore_Ground(g_rooms.store, cell) : 0;
}

// Over ground and furniture, not across a curb or the border of a carpet.
static bool FindGroundStraight(HdRoomWordFn word, HdRoomKindFn kind, void *ctx, int tx, int ty, bool border,
                               uint16_t *out_word) {
  bool clear[4] = {true, true, true, true};
  for (int n = 1; n < 17; n++)
    for (int s = 0; s < 4; s++) {
      uint16_t w;
      if (!clear[s]) continue;
      const int d = s & 1 ? -n : n;
      const int any = word(ctx, tx + (s & 2 ? 0 : d), ty + (s & 2 ? d : 0), &w) ? kind(ctx, w) : 0;
      const int k = any & kHdShapeGround_Mask;
      const bool wall = !(any & (kHdShapeGround_Mask | kHdShapeGround_SeeThrough));
      if (wall || k == kHdShapeGround_Border) {
        clear[s] = !wall && border;
      } else if (!(n & 1) && (k == kHdShapeGround_Floor || (k == kHdShapeGround_Carpet && !border))) {
        *out_word = w;
        return true;
      }
    }
  return false;
}

// A statue can cover the wall or curb behind it. That goes on where the thing ends.
static bool FindWall(HdRoomWordFn word, HdRoomKindFn kind, void *ctx, int tx, int ty, uint16_t *out_word) {
  enum { kMost = 8 };
  for (int s = 0; s < 4; s++) {
    const int want = s < 2 ? kHdShapeGround_Row : kHdShapeGround_Column, d = s & 1 ? -1 : 1;
    for (int n = 1; n <= kMost; n++) {
      uint16_t w, next;
      if (!word(ctx, tx + (s < 2 ? d * n : 0), ty + (s < 2 ? 0 : d * n), &w)) break;
      const int k = kind(ctx, w);
      if (k & kHdShapeGround_SeeThrough) continue;
      if (!(k & want)) break;
      // Bricks repeat every 16 pixels.
      if (n & 1 && word(ctx, tx + (s < 2 ? d * (n + 1) : 0), ty + (s < 2 ? 0 : d * (n + 1)), &next) &&
          kind(ctx, next) & want) w = next;
      *out_word = w;
      return true;
    }
  }
  return false;
}

bool HdRoom_FindGround(HdRoomWordFn word, HdRoomKindFn kind, void *ctx, int tx, int ty, bool border,
                       uint16_t *out_word) {
  uint16_t own;
  if (word(ctx, tx, ty, &own) && kind(ctx, own) & kHdShapeGround_Stands &&
      FindWall(word, kind, ctx, tx, ty, out_word)) return true;
  // Beside a wall: the edge of the floor goes on behind a row of furniture.
  for (int along_y = 0; along_y < 2; along_y++) {
    bool open[2] = {true, true};
    for (int n = 1; n < 32 && (open[0] || open[1]); n++) {
      for (int side = 0; side < 2; side++) {
        if (!open[side]) continue;
        const int d = side ? -n : n;
        uint16_t w;
        const bool inside = word(ctx, tx + (along_y ? 0 : d), ty + (along_y ? d : 0), &w);
        const int k = inside ? kind(ctx, w) & kHdShapeGround_Mask : 0;
        if (inside && k == (along_y ? kHdShapeGround_AlongY : kHdShapeGround_AlongX)) {
          *out_word = w;
          return true;
        }
        if (!inside || k == kHdShapeGround_Floor || k == kHdShapeGround_Carpet ||
            (k == kHdShapeGround_Border && !border))
          open[side] = false;
      }
    }
  }
  // Floors repeat every 16 pixels, so only every other tile fits. First straight
  // on from here, then from the rest of the same piece of furniture.
  for (int i = 0; i < 3; i++) {
    const int y = ty + (i == 1 ? 2 : i == 2 ? -2 : 0);
    uint16_t w;
    if (i && !(word(ctx, tx, y, &w) && (kind(ctx, w) & kHdShapeGround_SeeThrough))) continue;
    // The border of a carpet in front of the thing is no part of it.
    if (i && !border && (kind(ctx, w) & kHdShapeGround_Mask) == kHdShapeGround_Border) continue;
    if (FindGroundStraight(word, kind, ctx, tx, y, border, out_word)) return true;
  }
  // Then the floor in front, whatever lies between: furniture stands at the wall.
  for (int n = 2; n < 17; n += 2) {
    uint16_t w;
    if (word(ctx, tx, ty + n, &w) && (kind(ctx, w) & kHdShapeGround_Mask) == kHdShapeGround_Floor) {
      *out_word = w;
      return true;
    }
  }
  // Then the nearest one, carpets later: the shape of the plain felt is also that of
  // still water.
  static const int kWant[3] = {kHdShapeGround_Floor, kHdShapeGround_Carpet, kHdShapeGround_Last};
  for (int pass = 0; pass < (border ? 1 : 3); pass++) {
    for (int n = 1; n < 9; n++)
      for (int i = 0; i <= n; i++)
        for (int s = 0; s < 4; s++) {
          uint16_t w;
          if (word(ctx, tx + (s & 2 ? -2 : 2) * i, ty + (s & 1 ? -2 : 2) * (n - i), &w) &&
              (kind(ctx, w) & kHdShapeGround_Mask) == kWant[pass]) {
            *out_word = w;
            return true;
          }
        }
  }
  return false;
}

bool HdRoom_FindBehind(HdRoomWordFn word, HdRoomKindFn kind, void *ctx, int tx, int ty, uint16_t *out_word) {
  // The one in front may stand half a barrel to the side: then its halves are the mirrored ones.
  enum { kHFlip = 0x4000, kTile = 0xffff & ~(0x2000 | kHFlip), kMost = 16 };
  uint16_t behind, top, body, w;
  // The column repeats top and body, and only the last pair has a foot.
  if (!word(ctx, tx, ty, &top) || !word(ctx, tx, ty + 1, &body)) return false;
  if (!word(ctx, tx, ty - 1, &behind) || ((behind ^ body) & kTile) || !((top ^ body) & kTile)) return false;
  for (int n = 2; n <= kMost; n += 2) {
    if (!word(ctx, tx, ty + n, &w)) return false;
    if (kind(ctx, w) & kHdShapeGround_Foot) {
      *out_word = (uint16_t)(w ^ ((behind ^ body) & kHFlip));  // `body` is the one on this foot
      return true;
    }
    if ((w ^ top) & kTile) return false;
    if (!word(ctx, tx, ty + n + 1, &w) || ((w ^ body) & kTile)) return false;
    body = w;
  }
  return false;
}

typedef struct HdRoomMap {
  const uint16_t *vram;
  uint16_t adr;
  bool wider, higher;
} HdRoomMap;

static bool RoomMapWord(void *ctx, int tx, int ty, uint16_t *out_word) {
  const HdRoomMap *m = (const HdRoomMap *)ctx;
  const int w = m->wider ? 64 : 32, h = m->higher ? 64 : 32;
  if (tx < 0 || ty < 0 || tx >= w || ty >= h) return false;
  *out_word = ReadTilemapWord(m->vram, m->adr, m->wider, m->higher, tx, ty);
  return true;
}

static int RoomMapKind(void *ctx, uint16_t w) {
  (void)ctx;
  return GroundKind(w);
}

// Adds the ground under a piece of furniture to the match.
// Indoors the two maps lie at 0x0000 and 0x1000 of the video memory.
enum { kRoomOtherLayer = 0x1000 };

// Entry of g_grounds for this tile over the entry `under`, 0 if there is none.
static int GroundEntry(uint16_t w, int under) {
  HdTileMatch g;
  if (!LookupShape(w, w & 0x3ff, (w >> 10) & 7, &g)) return 0;
  const uint16_t flips = (uint16_t)((g.flags & (kHdTileFlag_HFlip | kHdTileFlag_VFlip)) | under << 8);
  int i = 0;
  while (i < g_ground_count && (g_grounds[i][0] != g.slot || g_grounds[i][1] != flips)) i++;
  if (i == kHdRoomGrounds) return 0;
  g_grounds[i][0] = g.slot;
  g_grounds[i][1] = flips;
  if (i == g_ground_count) g_ground_count++;
  return i + 1;
}

static void AddGround(const uint16_t *vram, uint16_t adr, bool wider, bool higher, int tx, int ty, int layer,
                      HdTileMatch *m) {
  const int own = HdShapeStore_Ground(g_rooms.store, m->slot & 0xfff);
  if (!(own & kHdShapeGround_SeeThrough)) return;
  if ((unsigned)tx > 63 || (unsigned)ty > 63 || layer > 1) return;
  uint8_t *known = &g_ground_of[layer][ty][tx];
  if (!*known) {
    HdRoomMap map = {vram, adr, wider, higher};
    uint16_t w, foot;
    const bool border = (own & kHdShapeGround_Mask) == kHdShapeGround_Border;
    const bool behind = HdRoom_FindBehind(RoomMapWord, RoomMapKind, &map, tx, ty, &foot);
    bool found = HdRoom_FindGround(RoomMapWord, RoomMapKind, &map, tx, ty, border, &w);
    if (!found) {
      // A wall can stand on a layer without any floor, over the one that has it.
      map.adr ^= kRoomOtherLayer;
      found = HdRoom_FindGround(RoomMapWord, RoomMapKind, &map, tx, ty, border, &w);
    }
    int entry = found ? GroundEntry(w, 0) : 0;
    if (behind) {
      const int over = GroundEntry(foot, entry);
      if (over) entry = over;
    }
    *known = (uint8_t)(entry ? entry : kNoGround);
  }
  if (*known == kNoGround) return;
  // The low bits become bit 3 of the position, see HdTile_PackProvenance.
  m->origin_x = *known & 1;
  m->origin_y = *known >> 1 & 1;
  m->flags |= (*known & 4 ? kHdTileFlag_Ground4 : 0) | (*known & 8 ? kHdTileFlag_Ground8 : 0);
}

int HdTile_Grounds(uint16_t out[kHdRoomGrounds][2]) {
  memcpy(out, g_grounds, sizeof(g_grounds));
  return g_ground_count;
}

bool HdTile_ShapeReaches(uint16_t slot, int x, int y, uint8_t flags) {
  if (!(flags & kHdTileFlag_Shape)) return false;
  if (flags & kHdTileFlag_HFlip) x = 7 - x;
  if (flags & kHdTileFlag_VFlip) y = 7 - y;
  return HdShapeStore_OwnMask(g_rooms.store, slot & 0xfff) >> ((y & 7) * 8 + (x & 7)) & 1;
}

static bool LookupRoomShape(uint16_t tile_word, HdTileMatch *out_match) {
  const int tile = tile_word & 0x3ff;
  // The inventory over a landscape loads the shapes for its text, not for the ground.
  if (!g_ground_shapes) return false;
  if (g_active_scene == kHdScene_DungeonMap && tile >= kMapTile && tile < kMapTile + kMapTiles)
    return LookupShape(tile_word, kHdShapeTiles + tile - kMapTile, (tile_word >> 10) & 7, out_match);
  if (tile >= kHdShapeTiles) return false;
  return LookupShape(tile_word, tile, (tile_word >> 10) & 7, out_match);
}

bool HdTile_LookupTextCell(uint16_t tile_word, HdTileMatch *out_match) {
  int tile = tile_word & 0x3ff;
  if (!g_tile_active || !(TextLayerHasShapes() || IsFloorNumber(tile))) return false;
  if (IsStory()) {
    if (tile < kStoryTile || tile >= kStoryTile + kStoryTiles) return false;
    tile -= kStoryTile;
  }
  if (tile >= kHdShapeTextTiles) return false;
  if (g_active_scene == kHdScene_DungeonMap && tile < kMapTiles) return false;
  return LookupShape(tile_word, kHdShapeTiles + tile, 8 + ((tile_word >> 10) & 7), out_match);
}

bool HdTile_FillsBackdrop(uint16_t word) {
  // Original tiles let the backdrop colour show through around crowns, roots,
  // posts and roofs. HD tiles of both overworlds are opaque and paint their own
  // ground there. The caller only fills where a tile has an HD match.
  // On the light Death Mountain the gaps show the sky, which is added to the
  // backdrop. The dark one and the pyramid have tiles with transparent gaps.
  (void)word;
  int screen = g_frame.overworld_screen;
  if (g_active_scene == kHdScene_OverworldDarkWorld) return true;
  return g_active_scene == kHdScene_OverworldLightWorld &&
         screen != 0x03 && screen != 0x05 && screen != 0x07;
}

bool HdTile_IsActive(void) {
  return g_tile_active;
}

bool HdTile_FrameHasMath(void) {
  return g_frame_has_math;
}

static uint16_t g_math_backdrop;

void HdTile_SetMathBackdrop(uint16_t bgr555) {
  g_math_backdrop = bgr555;
}

void HdTile_GetMathBackdrop(float out_rgb[3]) {
  for (int c = 0; c < 3; c++)
    out_rgb[c] = Expand5To8((uint8_t)((g_math_backdrop >> (5 * c)) & 31)) / 255.0f;
}

void HdTile_BeginLine(int line) {
  (void)line;
  if (!g_tile_active) return;
  memset(g_line_prov, 0, sizeof(g_line_prov));
  memset(g_line_prov_sub, 0, sizeof(g_line_prov_sub));
  memset(g_line_math, 0, sizeof(g_line_math));
  g_line_has_math = false;
}

void HdTile_ClearLine(int line) {
  if (!g_prov_buf || line < 0 || line >= g_prov_h) return;
  memset(g_prov_buf + (size_t)line * (size_t)g_prov_w, 0,
         (size_t)g_prov_w * sizeof(uint32_t));
  if (g_math_buf && line < g_math_h) {
    memset(g_math_buf + (size_t)line * (size_t)g_math_w, 0,
           (size_t)g_math_w * sizeof(uint32_t));
  }
}

bool HdTile_LayerHasTiles(HdTileSceneGroup scene, uint8_t layer) {
  // BG1 of the dark world only carries rain, fog and other overlays. Their
  // empty cells use the words of the plain meadow and have to stay clear.
  return scene != kHdScene_OverworldDarkWorld || layer == 1;
}

static bool LookupAtlasTile(const uint16_t *vram, uint16_t tilemap_adr,
                            bool wider, bool higher,
                            int tx, int ty, uint16_t tile_word,
                            bool sub, uint8_t layer,
                            HdTileMatch *out_match) {
  if (HdTile_ResolveAtTilemapPos(&g_reg, g_active_scene, vram, tilemap_adr,
                                 wider, higher, tx, ty, tile_word, out_match)) {
    if (out_match && g_active_scene == kHdScene_OverworldLightWorld)
      out_match->slot = HdTile_DesertVariant(
          &g_reg, HdTile_AreaAtTile(g_frame.cam_x, g_frame.cam_y, tx, ty), out_match->slot);
    if (out_match && g_active_scene == kHdScene_OverworldDarkWorld) {
      out_match->slot = HdTile_DarkVariant(
          &g_reg, 0x40 + HdTile_AreaAtTile(g_frame.cam_x, g_frame.cam_y, tx, ty), out_match->slot);
      return out_match->slot != 0;
    }
    return true;
  }
  // Room 0x104 uses a coordinate-based grid fallback for room terrain on BG2;
  // never let a scrolling BG1 subscreen lantern cone mask match those coordinates.
  if (g_active_scene == kHdScene_IndoorLinksHouse && (!sub || layer == 1) &&
      tx >= 34 && tx < 62 && ty >= 40 && ty < 62) {
    int col = (tx - 34) >> 1;
    int row = (ty - 40) >> 1;
    uint16_t slot = HdTile_LookupByMap16(&g_reg, kHdScene_IndoorLinksHouse,
                                         (uint16_t)(10000 + row * 14 + col));
    if (slot > 0) {
      if (out_match) {
        out_match->slot = slot;
        out_match->origin_x = (uint8_t)((tx - 34) & 1);
        out_match->origin_y = (uint8_t)((ty - 40) & 1);
        out_match->flags = 0;
      }
      return true;
    }
  }
  return false;
}

bool HdTile_LookupActiveCellForLayer(const uint16_t *vram, uint16_t tilemap_adr,
                                     bool wider, bool higher,
                                     int tx, int ty, uint16_t tile_word,
                                     bool sub, uint8_t layer,
                                     HdTileMatch *out_match) {
  if (!g_tile_active) return false;
  if (g_atlas_active && HdTile_LayerHasTiles(g_active_scene, layer) &&
      LookupAtlasTile(vram, tilemap_adr, wider, higher, tx, ty, tile_word, sub, layer, out_match))
    return true;
  if (!LookupRoomShape(tile_word, out_match)) return false;
  if (out_match && vram && g_frame.is_indoors)
    AddGround(vram, tilemap_adr, wider, higher, tx, ty, layer, out_match);
  return true;
}

bool HdTile_LookupActiveCell(const uint16_t *vram, uint16_t tilemap_adr,
                             bool wider, bool higher,
                             int tx, int ty, uint16_t tile_word,
                             HdTileMatch *out_match) {
  return HdTile_LookupActiveCellForLayer(vram, tilemap_adr, wider, higher,
                                         tx, ty, tile_word, false, 1, out_match);
}

void HdTile_SetLinePixelForScreen(bool sub, int buf_x, uint32_t packed_prov) {
  if (!g_tile_active || (unsigned)buf_x >= (unsigned)kHdTileLineBufSize) return;
  if (sub) {
    g_line_prov_sub[buf_x] = packed_prov;
  } else {
    g_line_prov[buf_x] = packed_prov;
  }
}

void HdTile_SetLinePixel(int buf_x, uint32_t packed_prov) {
  HdTile_SetLinePixelForScreen(false, buf_x, packed_prov);
}

void HdTile_ClearLinePixelForScreen(bool sub, int buf_x) {
  if (!g_tile_active || (unsigned)buf_x >= (unsigned)kHdTileLineBufSize) return;
  if (sub) {
    g_line_prov_sub[buf_x] = 0u;
  } else {
    g_line_prov[buf_x] = 0u;
    g_line_math[buf_x] = 0u;
  }
}

void HdTile_ClearLinePixel(int buf_x) {
  HdTile_ClearLinePixelForScreen(false, buf_x);
}

uint32_t HdTile_GetLinePixelForScreen(bool sub, int buf_x) {
  if ((unsigned)buf_x >= (unsigned)kHdTileLineBufSize) return 0u;
  return sub ? g_line_prov_sub[buf_x] : g_line_prov[buf_x];
}

uint32_t HdTile_GetLineMathPixel(int buf_x) {
  if ((unsigned)buf_x >= (unsigned)kHdTileLineBufSize) return 0u;
  return g_line_math[buf_x];
}

void HdTile_ApplyLineMathPixel(int buf_x, uint8_t main_layer,
                               bool clip_main, bool math_applies,
                               bool add_subscreen, bool sub_hit,
                               bool subtract_color, bool half_applied,
                               uint16_t main_bgr555, uint16_t operand_bgr555) {
  if (!g_tile_active || (unsigned)buf_x >= (unsigned)kHdTileLineBufSize) return;
  uint32_t out_prov = 0u;
  uint32_t out_math = 0u;
  // A shape never paints the backdrop: its gaps show the sky behind it.
  if (main_layer == 5 && ((g_line_prov[buf_x] >> 24) & kHdTileFlag_Shape)) g_line_prov[buf_x] = 0u;
  if (g_active_scene == kHdScene_OverworldDarkWorld &&
      HdTile_SkipsBackdropMath(g_frame.overworld_screen, main_layer, g_line_prov[buf_x]))
    math_applies = false;
  if (HdTile_ResolveMathPixel(g_line_prov[buf_x], g_line_prov_sub[buf_x],
                              main_layer, clip_main, math_applies,
                              add_subscreen, sub_hit, subtract_color,
                              half_applied, main_bgr555, operand_bgr555,
                              &out_prov, &out_math)) {
    g_line_has_math = true;
  }
  g_line_prov[buf_x] = out_prov;
  g_line_math[buf_x] = out_math;
}

void HdTile_CommitLine(int line, int snes_w, int buf_base) {
  if (!g_tile_active || !g_prov_buf || line < 0 || line >= g_prov_h) return;
  uint32_t *dst = g_prov_buf + (size_t)line * (size_t)g_prov_w;
  int copy_w = snes_w;
  if (copy_w > g_prov_w) copy_w = g_prov_w;
  if (buf_base < 0 || buf_base >= kHdTileLineBufSize || copy_w <= 0) {
    memset(dst, 0, (size_t)g_prov_w * sizeof(uint32_t));
    return;
  }
  if (buf_base + copy_w > kHdTileLineBufSize) {
    copy_w = kHdTileLineBufSize - buf_base;
  }
  memcpy(dst, g_line_prov + buf_base, (size_t)copy_w * sizeof(uint32_t));
  if (copy_w < g_prov_w) {
    memset(dst + copy_w, 0, (size_t)(g_prov_w - copy_w) * sizeof(uint32_t));
  }
  if (g_line_has_math) {
    EnsureMathBuffer(g_prov_w, g_prov_h);
    if (g_math_buf) {
      uint32_t *mdst = g_math_buf + (size_t)line * (size_t)g_math_w;
      memcpy(mdst, g_line_math + buf_base, (size_t)copy_w * sizeof(uint32_t));
      if (copy_w < g_math_w) {
        memset(mdst + copy_w, 0, (size_t)(g_math_w - copy_w) * sizeof(uint32_t));
      }
      g_frame_has_math = true;
      g_math_dirty = true;
    }
  }
}

// ---------------------------------------------------------------------------
// OpenGL ES 3.0 atlas packer & compositor
// ---------------------------------------------------------------------------

#ifndef HD_TILE_NO_GL

static GLuint CompileShader(GLenum type, const char *src) {
  GLuint s = glCreateShader(type);
  glShaderSource(s, 1, &src, NULL);
  glCompileShader(s);
  GLint ok = 0;
  glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
  if (!ok) {
    char log[512];
    glGetShaderInfoLog(s, sizeof(log), NULL, log);
    HD_TILE_LOGW("HD tile shader compile error: %s", log);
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
    HD_TILE_LOGW("HD tile program link error: %s", log);
    glDeleteProgram(prog);
    return 0;
  }
  return prog;
}

#endif  // HD_TILE_NO_GL

static void BlitTileWithGutter(uint8_t *atlas, int atlas_w,
                               int col, int row,
                               const uint8_t *tile_rgba) {
  const int ts = kHdTileSize;
  const int stride = kHdTileAtlasStride;
  const int ox = col * stride + kHdTileAtlasGutter;
  const int oy = row * stride + kHdTileAtlasGutter;

  // Interior 64x64 + 1px left/right clamped gutter.
  for (int y = 0; y < ts; y++) {
    const uint8_t *src_row = tile_rgba + (size_t)y * (size_t)ts * 4;
    uint8_t *dst_row = atlas + ((size_t)(oy + y) * (size_t)atlas_w + (size_t)ox) * 4;
    memcpy(dst_row, src_row, (size_t)ts * 4);
    memcpy(dst_row - 4, src_row, 4);                      // left gutter
    memcpy(dst_row + (size_t)ts * 4, src_row + (size_t)(ts - 1) * 4, 4);  // right gutter
  }
  // Top & bottom clamped gutter rows (including all 4 corners).
  uint8_t *first_row = atlas + ((size_t)oy * (size_t)atlas_w + (size_t)(ox - 1)) * 4;
  uint8_t *last_row = atlas + ((size_t)(oy + ts - 1) * (size_t)atlas_w + (size_t)(ox - 1)) * 4;
  memcpy(first_row - (size_t)atlas_w * 4, first_row, (size_t)stride * 4);
  memcpy(last_row + (size_t)atlas_w * 4, last_row, (size_t)stride * 4);
}

#ifndef HD_TILE_NO_GL
static const char kTileVsEs[] =
    "#version 300 es\n"
    "layout(location = 0) in vec2 aPos;\n"
    "layout(location = 1) in vec2 aUv;\n"
    "uniform float uFlipY;\n"
    "out vec2 vUv;\n"
    "void main() {\n"
    "  gl_Position = vec4(aPos, 0.0, 1.0);\n"
    "  vUv = vec2(aUv.x, uFlipY > 0.5 ? (1.0 - aUv.y) : aUv.y);\n"
    "}\n";

static const char kTileFsEs[] =
    "#version 300 es\n"
    "precision highp float;\n"
    "precision highp int;\n"
    "in vec2 vUv;\n"
    "uniform sampler2D uProvTex;\n"
    "uniform sampler2D uAtlasTex;\n"
    "uniform sampler2D uSnesTex;\n"
    "uniform sampler2D uMetaTex;\n"
    "uniform sampler2D uMathTex;\n"
    "uniform int uHasSnesTex;\n"
    "uniform int uHasMathTex;\n"
    "uniform vec2 uSnesSize;\n"
    "uniform ivec2 uAtlasSize;\n"
    "uniform int uAtlasCols;\n"
    "uniform int uTileSize;\n"
    "uniform int uCellStride;\n"
    "uniform float uBrightness;\n"
    "uniform vec3 uMathBackdrop;\n"
    "uniform vec3 uFadeAdd;\n"
    "uniform vec3 uFadeLo;\n"
    "uniform vec3 uFadeHi;\n"
    "uniform float uHarmonize;\n"
    "uniform float uContactShadow;\n"
    "uniform float uMaterialRelief;\n"
    "uniform vec2 uLampPos;\n"
    "uniform vec2 uLampParams;\n"   // x = strength, y = radius
    "uniform float uAmbientWarmth;\n"
    "uniform float uAnimFrame;\n"
    "uniform int uSceneGroup;\n"
    "uniform highp sampler2D uShapeTex;\n"
    "uniform highp sampler2D uPaletteTex;\n"
    "uniform ivec2 uGrounds[15];\n"
    "uniform ivec2 uCamera;\n"
    "out vec4 FragColor;\n"
    "int unpackSlot(vec4 pr) {\n"
    "  return int(floor(pr.r * 255.0 + 0.5)) + int(floor(pr.b * 255.0 + 0.5)) * 256;\n"
    "}\n"
    "int fetchMatClass(int slot) {\n"
    "  if (slot <= 0) return 0;\n"
    "  vec4 m = texelFetch(uMetaTex, ivec2(slot - 1, 0), 0);\n"
    "  return int(floor(m.r * 255.0 + 0.5));\n"
    "}\n"
    "int toByte(float v) {\n"
    "  return int(floor(v * 255.0 + 0.5));\n"
    "}\n"
    "// Colour of one texel of the shape library: two palette colours, mixed and shaded.\n"
    "// `groundShare` adds up how much of the ground shows through a piece of furniture.\n"
    "float groundShare = 0.0;\n"
    "vec4 shapeTexel(ivec2 origin, int pal, ivec2 t, float w) {\n"
    "  vec4 s = texelFetch(uShapeTex, origin + clamp(t, ivec2(0), ivec2(31)), 0);\n"
    "  if (s.a < 0.5) return vec4(0.0);\n"
    "  int cover = toByte(s.a);\n"
    "  if (cover < 254) groundShare += w * float(255 - cover) / 127.0;\n"
    "  int ab = toByte(s.r);\n"
    "  vec3 a = texelFetch(uPaletteTex, ivec2(ab & 15, pal), 0).rgb;\n"
    "  vec3 b = texelFetch(uPaletteTex, ivec2(ab >> 4, pal), 0).rgb;\n"
    "  return vec4(min(mix(a, b, s.g) * (s.b * (255.0 / 128.0)), vec3(1.0)), 1.0) * w;\n"
    "}\n"
    "// The texture holds palette indices, so it is filtered here, after colouring.\n"
    "// Transparent texels do not count: the SNES pixel already decided what is visible.\n"
    "// The result is multiplied by its coverage.\n"
    "vec4 shapeSample(vec3 id, ivec2 flip, vec2 sub) {\n"
    "  int g = toByte(id.g);\n"
    "  int b = toByte(id.b);\n"
    "  int shape = toByte(id.r) + (b & 15) * 256 - 1;\n"
    "  int pal = (b >> 4) & 15;\n"
    "  int cols = max(textureSize(uShapeTex, 0).x / 32, 1);\n"
    "  ivec2 origin = ivec2(shape % cols, shape / cols) * 32;\n"
    "  vec2 q = (vec2(float(g & 7), float((g >> 4) & 7)) + sub) * 4.0;\n"
    "  if (flip.x != 0) q.x = 32.0 - q.x;\n"
    "  if (flip.y != 0) q.y = 32.0 - q.y;\n"
    "  q -= 0.5;\n"
    "  vec2 f = fract(q);\n"
    "  ivec2 t = ivec2(floor(q));\n"
    "  vec4 c = shapeTexel(origin, pal, t, (1.0 - f.x) * (1.0 - f.y));\n"
    "  c += shapeTexel(origin, pal, t + ivec2(1, 0), f.x * (1.0 - f.y));\n"
    "  c += shapeTexel(origin, pal, t + ivec2(0, 1), (1.0 - f.x) * f.y);\n"
    "  c += shapeTexel(origin, pal, t + ivec2(1, 1), f.x * f.y);\n"
    "  return c;\n"
    "}\n"
    "vec4 shapeColor(vec3 id, ivec2 flip, vec2 sub) {\n"
    "  vec4 c = shapeSample(id, flip, sub);\n"
    "  return c.a < 0.01 ? vec4(0.0) : vec4(c.rgb / c.a, 1.0);\n"
    "}\n"
    "// A floor repeats every 16 pixels. Soft lighter and darker areas, fixed to the room, hide that.\n"
    "// Only for tiles marked as kHdShapeGround_Floor: everything else keeps its exact colours.\n"
    "float areaHash(ivec2 c) {\n"
    "  uint h = uint(c.x) * 374761393u + uint(c.y) * 668265263u;\n"
    "  h = (h ^ (h >> 13)) * 1274126177u;\n"
    "  return float((h ^ (h >> 16)) & 1023u) / 1023.0;\n"
    "}\n"
    "float areaNoise(vec2 w) {\n"
    "  ivec2 c = ivec2(floor(w));\n"
    "  vec2 f = smoothstep(0.0, 1.0, fract(w));\n"
    "  return mix(mix(areaHash(c), areaHash(c + ivec2(1, 0)), f.x),\n"
    "             mix(areaHash(c + ivec2(0, 1)), areaHash(c + ivec2(1, 1)), f.x), f.y);\n"
    "}\n"
    "float floorLight(vec3 id, ivec2 p, vec2 sub) {\n"
    "  int shape = toByte(id.r) + (toByte(id.b) & 15) * 256 - 1;\n"
    "  int cols = max(textureSize(uShapeTex, 0).x / 32, 1);\n"
    "  ivec2 origin = ivec2(shape % cols, shape / cols) * 32;\n"
    "  if (toByte(texelFetch(uShapeTex, origin, 0).a) != 254) return 1.0;\n"
    "  if (toByte(texelFetch(uShapeTex, origin + ivec2(1, 0), 0).a) == 254) return 1.0;\n"
    "  vec2 w = vec2(uCamera + p) + sub;\n"
    "  w = vec2(w.x * 0.8 - w.y * 0.6, w.x * 0.6 + w.y * 0.8);\n"  // not in line with the tiles
    "  return 0.89 + 0.13 * areaNoise(w / 41.0) + 0.09 * areaNoise(w / 15.0 + 7.3);\n"
    "}\n"
    "// What shows through the shape sampled last. `place` is the position in the tile.\n"
    "vec3 groundColor(int ground, int place, ivec2 p, vec2 sub) {\n"
    "  ivec2 g = uGrounds[ground - 1];\n"
    "  vec3 id = vec3(float(g.x & 255), float(place), float(g.x >> 8)) / 255.0;\n"
    "  groundShare = 0.0;\n"
    "  vec3 c = shapeColor(id, ivec2(g.y & 1, g.y & 2), sub).rgb * floorLight(id, p, sub);\n"
    "  int under = g.y >> 8;\n"
    "  if (under > 0 && groundShare > 0.0) {\n"
    "    float share = clamp(groundShare, 0.0, 1.0);\n"
    "    g = uGrounds[under - 1];\n"
    "    id = vec3(float(g.x & 255), float(place), float(g.x >> 8)) / 255.0;\n"
    "    c = mix(c, shapeColor(id, ivec2(g.y & 1, g.y & 2), sub).rgb * floorLight(id, p, sub), share);\n"
    "  }\n"
    "  return c;\n"
    "}\n"
    "// Exact SNES color-math modulation (night tint, lantern circle, rain streaks, lightning).\n"
    "vec3 applyMath(vec3 rgb, ivec2 p, vec2 sub) {\n"
    "  vec4 m = texelFetch(uMathTex, p, 0);\n"
    "  int mFlags = toByte(m.a);\n"
    "  vec3 operand = m.rgb;\n"
    "  if ((mFlags & 4) != 0) {\n"
    "    int g = toByte(m.g);\n"
    "    // The outline fades into what the empty subscreen gives.\n"
    "    groundShare = 0.0;\n"
    "    vec4 s = shapeSample(m.rgb, ivec2(g & 8, g & 128), sub);\n"
    "    int ground = mFlags >> 3 & 15;\n"
    "    if (ground > 0 && groundShare > 0.0) {\n"
    "      float share = clamp(groundShare, 0.0, 1.0);\n"
    "      s.rgb = mix(s.rgb, groundColor(ground, g, p, sub) * s.a, share);\n"
    "    }\n"
    "    operand = (mFlags & 2) != 0 ? s.rgb / max(s.a, 0.01) : s.rgb + uMathBackdrop * (1.0 - s.a);\n"
    "  }\n"
    "  vec3 base = clamp(rgb, 0.0, 1.0);\n"
    "  rgb = (mFlags & 1) != 0 ? max(base - operand, vec3(0.0)) : base + operand;\n"
    "  return (mFlags & 2) != 0 ? rgb * 0.5 : rgb;\n"
    "}\n"
    "float luma(vec3 c) {\n"
    "  return dot(c, vec3(0.2126, 0.7152, 0.0722));\n"
    "}\n"
    "void main() {\n"
    "  ivec2 maxCoord = max(ivec2(uSnesSize) - ivec2(1), ivec2(0));\n"
    "  vec2 snesPos = clamp(vUv, 0.0, 0.999999) * uSnesSize;\n"
    "  ivec2 p = clamp(ivec2(floor(snesPos)), ivec2(0), maxCoord);\n"
    "  vec2 sub = fract(snesPos);\n"
    "  vec4 prov = texelFetch(uProvTex, p, 0);\n"
    "  int slot = unpackSlot(prov);\n"
    "  if (slot == 0) discard;\n"
    "  int provFlags = toByte(prov.a);\n"
    "  if ((provFlags & 64) != 0) {\n"
    "    // Room shape: colours of the game, no extra lighting.\n"
    "    vec4 shape = shapeColor(prov.rgb, ivec2(provFlags & 1, provFlags & 2), sub);\n"
    "    if (shape.a < 0.5) discard;\n"
    "    vec3 c = shape.rgb * floorLight(prov.rgb, p, sub);\n"
    "    int place = toByte(prov.g);\n"
    "    int ground = (place >> 3 & 1) | (place >> 6 & 2) | (provFlags >> 3 & 4) | (provFlags >> 4 & 8);\n"
    "    if (ground > 0 && groundShare > 0.0) {\n"
    "      float share = clamp(groundShare, 0.0, 1.0);\n"
    "      c = mix(c, groundColor(ground, place, p, sub), share);\n"
    "    }\n"
    "    if (uHasMathTex != 0 && (provFlags & 8) != 0) c = applyMath(c, p, sub);\n"
    "    FragColor = vec4(clamp(c, 0.0, 1.0) * uBrightness, 1.0);\n"
    "    return;\n"
    "  }\n"
    "  int gByte = int(floor(prov.g * 255.0 + 0.5));\n"
    "  int flags = provFlags;\n"
    "  int localXInt = gByte & 15;\n"
    "  int localYInt = (gByte >> 4) & 15;\n"
    "  float lx = float(localXInt) + sub.x;\n"
    "  float ly = float(localYInt) + sub.y;\n"
    "  float tx = lx * (1.0 / 16.0);\n"
    "  float ty = ly * (1.0 / 16.0);\n"
    "  if ((flags & 1) != 0) tx = 1.0 - tx;\n"
    "  if ((flags & 2) != 0) ty = 1.0 - ty;\n"
    "  int entryIdx = slot - 1;\n"
    "  vec4 meta = texelFetch(uMetaTex, ivec2(entryIdx, 0), 0);\n"
    "  vec4 animMeta = texelFetch(uMetaTex, ivec2(entryIdx, 1), 0);\n"
    "  vec4 baseMeta = texelFetch(uMetaTex, ivec2(entryIdx, 2), 0);\n"
    "  int matClass = int(floor(meta.r * 255.0 + 0.5));\n"
    "  vec3 hdMean = meta.gba;\n"
    "  int animKind = int(floor(animMeta.r * 255.0 + 0.5));\n"
    "  int animPeriod = max(int(floor(animMeta.g * 255.0 + 0.5)), 1);\n"
    "  int frameCount = max(int(floor(animMeta.b * 255.0 + 0.5)), 1);\n"
    "  int atlasBase = int(floor(baseMeta.r * 255.0 + 0.5)) + int(floor(baseMeta.g * 255.0 + 0.5)) * 256;\n"
    "  int frameIdx = (frameCount > 1) ? (int(floor(uAnimFrame / float(animPeriod))) % frameCount) : 0;\n"
    "  int idx = atlasBase + frameIdx;\n"
    "  // Subtle per-animKind 60 FPS UV wave / wind-sway (strictly interior-clamped).\n"
    "  if (animKind == 1) {\n"
    "    float wave = 0.018 * sin(uAnimFrame * 0.08 + ty * 6.28318);\n"
    "    tx = clamp(tx + wave, 0.01, 0.99);\n"
    "  } else if (animKind == 2) {\n"
    "    float edgeMask = smoothstep(0.06, 0.22, tx) * smoothstep(0.06, 0.22, 1.0 - tx) *\n"
    "                     smoothstep(0.06, 0.22, ty) * smoothstep(0.06, 0.22, 1.0 - ty);\n"
    "    float phase = float(p.x / 16) * 0.85 + float(p.y / 16) * 0.55;\n"
    "    tx = clamp(tx + 0.022 * sin(uAnimFrame * 0.09 + phase) * edgeMask, 0.0, 1.0);\n"
    "  }\n"
    "  int col = idx % uAtlasCols;\n"
    "  int row = idx / uAtlasCols;\n"
    "  float px = float(col * uCellStride + 1) + clamp(tx, 0.0, 1.0) * float(uTileSize);\n"
    "  float py = float(row * uCellStride + 1) + clamp(ty, 0.0, 1.0) * float(uTileSize);\n"
    "  vec2 atlasUv = vec2(px / float(uAtlasSize.x), py / float(uAtlasSize.y));\n"
    "  vec4 color = texture(uAtlasTex, atlasUv);\n"
    "  if (color.a < 0.004) discard;\n"
    "  vec3 rgb = color.rgb;\n"
    "  float invBright = 1.0 / max(uBrightness, 0.08);\n"
    "\n"
    "  // 1) Palette & luminance harmonization.\n"
    "  //    For Overworld Light World (non-water), use a single unified hue-aware palette gain\n"
    "  //    across all grass/tuft/flower/bush/path tiles so neighboring tiles NEVER drift into\n"
    "  //    per-tile checkerboard boxes. Other scenes keep per-cell SNES reference matching.\n"
    "  vec3 cellSnesRef = hdMean;\n"
    "  bool hasSnesRef = false;\n"
    "  if (uSceneGroup == 1 && animKind != 1 && uHarmonize > 0.001) {\n"
    "    vec3 grassRatio = vec3(0.556, 0.943, 0.889);\n"
    "    vec3 dirtRatio  = vec3(0.678, 0.719, 0.650);\n"
    "    float isDirt = smoothstep(0.01, 0.12, rgb.r - rgb.g);\n"
    "    float cMin = min(rgb.r, min(rgb.g, rgb.b));\n"
    "    float cMax = max(rgb.r, max(rgb.g, rgb.b));\n"
    "    float isWhite = smoothstep(0.52, 0.76, cMin) * (1.0 - smoothstep(0.12, 0.30, cMax - cMin));\n"
    "    vec3 ratio = mix(mix(grassRatio, dirtRatio, isDirt), vec3(0.95), isWhite);\n"
    "    float hdLum = luma(rgb);\n"
    "    float w = uHarmonize * smoothstep(0.03, 0.16, hdLum);\n"
    "    rgb *= mix(vec3(1.0), ratio, w);\n"
    "    cellSnesRef = mix(vec3(0.29, 0.65, 0.25), vec3(0.56, 0.48, 0.26), isDirt);\n"
    "    hasSnesRef = true;\n"
    "  } else if (uHasSnesTex != 0 && uHarmonize > 0.001) {\n"
    "    ivec2 cellOrig = p - ivec2(localXInt, localYInt);\n"
    "    vec3 sSum = vec3(0.0);\n"
    "    float sCount = 0.0;\n"
    "    ivec2 offsets[4] = ivec2[4](ivec2(3, 3), ivec2(12, 3), ivec2(3, 12), ivec2(12, 12));\n"
    "    for (int i = 0; i < 4; i++) {\n"
    "      ivec2 sp = clamp(cellOrig + offsets[i], ivec2(0), maxCoord);\n"
    "      if (unpackSlot(texelFetch(uProvTex, sp, 0)) == slot) {\n"
    "        vec3 sc = clamp(texelFetch(uSnesTex, sp, 0).rgb * invBright, 0.0, 1.0);\n"
    "        if (luma(sc) > 0.03) {\n"
    "          sSum += sc;\n"
    "          sCount += 1.0;\n"
    "        }\n"
    "      }\n"
    "    }\n"
    "    if (sCount < 0.5) {\n"
    "      vec3 sc = clamp(texelFetch(uSnesTex, p, 0).rgb * invBright, 0.0, 1.0);\n"
    "      if (luma(sc) > 0.03) {\n"
    "        sSum = sc;\n"
    "        sCount = 1.0;\n"
    "      }\n"
    "    }\n"
    "    if (sCount >= 0.5) {\n"
    "      cellSnesRef = sSum / sCount;\n"
    "      hasSnesRef = true;\n"
    "      float matHarm = uHarmonize;\n"
    "      if (matClass == 2) matHarm *= 0.65;\n"   // keep foliage lively
    "      else if (matClass == 3) matHarm *= 0.78;\n"  // gentle plaster harmony
    "      vec3 ratio = clamp(cellSnesRef / max(hdMean, vec3(0.06)), vec3(0.50), vec3(1.14));\n"
    "      float hdLum = luma(rgb);\n"
    "      float w = matHarm * smoothstep(0.03, 0.20, hdLum);\n"
    "      rgb *= mix(vec3(1.0), ratio, w);\n"
    "    }\n"
    "  }\n"
    "\n"
    "  // 2) Subtle directional micro-relief shading from the HD tile's own luma gradient.\n"
    "  if (uMaterialRelief > 0.001) {\n"
    "    vec2 stepUv = vec2(1.0 / float(uAtlasSize.x), 1.0 / float(uAtlasSize.y));\n"
    "    float sx = ((flags & 1) != 0) ? -1.0 : 1.0;\n"
    "    float sy = ((flags & 2) != 0) ? -1.0 : 1.0;\n"
    "    float lC = luma(color.rgb);\n"
    "    float lR = luma(texture(uAtlasTex, atlasUv + vec2(stepUv.x * sx, 0.0)).rgb);\n"
    "    float lD = luma(texture(uAtlasTex, atlasUv + vec2(0.0, stepUv.y * sy)).rgb);\n"
    "    float relief = clamp(((lC - lR) + (lC - lD)) * 0.7071, -0.18, 0.18);\n"
    "    float matScale = (matClass == 2) ? 1.15 : (matClass == 3 ? 0.70 : 0.55);\n"
    "    rgb *= (1.0 + relief * uMaterialRelief * matScale);\n"
    "  }\n"
    "\n"
    "  // 3) Soft directional contact & drop shadows from walls, cliffs, bushes, trees & props.\n"
    "  if (uContactShadow > 0.001 && matClass == 1) {\n"
    "    vec2 edge = abs(2.0 * vUv - 1.0);\n"
    "    float hudZone = (1.0 - smoothstep(0.17, 0.23, vUv.y)) * (1.0 - smoothstep(0.56, 0.74, edge.x));\n"
    "    float shStr = uContactShadow * (1.0 - 0.90 * hudZone);\n"
    "    if (shStr > 0.001) {\n"
    "      float baseLum = hasSnesRef ? luma(cellSnesRef) : luma(hdMean);\n"
    "      vec3 baseRef = hasSnesRef ? cellSnesRef : hdMean;\n"
    "      // 10 directional taps (top-left key light casting soft shadows down-right + tight AO).\n"
    "      vec2 dirs[10] = vec2[10](\n"
    "        vec2(-1.5, -1.5), vec2( 0.0, -1.5), vec2(-1.5,  0.0),\n"
    "        vec2( 1.5,  0.0), vec2( 0.0,  1.5),\n"
    "        vec2(-3.0, -3.0), vec2( 0.0, -3.0), vec2(-3.0,  0.0),\n"
    "        vec2(-1.5, -4.5), vec2(-4.5, -1.5)\n"
    "      );\n"
    "      float weights[10] = float[10](\n"
    "        0.22, 0.20, 0.18,\n"
    "        0.07, 0.06,\n"
    "        0.10, 0.10, 0.08,\n"
    "        0.05, 0.04\n"
    "      );\n"
    "      float occSum = 0.0;\n"
    "      for (int i = 0; i < 10; i++) {\n"
    "        ivec2 np = clamp(ivec2(floor(snesPos + dirs[i])), ivec2(0), maxCoord);\n"
    "        int nSlot = unpackSlot(texelFetch(uProvTex, np, 0));\n"
    "        float occ = 0.0;\n"
    "        if (nSlot == 0) {\n"
    "          if (uHasSnesTex != 0) {\n"
    "            vec3 nc = clamp(texelFetch(uSnesTex, np, 0).rgb * invBright, 0.0, 1.0);\n"
    "            float cDist = length(nc - baseRef);\n"
    "            float lDiff = baseLum - luma(nc);\n"
    "            // Ignore matching unmapped flat grass/floor so seams never darken.\n"
    "            occ = clamp(smoothstep(0.08, 0.22, cDist) * 0.72 + smoothstep(0.03, 0.15, lDiff) * 0.55, 0.0, 1.0);\n"
    "          } else {\n"
    "            occ = 0.55;\n"
    "          }\n"
    "        } else {\n"
    "          int nMat = fetchMatClass(nSlot);\n"
    "          if (nMat == 3) occ = 0.70;\n"
    "        }\n"
    "        occSum += occ * weights[i];\n"
    "      }\n"
    "      float shadowFactor = clamp(occSum * 1.15, 0.0, 1.0);\n"
    "      // Subtle cool shadow hue shift matching Diorama daylight/indoor shadows.\n"
    "      vec3 shadowTint = mix(vec3(1.0), vec3(0.92, 0.94, 1.0), shadowFactor);\n"
    "      rgb *= (1.0 - shStr * shadowFactor) * shadowTint;\n"
    "    }\n"
    "  }\n"
    "\n"
    "  // Only the two grass banks have a shadow continuation in the source map.\n"
    "  if ((flags & 48) == 16)\n"
    "    rgb *= 1.0 - 0.245 * (1.0 - smoothstep(3.4, 6.6, lx + ly * 0.44));\n"
    "  if ((flags & 48) == 32)\n"
    "    rgb *= 1.0 - 0.21 * (1.0 - smoothstep(0.6, 4.1, 16.0 - lx + ly * 0.32));\n"
    "  // 4) Subtle warm lamp / torch pool (indoor rooms, lit torches, dark dungeons).\n"
    "  if (uLampParams.x > 0.001) {\n"
    "    float aspect = uSnesSize.x / max(uSnesSize.y, 1.0);\n"
    "    vec2 d = vec2((vUv.x - uLampPos.x) * aspect, vUv.y - uLampPos.y);\n"
    "    float rad = max(uLampParams.y, 0.08);\n"
    "    float pool = exp(-dot(d, d) / (rad * rad));\n"
    "    float s = uLampParams.x;\n"
    "    vec3 warmLift = (vec3(1.0) - rgb * 0.55) * vec3(0.18, 0.10, -0.04) * pool * s;\n"
    "    float edgeDim = 1.0 - (1.0 - pool) * s * 0.36;\n"
    "    rgb = rgb * edgeDim + warmLift;\n"
    "  }\n"
    "\n"
    "  // 5) Optional subtle warmth when not passing through Diorama lighting.glsl.\n"
    "  if (uAmbientWarmth > 0.001) {\n"
    "    float y = luma(rgb);\n"
    "    rgb += vec3(0.08, 0.03, -0.06) * uAmbientWarmth * smoothstep(0.10, 0.80, y) * (1.0 - y);\n"
    "  }\n"
    "\n"
    "  // 6) Animated water specular caustic shimmer & warm torch flame flicker.\n"
    "  if (animKind == 1) {\n"
    "    float cWave = sin(tx * 12.56637 + uAnimFrame * 0.07) * cos(ty * 9.42478 - uAnimFrame * 0.05);\n"
    "    float caustic = pow(max(0.0, cWave), 3.0);\n"
    "    rgb += vec3(0.09, 0.14, 0.16) * caustic;\n"
    "  } else if (animKind == 3) {\n"
    "    float flick = 0.08 * sin(uAnimFrame * 0.31) + 0.05 * cos(uAnimFrame * 0.57);\n"
    "    float flameMask = smoothstep(0.38, 0.72, luma(rgb));\n"
    "    rgb += vec3(0.15, 0.08, 0.01) * flick * flameMask;\n"
    "  }\n"
    "\n"
    "  // 7) Palette effect of the game, then SNES color math.\n"
    "  rgb = min(max(clamp(rgb, 0.0, 1.0) + uFadeAdd, uFadeLo), uFadeHi);\n"
    "  if (uHasMathTex != 0 && (flags & 8) != 0) rgb = applyMath(rgb, p, sub);\n"
    "\n"
    "  rgb = clamp(rgb, 0.0, 1.0) * uBrightness;\n"
    "  // In post-xBR mode, write alpha=0 on opaque HD pixels so lighting.glsl skips\n"
    "  // mixing 20% of blocky OrigTexture onto HD tiles (via glBlendFuncSeparate).\n"
    "  FragColor = vec4(rgb, color.a);\n"
    "}\n";

#endif  // HD_TILE_NO_GL

// ---------------------------------------------------------------------------
// Background decoder & group switch
// ---------------------------------------------------------------------------

enum { kHdTileUploadBytes = 2 * 1024 * 1024 };  // per frame
static int g_max_wait_ms = 1500;  // for the first picture of a scene

// The decoder thread owns `atlas` and `meta` until `state` is set.
typedef struct HdTileDecoder {
  pthread_t thread;
  bool started;
  const char *root;
  HdTileImageLoader loader;
  const HdTileRegistry *reg;
  int cols;
  int atlas_w;
  int atlas_h;
  uint8_t *atlas;
  uint8_t *meta;
  atomic_int state;  // HdTileDecodeState
  atomic_bool cancel;
} HdTileDecoder;

static HdTileDecoder g_decoder;
static const HdTileAtlasOps *g_atlas_ops;
static int g_gl_max;

static double NowMs(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (double)ts.tv_sec * 1e3 + (double)ts.tv_nsec / 1e6;
}

static uint8_t *LoadCompanionTile(const HdTileDecoder *d, int target, int source) {
  const HdTileRegistry *reg = d->reg;
  uint16_t slot = HdTile_LookupByMap16(reg, kHdScene_OverworldLightWorld, source);
  if (!slot || !HdTile_LookupByMap16(reg, kHdScene_OverworldLightWorld, target))
    return NULL;
  char path[kHdTileMaxPathLen + 64];
  snprintf(path, sizeof(path), "%s/%s", d->root, reg->entries[slot - 1].file);
  int w, h;
  uint8_t *pixels = d->loader(path, &w, &h);
  if (pixels && (w != kHdTileSize || h != kHdTileSize)) {
    free(pixels);
    return NULL;
  }
  return pixels;
}

static bool DecodeAtlas(HdTileDecoder *d) {
  const HdTileRegistry *reg = d->reg;
  const int cols = d->cols, atlas_w = d->atlas_w;
  uint8_t *atlas_rgba = d->atlas = (uint8_t *)calloc((size_t)atlas_w * (size_t)d->atlas_h, 4);
  // 3 rows in uMetaTex:
  //   row 0: [matClass, meanR, meanG, meanB]
  //   row 1: [animKind, animPeriod, frameCount, 0]
  //   row 2: [atlasBaseLo, atlasBaseHi, 0, 0]
  uint8_t *meta_rgba = d->meta = (uint8_t *)calloc((size_t)reg->entry_count * 3u, 4);
  if (!atlas_rgba || !meta_rgba) return false;

  uint8_t *bank = LoadCompanionTile(d, 929, 563);
  uint8_t *bricks = LoadCompanionTile(d, 1108, 1174);
  uint8_t *rampart = LoadCompanionTile(d, 1156, 1134);
  uint8_t *post = LoadCompanionTile(d, 1525, 264);
  uint8_t *east_wall = LoadCompanionTile(d, 1210, 1167);
  uint8_t *west_run = LoadCompanionTile(d, 1204, 1102);
  uint8_t *east_run = LoadCompanionTile(d, 1205, 1181);

  bool load_ok = true;
  // The repeated three-tile crowns use 17/18/19 directly above 1/2/0.
  uint8_t *crown_top[3] = {0}, *crown_bottom[3] = {0};
  int cur_slot = 0;
  const size_t row_stride = (size_t)reg->entry_count * 4u;
  for (int i = 0; i < reg->entry_count && load_ok; i++) {
    const HdTileEntry *e = &reg->entries[i];
    int fcount = (e->frame_count > 0) ? (int)e->frame_count : 1;
    int atlas_base = cur_slot;
    uint8_t mean_rgb[3] = {128, 128, 128};

    for (int f = 0; f < fcount; f++) {
      const char *rel = (e->frame_count > 0) ? e->frame_files[f] : e->file;
      char full_path[kHdTileMaxPathLen + 64];
      snprintf(full_path, sizeof(full_path), "%s/%s", d->root, rel);
      if (atomic_load(&d->cancel)) {
        load_ok = false;
        break;
      }
      int w = 0, h = 0;
      uint8_t *pix = d->loader(full_path, &w, &h);
      if (!pix || w != kHdTileSize || h != kHdTileSize) {
        HD_TILE_LOGW("HD tile PNG missing or invalid size: %s (%dx%d)", full_path, w, h);
        free(pix);
        load_ok = false;
        break;
      }
      if (e->scene_group == kHdScene_OverworldLightWorld) {
        const bool canopy = strncmp(e->id, "ow_bank_canopy_", 15) == 0;
        int id = e->map16_count ? e->map16_ids[0] : -1;
        const uint8_t *companion = canopy ? bank : NULL;
        if (UsesRampartShadow(id) || id == 1207) companion = rampart;
        if (id == 1210) companion = east_wall;
        if (IsWallTurn(id)) companion = id == 1204 || id == 1558 ? west_run : east_run;
        if (id == 1525) companion = post;
        if (id == 1108 || id == 1132 || id == 1180) companion = bricks;
        HdTile_BalanceGround(pix, companion, id);
        if (fcount == 1) {
          uint8_t *cell = atlas_rgba + 4 * kHdTileAtlasStride *
              ((cur_slot / cols) * atlas_w + cur_slot % cols);
          if (id >= 17 && id <= 19) crown_top[id - 17] = cell;
          if (id >= 0 && id <= 2) crown_bottom[(id + 2) % 3] = cell;
        }
      }
      BlitTileWithGutter(atlas_rgba, atlas_w, cur_slot % cols, cur_slot / cols, pix);
      if (f == 0) {
        HdTile_ComputeTileMeanRgb(pix, w, h, mean_rgb);
      }
      free(pix);
      cur_slot++;
    }
    if (!load_ok) break;

    uint8_t *m0 = meta_rgba + (size_t)i * 4u;
    uint8_t *m1 = meta_rgba + row_stride + (size_t)i * 4u;
    uint8_t *m2 = meta_rgba + row_stride * 2u + (size_t)i * 4u;
    m0[0] = (uint8_t)HdTile_ClassifyMaterial(e->id);
    m0[1] = mean_rgb[0];
    m0[2] = mean_rgb[1];
    m0[3] = mean_rgb[2];
    m1[0] = (uint8_t)e->anim_kind;
    m1[1] = (e->anim_period > 0) ? e->anim_period : 16;
    m1[2] = (uint8_t)fcount;
    m1[3] = 0;
    m2[0] = (uint8_t)(atlas_base & 0xff);
    m2[1] = (uint8_t)((atlas_base >> 8) & 0xff);
    m2[2] = 0;
    m2[3] = 0;
  }
  free(rampart);
  free(bricks);
  free(post);
  free(east_wall);
  free(west_run);
  free(east_run);
  free(bank);
  if (!load_ok) return false;

  for (int i = 0; i < 3; i++)
    if (crown_top[i] && crown_bottom[i])
      HdTile_JoinCrownRows(crown_top[i], crown_bottom[i], atlas_w);

  return true;
}

static void *DecoderMain(void *arg) {
  HdTileDecoder *d = (HdTileDecoder *)arg;
  const double start = NowMs();
  const bool ok = DecodeAtlas(d);
  if (ok) {
    HD_TILE_LOGI("HD tiles decoded (%d tiles, atlas %dx%d, %.0f ms)",
                 d->reg->entry_count, d->atlas_w, d->atlas_h, NowMs() - start);
  }
  atomic_store(&d->state, ok ? kHdDecode_Done : kHdDecode_Failed);
  return NULL;
}

static void StartDecoder(HdTileGroup group) {
  HdTileDecoder *d = &g_decoder;
  d->reg = &g_regs[group];
  HdTile_AtlasLayout(d->reg, g_gl_max, &d->cols, &d->atlas_w, &d->atlas_h);
  atomic_store(&d->cancel, false);
  atomic_store(&d->state, kHdDecode_Running);
  d->started = pthread_create(&d->thread, NULL, DecoderMain, d) == 0;
  if (!d->started) atomic_store(&d->state, kHdDecode_Failed);
}

// Waits for at most one tile when the decoder is still running.
static void FreeDecoder(void) {
  HdTileDecoder *d = &g_decoder;
  atomic_store(&d->cancel, true);
  if (d->started) pthread_join(d->thread, NULL);
  d->started = false;
  free(d->atlas);
  free(d->meta);
  d->atlas = NULL;
  d->meta = NULL;
}

static int UploadRows(int atlas_w) {
  int rows = kHdTileUploadBytes / (atlas_w * 4);
  return rows > 0 ? rows : 1;
}

static void ReleaseAtlas(void) {
  g_reg_loaded = false;
  free(g_means);
  g_means = NULL;
  memset(&g_reg, 0, sizeof(g_reg));
  g_atlas_ops->release();
}

static void StepGroups(HdTileGroup wanted) {
  if (!g_atlas_ops) return;
  HdTileDecoder *d = &g_decoder;
  switch (HdTile_SwitchStep(&g_switch, wanted, (HdTileDecodeState)atomic_load(&d->state))) {
    case kHdSwitchDo_Nothing:
      break;
    case kHdSwitchDo_Start:
      StartDecoder(g_switch.target);
      break;
    case kHdSwitchDo_Abort:
      atomic_store(&d->cancel, true);
      if (g_switch.resident == kHdTileGroup_None) ReleaseAtlas();
      break;
    case kHdSwitchDo_Discard:
      FreeDecoder();
      break;
    case kHdSwitchDo_Release:
      ReleaseAtlas();
      break;
    case kHdSwitchDo_Alloc:
      if (!g_atlas_ops->alloc(d->cols, d->atlas_w, d->atlas_h, d->meta, d->reg->entry_count)) {
        HD_TILE_LOGW("HD tile atlas %dx%d not available (falling back to stock)",
                     d->atlas_w, d->atlas_h);
        g_atlas_ops->release();
        HdTile_SwitchFail(&g_switch);
      }
      break;
    case kHdSwitchDo_Upload: {
      const int step = UploadRows(d->atlas_w);
      const int y = g_switch.slice * step;
      const int rows = d->atlas_h - y < step ? d->atlas_h - y : step;
      g_atlas_ops->upload(d->atlas_w, y, rows, d->atlas + (size_t)y * (size_t)d->atlas_w * 4);
      break;
    }
    case kHdSwitchDo_Activate:
      free(g_means);
      g_means = d->meta;
      d->meta = NULL;
      FreeDecoder();
      g_reg = g_regs[g_switch.resident];
      g_reg_loaded = true;
      // Slots of the previous group must not survive in lines nobody redraws.
      if (g_prov_buf)
        memset(g_prov_buf, 0, (size_t)g_prov_w * (size_t)g_prov_h * sizeof(uint32_t));
      HD_TILE_LOGI("HD tile group %d ready (%d tiles)", (int)g_switch.resident, g_reg.entry_count);
      break;
  }
}

// Largest atlas of a usable group. It is resident next to the shape library.
static size_t LargestAtlasBytes(void) {
  size_t largest = 0;
  for (int i = 0; i < kHdTileGroupCount; i++) {
    int cols, w, h;
    if (HdTile_AtlasLayout(&g_regs[i], g_gl_max, &cols, &w, &h) &&
        (size_t)w * (size_t)h * 4 > largest) largest = (size_t)w * (size_t)h * 4;
  }
  return largest;
}

static void FreeRooms(void) {
  HdShapeStore_Destroy(g_rooms.store);
  g_rooms.store = NULL;
  g_rooms.ready = false;
  g_rooms.synced = false;
  g_rooms_active = false;
}

static void InitRooms(const char *root) {
  const HdTileRegistry *reg = &g_regs[kHdTileGroup_Light];
  if (!reg->room_shapes_file[0]) return;
  // The cells of the rooms and of the sprites stay next to the atlas.
  if (LargestAtlasBytes() + (size_t)(kHdRoomCells + kHdSpriteCells) * kHdShapeBytes > reg->max_decoded_bytes) {
    HD_TILE_LOGW("HD room shapes do not fit next to the atlas (rooms keep the stock graphics)");
    return;
  }
  char path[kHdTileMaxPathLen + 64];
  snprintf(path, sizeof(path), "%s/%s", root, reg->room_shapes_file);
  g_rooms.store = HdShapeStore_Create(path, kHdRoomCells, HdRoom_ShapeKey, &g_atlas_ops->rooms);
  g_rooms.palette_dirty = true;
}

static void StepRooms(void) {
  HdRooms *r = &g_rooms;
  if (!r->store || r->ready || !g_tile_enabled) return;
  // The atlas of a world uploads first, so that a frame never has to do both.
  if (g_switch.stage == kHdSwitch_Alloc || g_switch.stage == kHdSwitch_Upload) return;
  r->ready = HdShapeStore_Step(r->store);
  if (HdShapeStore_Failed(r->store)) FreeRooms();
}

// The first picture of the app and of the other world waits for its graphics,
// instead of showing the stock ones first. Later frames never wait.
static void WaitForGraphics(HdTileGroup wanted) {
  static HdTileSceneGroup waited = kHdScene_None;
  g_first_picture = false;
  if (!g_tile_enabled || !g_atlas_ops || g_active_scene == kHdScene_None || g_active_scene == waited) return;
  if (g_force_blank || g_brightness <= 0.001f) return;
  const bool atlas = g_active_scene == kHdScene_OverworldLightWorld ||
                     g_active_scene == kHdScene_OverworldDarkWorld ||
                     g_active_scene == kHdScene_IndoorLinksHouse;
  const double start = NowMs();
  while (NowMs() - start < g_max_wait_ms) {
    const bool atlas_ready = !atlas || g_switch.resident == wanted || wanted == kHdTileGroup_None ||
                             (g_switch.failed & (1u << wanted));
    if (atlas_ready && (!g_rooms.store || g_rooms.ready)) break;
    const struct timespec pause = {0, 1000000};
    if (g_switch.stage == kHdSwitch_Decode || atlas_ready) nanosleep(&pause, NULL);
    StepGroups(wanted);
    StepRooms();
  }
  waited = g_active_scene;
  g_first_picture = true;
  if (NowMs() - start > 1.0) HD_TILE_LOGI("HD graphics: waited %.0f ms", NowMs() - start);
}

void HdTile_SetMaxWait(int ms) {
  g_max_wait_ms = ms;
}

bool HdTile_GroupsInit(const char *root, int gl_max_texture_size,
                       HdTileImageLoader loader, const HdTileAtlasOps *ops) {
  HdTile_GroupsDestroy();
  g_sprite_shapes_path[0] = 0;
  char path[kHdTileMaxPathLen], err[192] = {0};
  snprintf(path, sizeof(path), "%s/manifest.json", root);
  if (!HdTile_LoadManifestGroups(g_regs, path, err, sizeof(err))) {
    HD_TILE_LOGW("HD tile pack unavailable (falling back to stock): %s", err);
    return false;
  }
  // The sprites do not depend on the tiles: they work even if no atlas fits.
  if (g_regs[kHdTileGroup_Light].sprite_shapes_file[0])
    snprintf(g_sprite_shapes_path, sizeof(g_sprite_shapes_path), "%s/%s", root,
             g_regs[kHdTileGroup_Light].sprite_shapes_file);
  g_gl_max = gl_max_texture_size;
  bool any = false;
  for (int i = 0; i < kHdTileGroupCount; i++) {
    int cols, w, h;
    // OpenGL ES 3.0 only guarantees 2048. Keep the stock graphics on GPUs that
    // cannot hold the atlas instead of drawing from an incomplete texture.
    if (HdTile_AtlasLayout(&g_regs[i], gl_max_texture_size, &cols, &w, &h)) {
      const int step = UploadRows(w);
      g_switch.slices[i] = (h + step - 1) / step;
      any = true;
    } else {
      HD_TILE_LOGW("HD tile group %d not used: %d tiles, atlas %dx%d (limits: %d, %zu bytes, GL %d)",
                   i, g_regs[i].entry_count, w, h, g_regs[i].max_atlas_dim,
                   g_regs[i].max_decoded_bytes, gl_max_texture_size);
      g_switch.failed |= (uint8_t)(1u << i);
    }
  }
  if (!any) {
    HdTile_GroupsDestroy();
    return false;
  }
  g_decoder.root = root;
  g_decoder.loader = loader;
  g_atlas_ops = ops;
  InitRooms(root);
  return true;
}

void HdTile_GroupsDestroy(void) {
  FreeRooms();
  FreeDecoder();
  if (g_atlas_ops) ReleaseAtlas();
  g_atlas_ops = NULL;
  for (int i = 0; i < kHdTileGroupCount; i++) HdTile_RegistryFree(&g_regs[i]);
  HdTile_SwitchInit(&g_switch);
  g_tile_active = false;
}

HdTileGroup HdTile_ResidentGroup(void) {
  return g_switch.resident;
}

bool HdTile_WorldCells(bool dark, const uint16_t *words, uint32_t *out) {
  enum { kTiles = 512, kChunk = 32, kMargin = 16 };
  if (!g_tile_enabled || !g_reg_loaded || g_switch.resident != (dark ? kHdTileGroup_Dark : kHdTileGroup_Light)) return false;
  const HdTileSceneGroup scene = dark ? kHdScene_OverworldDarkWorld : kHdScene_OverworldLightWorld;
  uint16_t *cell = (uint16_t *)malloc(sizeof(uint16_t) * (size_t)g_reg.entry_count);
  if (!cell) return false;
  for (int i = 0, n = 0; i < g_reg.entry_count; i++) {
    cell[i] = (uint16_t)n;
    n += g_reg.entries[i].frame_count > 0 ? g_reg.entries[i].frame_count : 1;
  }
  // A window of 64 x 64 tiles as in video memory. Its middle is read, the rest are the
  // neighbours, which decide about some tiles.
  static uint16_t map[4 * 1024];
  for (int cy = 0; cy < kTiles; cy += kChunk)
    for (int cx = 0; cx < kTiles; cx += kChunk) {
      for (int y = 0; y < 64; y++)
        for (int x = 0; x < 64; x++) {
          int wx = cx - kMargin + x, wy = cy - kMargin + y;
          wx = wx < 0 ? 0 : wx >= kTiles ? kTiles - 1 : wx;
          wy = wy < 0 ? 0 : wy >= kTiles ? kTiles - 1 : wy;
          map[(y >> 5) * 2048 + (x >> 5) * 1024 + (y & 31) * 32 + (x & 31)] = words[wy * kTiles + wx];
        }
      for (int y = kMargin; y < kMargin + kChunk; y += 2)
        for (int x = kMargin; x < kMargin + kChunk; x += 2) {
          const int wx = cx - kMargin + x, wy = cy - kMargin + y, area = (wy >> 6) * 8 + (wx >> 6);
          HdTileMatch m;
          uint32_t v = 0;
          if (HdTile_ResolveAtTilemapPos(&g_reg, scene, map, 0, true, true, x, y, words[wy * kTiles + wx], &m)) {
            const uint16_t slot = dark ? HdTile_DarkVariant(&g_reg, 0x40 + area, m.slot)
                                       : HdTile_DesertVariant(&g_reg, area, m.slot);
            if (slot) v = ((uint32_t)cell[slot - 1] + 1) << 2 | (m.flags & (kHdTileFlag_HFlip | kHdTileFlag_VFlip));
          }
          out[(wy >> 1) * (kTiles / 2) + (wx >> 1)] = v;
        }
    }
  free(cell);
  return true;
}

const char *HdTile_SpriteShapesPath(void) {
  return g_sprite_shapes_path;
}

#ifndef HD_TILE_NO_GL
static uint8_t *LoadPng(const char *path, int *width, int *height) {
  return stbi_load(path, width, height, NULL, 4);
}

static GLuint CreateTexture(GLint filter) {
  GLuint tex = 0;
  glGenTextures(1, &tex);
  glBindTexture(GL_TEXTURE_2D, tex);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  return tex;
}

bool HdTile_GlAtlas(unsigned int *out_tex, int *out_cols) {
  *out_tex = g_tile_gl.atlas_tex;
  *out_cols = g_tile_gl.atlas_cols;
  return g_reg_loaded && g_tile_gl.atlas_tex != 0 && g_tile_gl.atlas_cols > 0;
}

static void GlReleaseAtlas(void) {
  if (g_tile_gl.atlas_tex) glDeleteTextures(1, &g_tile_gl.atlas_tex);
  if (g_tile_gl.meta_tex) glDeleteTextures(1, &g_tile_gl.meta_tex);
  g_tile_gl.atlas_tex = 0;
  g_tile_gl.meta_tex = 0;
}

static bool GlAllocAtlas(int cols, int width, int height, const uint8_t *meta, int entries) {
  GLint prev = 0;
  glGetIntegerv(GL_TEXTURE_BINDING_2D, &prev);
  for (int i = 0; i < 8 && glGetError() != GL_NO_ERROR; i++) {}
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
  g_tile_gl.atlas_tex = CreateTexture(GL_LINEAR);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
  g_tile_gl.meta_tex = CreateTexture(GL_NEAREST);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, entries, 3, 0, GL_RGBA, GL_UNSIGNED_BYTE, meta);
  const bool ok = glGetError() == GL_NO_ERROR;
  glBindTexture(GL_TEXTURE_2D, (GLuint)prev);
  g_tile_gl.atlas_cols = cols;
  g_tile_gl.atlas_w = width;
  g_tile_gl.atlas_h = height;
  g_tile_gl.meta_count = entries;
  return ok;
}

static void GlUploadAtlas(int width, int y, int rows, const uint8_t *rgba) {
  GLint prev = 0;
  glGetIntegerv(GL_TEXTURE_BINDING_2D, &prev);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
  glBindTexture(GL_TEXTURE_2D, g_tile_gl.atlas_tex);
  glTexSubImage2D(GL_TEXTURE_2D, 0, 0, y, width, rows, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
  glBindTexture(GL_TEXTURE_2D, (GLuint)prev);
}

static void GlReleaseRooms(void) {
  if (g_tile_gl.shape_tex) glDeleteTextures(1, &g_tile_gl.shape_tex);
  if (g_tile_gl.palette_tex) glDeleteTextures(1, &g_tile_gl.palette_tex);
  g_tile_gl.shape_tex = 0;
  g_tile_gl.palette_tex = 0;
}

static bool GlAllocRooms(int width, int height) {
  GLint prev = 0;
  glGetIntegerv(GL_TEXTURE_BINDING_2D, &prev);
  for (int i = 0; i < 8 && glGetError() != GL_NO_ERROR; i++) {}
  // Both hold numbers: never let the GPU interpolate them.
  g_tile_gl.shape_tex = CreateTexture(GL_NEAREST);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
  g_tile_gl.palette_tex = CreateTexture(GL_NEAREST);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 16, 8 + kHdTextPalettes, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
  const bool ok = glGetError() == GL_NO_ERROR;
  glBindTexture(GL_TEXTURE_2D, (GLuint)prev);
  return ok;
}

static void GlUploadRoomCell(int x, int y, const uint8_t *rgba) {
  GLint prev = 0;
  glGetIntegerv(GL_TEXTURE_BINDING_2D, &prev);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
  glBindTexture(GL_TEXTURE_2D, g_tile_gl.shape_tex);
  glTexSubImage2D(GL_TEXTURE_2D, 0, x, y, kHdShapeSize, kHdShapeSize, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
  glBindTexture(GL_TEXTURE_2D, (GLuint)prev);
}

static const HdTileAtlasOps kGlAtlasOps = {
  GlReleaseAtlas, GlAllocAtlas, GlUploadAtlas,
  {GlAllocRooms, GlUploadRoomCell, GlReleaseRooms},
};

void HdTile_GlShapeTextures(unsigned int *out_cells, unsigned int *out_palette) {
  *out_cells = g_tile_gl.shape_tex;
  *out_palette = g_tile_gl.palette_tex;
}

void HdTile_GlInit(bool opengl_es) {
  HdTile_GlDestroy();
  g_tile_gl.opengl_es = opengl_es;
  if (!opengl_es) return;

  GLint gl_max = 0;
  glGetIntegerv(GL_MAX_TEXTURE_SIZE, &gl_max);
  if (!HdTile_GroupsInit("hd-pack", gl_max, LoadPng, &kGlAtlasOps)) return;

  g_tile_gl.prov_tex = CreateTexture(GL_NEAREST);
  g_tile_gl.math_tex = CreateTexture(GL_NEAREST);

  g_tile_gl.prog = LinkProgram(kTileVsEs, kTileFsEs);
  if (!g_tile_gl.prog) {
    HdTile_GlDestroy();
    return;
  }
  g_tile_gl.u_prov_tex = glGetUniformLocation(g_tile_gl.prog, "uProvTex");
  g_tile_gl.u_atlas_tex = glGetUniformLocation(g_tile_gl.prog, "uAtlasTex");
  g_tile_gl.u_snes_tex = glGetUniformLocation(g_tile_gl.prog, "uSnesTex");
  g_tile_gl.u_meta_tex = glGetUniformLocation(g_tile_gl.prog, "uMetaTex");
  g_tile_gl.u_math_tex = glGetUniformLocation(g_tile_gl.prog, "uMathTex");
  g_tile_gl.u_has_snes_tex = glGetUniformLocation(g_tile_gl.prog, "uHasSnesTex");
  g_tile_gl.u_has_math_tex = glGetUniformLocation(g_tile_gl.prog, "uHasMathTex");
  g_tile_gl.u_snes_size = glGetUniformLocation(g_tile_gl.prog, "uSnesSize");
  g_tile_gl.u_atlas_size = glGetUniformLocation(g_tile_gl.prog, "uAtlasSize");
  g_tile_gl.u_atlas_cols = glGetUniformLocation(g_tile_gl.prog, "uAtlasCols");
  g_tile_gl.u_tile_size = glGetUniformLocation(g_tile_gl.prog, "uTileSize");
  g_tile_gl.u_cell_stride = glGetUniformLocation(g_tile_gl.prog, "uCellStride");
  g_tile_gl.u_brightness = glGetUniformLocation(g_tile_gl.prog, "uBrightness");
  g_tile_gl.u_math_backdrop = glGetUniformLocation(g_tile_gl.prog, "uMathBackdrop");
  g_tile_gl.u_fade_add = glGetUniformLocation(g_tile_gl.prog, "uFadeAdd");
  g_tile_gl.u_fade_lo = glGetUniformLocation(g_tile_gl.prog, "uFadeLo");
  g_tile_gl.u_fade_hi = glGetUniformLocation(g_tile_gl.prog, "uFadeHi");
  g_tile_gl.u_flip_y = glGetUniformLocation(g_tile_gl.prog, "uFlipY");
  g_tile_gl.u_harmonize = glGetUniformLocation(g_tile_gl.prog, "uHarmonize");
  g_tile_gl.u_contact_shadow = glGetUniformLocation(g_tile_gl.prog, "uContactShadow");
  g_tile_gl.u_material_relief = glGetUniformLocation(g_tile_gl.prog, "uMaterialRelief");
  g_tile_gl.u_lamp_pos = glGetUniformLocation(g_tile_gl.prog, "uLampPos");
  g_tile_gl.u_lamp_params = glGetUniformLocation(g_tile_gl.prog, "uLampParams");
  g_tile_gl.u_ambient_warmth = glGetUniformLocation(g_tile_gl.prog, "uAmbientWarmth");
  g_tile_gl.u_anim_frame = glGetUniformLocation(g_tile_gl.prog, "uAnimFrame");
  g_tile_gl.u_scene_group = glGetUniformLocation(g_tile_gl.prog, "uSceneGroup");
  g_tile_gl.u_shape_tex = glGetUniformLocation(g_tile_gl.prog, "uShapeTex");
  g_tile_gl.u_palette_tex = glGetUniformLocation(g_tile_gl.prog, "uPaletteTex");
  g_tile_gl.u_grounds = glGetUniformLocation(g_tile_gl.prog, "uGrounds");
  g_tile_gl.u_camera = glGetUniformLocation(g_tile_gl.prog, "uCamera");

  static const float kQuadVerts[] = {
    -1.0f,  1.0f,  0.0f, 0.0f,
    -1.0f, -1.0f,  0.0f, 1.0f,
     1.0f,  1.0f,  1.0f, 0.0f,
     1.0f, -1.0f,  1.0f, 1.0f,
  };
  glGenVertexArrays(1, &g_tile_gl.vao);
  glGenBuffers(1, &g_tile_gl.vbo);
  glBindVertexArray(g_tile_gl.vao);
  glBindBuffer(GL_ARRAY_BUFFER, g_tile_gl.vbo);
  glBufferData(GL_ARRAY_BUFFER, sizeof(kQuadVerts), kQuadVerts, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)(2 * sizeof(float)));
  glEnableVertexAttribArray(1);
  glBindVertexArray(0);

  g_tile_gl.ready = true;
  g_last_logged_mode = -1;
  HD_TILE_LOGI("HD tile layer ready (%d + %d tiles in 2 groups, 1px gutter, lighting+anim enabled)",
               g_regs[kHdTileGroup_Light].entry_count, g_regs[kHdTileGroup_Dark].entry_count);
}

void HdTile_GlDestroy(void) {
  HdTile_GroupsDestroy();
  if (g_tile_gl.prov_tex) glDeleteTextures(1, &g_tile_gl.prov_tex);
  if (g_tile_gl.math_tex) glDeleteTextures(1, &g_tile_gl.math_tex);
  if (g_tile_gl.prog) glDeleteProgram(g_tile_gl.prog);
  if (g_tile_gl.vao) glDeleteVertexArrays(1, &g_tile_gl.vao);
  if (g_tile_gl.vbo) glDeleteBuffers(1, &g_tile_gl.vbo);
  memset(&g_tile_gl, 0, sizeof(g_tile_gl));
  free(g_prov_buf);
  g_prov_buf = NULL;
  g_prov_w = 0;
  g_prov_h = 0;
  free(g_math_buf);
  g_math_buf = NULL;
  g_math_w = 0;
  g_math_h = 0;
  g_tile_active = false;
  g_prov_dirty = false;
  g_math_dirty = false;
  g_frame_has_math = false;
  g_line_has_math = false;
  g_composited_post_xbr = false;
  g_last_logged_mode = -1;
  g_anim_clock = 0;
  g_prev_anim_frame = 0;
  g_has_anim_frame = false;
}

// Without its atlas or the shape library the shader never samples from it, but
// every sampler needs a complete texture.
static void BindOrPlaceholder(GLuint tex) {
  glBindTexture(GL_TEXTURE_2D, tex ? tex : g_tile_gl.prov_tex);
}

static void RenderTilePass(int vp_x, int vp_y, int vp_w, int vp_h,
                           unsigned int snes_tex, bool post_xbr_mode) {
  GLint prev_fbo = 0;
  GLint prev_vao = 0;
  GLint prev_vbo = 0;
  GLint prev_prog = 0;
  GLint prev_active_tex = GL_TEXTURE0;
  GLboolean prev_blend = glIsEnabled(GL_BLEND);

  glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prev_fbo);
  glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &prev_vao);
  glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &prev_vbo);
  glGetIntegerv(GL_CURRENT_PROGRAM, &prev_prog);
  glGetIntegerv(GL_ACTIVE_TEXTURE, &prev_active_tex);

  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, g_tile_gl.prov_tex);
  if (g_prov_dirty) {
    if (g_tile_gl.prov_tex_w == g_prov_w && g_tile_gl.prov_tex_h == g_prov_h) {
      glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, g_prov_w, g_prov_h,
                      GL_RGBA, GL_UNSIGNED_BYTE, g_prov_buf);
    } else {
      g_tile_gl.prov_tex_w = g_prov_w;
      g_tile_gl.prov_tex_h = g_prov_h;
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, g_prov_w, g_prov_h, 0,
                   GL_RGBA, GL_UNSIGNED_BYTE, g_prov_buf);
    }
    g_prov_dirty = false;
  }

  if (!post_xbr_mode) {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
  }
  glViewport(vp_x, vp_y, vp_w, vp_h);
  glEnable(GL_BLEND);
  if (post_xbr_mode) {
    // Write HD RGB into Pass 0 FBO and drive alpha toward 0 on HD-replaced texels
    // so lighting.glsl avoids mixing 20% of blocky OrigTexture onto HD tiles.
    glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA,
                        GL_ZERO, GL_ONE_MINUS_SRC_ALPHA);
  } else {
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  }
  glDisable(GL_DEPTH_TEST);
  glDisable(GL_SCISSOR_TEST);

  HdTileLightingParams lp;
  HdTile_ComputeLightingParams(g_active_scene, &g_frame, post_xbr_mode, &lp);

  glUseProgram(g_tile_gl.prog);
  glUniform1i(g_tile_gl.u_prov_tex, 0);

  glActiveTexture(GL_TEXTURE1);
  BindOrPlaceholder(g_tile_gl.atlas_tex);
  glUniform1i(g_tile_gl.u_atlas_tex, 1);

  glActiveTexture(GL_TEXTURE2);
  if (snes_tex != 0) {
    glBindTexture(GL_TEXTURE_2D, (GLuint)snes_tex);
    glUniform1i(g_tile_gl.u_snes_tex, 2);
    glUniform1i(g_tile_gl.u_has_snes_tex, 1);
  } else {
    glBindTexture(GL_TEXTURE_2D, g_tile_gl.prov_tex);
    glUniform1i(g_tile_gl.u_snes_tex, 2);
    glUniform1i(g_tile_gl.u_has_snes_tex, 0);
  }

  glActiveTexture(GL_TEXTURE3);
  BindOrPlaceholder(g_tile_gl.meta_tex);
  glUniform1i(g_tile_gl.u_meta_tex, 3);

  glActiveTexture(GL_TEXTURE4);
  if (g_frame_has_math && g_math_buf) {
    glBindTexture(GL_TEXTURE_2D, g_tile_gl.math_tex);
    if (g_math_dirty) {
      if (g_tile_gl.math_tex_w == g_math_w && g_tile_gl.math_tex_h == g_math_h) {
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, g_math_w, g_math_h,
                        GL_RGBA, GL_UNSIGNED_BYTE, g_math_buf);
      } else {
        g_tile_gl.math_tex_w = g_math_w;
        g_tile_gl.math_tex_h = g_math_h;
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, g_math_w, g_math_h, 0,
                     GL_RGBA, GL_UNSIGNED_BYTE, g_math_buf);
      }
      g_math_dirty = false;
    }
    glUniform1i(g_tile_gl.u_math_tex, 4);
    glUniform1i(g_tile_gl.u_has_math_tex, 1);
  } else {
    glBindTexture(GL_TEXTURE_2D, g_tile_gl.prov_tex);
    glUniform1i(g_tile_gl.u_math_tex, 4);
    glUniform1i(g_tile_gl.u_has_math_tex, 0);
  }

  glActiveTexture(GL_TEXTURE5);
  BindOrPlaceholder(g_tile_gl.shape_tex);
  glUniform1i(g_tile_gl.u_shape_tex, 5);

  glActiveTexture(GL_TEXTURE6);
  BindOrPlaceholder(g_tile_gl.palette_tex);
  if (g_rooms_active && g_rooms.palette_dirty) {
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 16, 8 + kHdTextPalettes, GL_RGBA, GL_UNSIGNED_BYTE, g_rooms.palette);
    g_rooms.palette_dirty = false;
  }
  glUniform1i(g_tile_gl.u_palette_tex, 6);
  GLint grounds[kHdRoomGrounds * 2] = {0};
  for (int i = 0; i < g_ground_count * 2; i++) grounds[i] = g_grounds[i / 2][i & 1];
  glUniform2iv(g_tile_gl.u_grounds, kHdRoomGrounds, grounds);
  glUniform2i(g_tile_gl.u_camera, g_frame.cam_x, g_frame.cam_y);

  glUniform2f(g_tile_gl.u_snes_size, (float)g_prov_w, (float)g_prov_h);
  glUniform2i(g_tile_gl.u_atlas_size, g_tile_gl.atlas_w, g_tile_gl.atlas_h);
  glUniform1i(g_tile_gl.u_atlas_cols, g_tile_gl.atlas_cols);
  glUniform1i(g_tile_gl.u_tile_size, kHdTileSize);
  glUniform1i(g_tile_gl.u_cell_stride, kHdTileAtlasStride);
  glUniform1f(g_tile_gl.u_brightness, g_brightness);
  float backdrop[3];
  HdTile_GetMathBackdrop(backdrop);
  glUniform3fv(g_tile_gl.u_math_backdrop, 1, backdrop);
  glUniform3fv(g_tile_gl.u_fade_add, 1, g_effect.add);
  glUniform3fv(g_tile_gl.u_fade_lo, 1, g_effect.lo);
  glUniform3fv(g_tile_gl.u_fade_hi, 1, g_effect.hi);
  glUniform1f(g_tile_gl.u_flip_y, post_xbr_mode ? 1.0f : 0.0f);
  glUniform1f(g_tile_gl.u_harmonize, lp.harmonize_strength);
  glUniform1f(g_tile_gl.u_contact_shadow, lp.contact_shadow);
  glUniform1f(g_tile_gl.u_material_relief, lp.material_relief);
  glUniform2f(g_tile_gl.u_lamp_pos, lp.lamp_u, lp.lamp_v);
  glUniform2f(g_tile_gl.u_lamp_params, lp.lamp_strength, lp.lamp_radius);
  glUniform1f(g_tile_gl.u_ambient_warmth, lp.ambient_warmth);
  glUniform1f(g_tile_gl.u_anim_frame, (float)g_anim_clock);
  glUniform1i(g_tile_gl.u_scene_group, (int)g_active_scene);

  glBindVertexArray(g_tile_gl.vao);
  glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

  int mode_id = post_xbr_mode ? 1 : 2;
  if (g_last_logged_mode != mode_id) {
    g_last_logged_mode = mode_id;
    GLenum err = glGetError();
    HD_TILE_LOGI("HD tile lighting composition: %s (%dx%d, scene=%d, harm=%.2f, shadow=%.2f, relief=%.2f, lamp=%.2f, gl_err=0x%x)",
                 post_xbr_mode ? "post-xBR pre-lighting FBO" : "final framebuffer fallback",
                 vp_w, vp_h, (int)g_active_scene,
                 lp.harmonize_strength, lp.contact_shadow, lp.material_relief, lp.lamp_strength,
                 (unsigned)err);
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

bool HdTile_GlRenderPostXbr(int fbo_w, int fbo_h, unsigned int snes_tex,
                            bool is_diorama_shader, int n_pass,
                            const char *pass0_file, const char *pass1_file) {
  if (!g_tile_gl.ready || !g_tile_active || !g_prov_buf ||
      g_prov_w <= 0 || g_prov_h <= 0 || fbo_w <= 0 || fbo_h <= 0) {
    return false;
  }
  if (HdTile_SelectCompositeMode(is_diorama_shader, n_pass, pass0_file, pass1_file) !=
      kHdTileComposite_PostXbr) {
    return false;
  }
  RenderTilePass(0, 0, fbo_w, fbo_h, snes_tex, true);
  g_composited_post_xbr = true;
  return true;
}

void HdTile_GlRenderWithSnes(int drawable_w, int drawable_h,
                             int vp_x, int vp_y, int vp_w, int vp_h,
                             unsigned int snes_tex) {
  (void)drawable_w;
  (void)drawable_h;
  if (g_composited_post_xbr) {
    return;
  }
  if (!g_tile_gl.ready || !g_tile_active || !g_prov_buf ||
      g_prov_w <= 0 || g_prov_h <= 0 || vp_w <= 0 || vp_h <= 0) {
    return;
  }
  RenderTilePass(vp_x, vp_y, vp_w, vp_h, snes_tex, false);
}

void HdTile_GlRender(int drawable_w, int drawable_h,
                     int vp_x, int vp_y, int vp_w, int vp_h) {
  HdTile_GlRenderWithSnes(drawable_w, drawable_h, vp_x, vp_y, vp_w, vp_h, 0u);
}

#endif  // HD_TILE_NO_GL
