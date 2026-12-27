// Native OpenGL ES 3.0 4x/HD HUD Icons renderer for Moon Pearl.
//
// Renders crisp high-resolution hearts, rupees, bombs, arrows, keys, magic meter,
// gold-beveled equipped item box, 36-item Nano Banana inventory/equipment icons,
// and Overworld/Dungeon map markers at full native OpenGL ES output resolution
// AFTER GlslShader_Render — working identically in both "Diorama HD" and
// "Scharfe Pixel", with zero miniature blur/bloom bleed and full widescreen HUD
// and INIDISP fade support.

#include "hd_hud_icons.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef HD_HUD_NO_GL
#include "third_party/gl_core/gl_core_3_1.h"
#include "third_party/stb/stb_image.h"
#ifdef __ANDROID__
#include <android/log.h>
#define HD_HUD_LOGI(...) __android_log_print(ANDROID_LOG_INFO, "moonpearl", __VA_ARGS__)
#define HD_HUD_LOGW(...) __android_log_print(ANDROID_LOG_WARN, "moonpearl", __VA_ARGS__)
#else
#define HD_HUD_LOGI(...) fprintf(stderr, __VA_ARGS__)
#define HD_HUD_LOGW(...) fprintf(stderr, __VA_ARGS__)
#endif
#endif

// Status atlas cell indices (hd-hud/hud_status_hd.png, 8x8 grid of 64x64)
enum {
  kCell_HeartFull = 0,
  kCell_HeartHalf = 1,
  kCell_HeartEmpty = 2,
  kCell_Rupee = 3,
  kCell_Bomb = 4,
  kCell_Arrow = 5,
  kCell_SilverArrow = 6,
  kCell_Key = 7,
  kCell_Digit0 = 8,      // 8..17 = '0'..'9'
  kCell_MagicCap = 18,
  kCell_MagicBody = 19,
  kCell_MagicBot = 20,
  kCell_MagicFill = 21,
  kCell_MagicHalfCap = 22,
  // Row 3: 24..27 (4x1) = LIFE banner
  kCell_MapLink = 28,
  kCell_MapBoss = 29,
  kCell_MapBeacon = 30,
  kCell_MapTarget = 31,
  // Row 4..5: (0..1, 4..5) (2x2) = Equipped Item Box Frame
  kCell_TunicGreen = 34,
  kCell_TunicBlue = 35,
  kCell_TunicRed = 36,
  kCell_SwordFighter = 37,
  kCell_SwordTempered = 38,
  kCell_SwordGolden = 39,
  kCell_ShieldFighter = 42,
  kCell_ShieldRed = 43,
  kCell_Shovel = 44,
  kCell_BottleFairy = 45,
  kCell_BottleBee = 46,
  kCell_Crystal = 47,
};

typedef struct HdMapMarker {
  HdHudMapMarkerKind kind;
  float x;
  float y;
  float size;
} HdMapMarker;

typedef struct HdHudRuntimeState {
  HdHudFrameState frame;
  bool has_frame;
  bool force_blank;
  float brightness;
  HdMapMarker markers[kHdHudMaxMapMarkers];
  int marker_count;
} HdHudRuntimeState;

static HdHudRuntimeState g_hud = {
  .brightness = 1.0f,
};

#ifndef HD_HUD_NO_GL
enum {
  kHdHudMaxQuads = 256,
};

typedef struct HdHudGl {
  bool ready;
  bool opengl_es;
  GLuint status_tex;
  GLuint items_tex;
  GLuint white_tex;
  GLuint prog;
  GLuint vao;
  GLuint vbo;
  GLint u_tex;
  GLint u_brightness;
} HdHudGl;

static HdHudGl g_hud_gl;
#endif

// ---------------------------------------------------------------------------
// Pure mapping & projection helpers (unit-testable)
// ---------------------------------------------------------------------------

static HdHudIconRef MapBottleVal(uint8_t bottle_val) {
  HdHudIconRef ref = {kHdAtlas_None, -1};
  switch (bottle_val) {
    case 1: ref.atlas = kHdAtlas_Items;  ref.cell = 6;  break;  // Mushroom
    case 2: ref.atlas = kHdAtlas_Items;  ref.cell = 18; break;  // Empty bottle
    case 3: ref.atlas = kHdAtlas_Items;  ref.cell = 19; break;  // Red potion
    case 4: ref.atlas = kHdAtlas_Items;  ref.cell = 20; break;  // Green potion
    case 5: ref.atlas = kHdAtlas_Items;  ref.cell = 21; break;  // Blue potion
    case 6: ref.atlas = kHdAtlas_Status; ref.cell = kCell_BottleFairy; break;
    case 7:
    case 8: ref.atlas = kHdAtlas_Status; ref.cell = kCell_BottleBee;   break;
    default: break;
  }
  return ref;
}

HdHudIconRef HdHud_MapInventoryItem(int item_id, uint8_t item_val, uint8_t bottle_val) {
  HdHudIconRef ref = {kHdAtlas_None, -1};
  if (item_id < 1 || item_id > 20)
    return ref;
  if (item_id == 16) {
    return MapBottleVal(bottle_val);
  }
  if (item_val == 0)
    return ref;

  switch (item_id) {
    case 1:  // Bow (1,3 = no arrows; 2,4 = with arrows)
      ref.atlas = kHdAtlas_Items;
      ref.cell = (item_val == 2 || item_val == 4) ? 1 : 0;
      break;
    case 2:  // Boomerang (1 = blue, 2 = red)
      ref.atlas = kHdAtlas_Items;
      ref.cell = (item_val >= 2) ? 3 : 2;
      break;
    case 3:  ref.atlas = kHdAtlas_Items; ref.cell = 4;  break;  // Hookshot
    case 4:  ref.atlas = kHdAtlas_Items; ref.cell = 5;  break;  // Bombs
    case 5:  // Mushroom (1) / Magic Powder (2)
      ref.atlas = kHdAtlas_Items;
      ref.cell = (item_val >= 2) ? 7 : 6;
      break;
    case 6:  ref.atlas = kHdAtlas_Items; ref.cell = 8;  break;  // Fire Rod
    case 7:  ref.atlas = kHdAtlas_Items; ref.cell = 9;  break;  // Ice Rod
    case 8:  ref.atlas = kHdAtlas_Items; ref.cell = 10; break;  // Bombos
    case 9:  ref.atlas = kHdAtlas_Items; ref.cell = 11; break;  // Ether
    case 10: ref.atlas = kHdAtlas_Items; ref.cell = 12; break;  // Quake
    case 11: ref.atlas = kHdAtlas_Items; ref.cell = 13; break;  // Lamp
    case 12: ref.atlas = kHdAtlas_Items; ref.cell = 14; break;  // Hammer
    case 13:  // Shovel (1) / Flute (2,3)
      if (item_val == 1) {
        ref.atlas = kHdAtlas_Status;
        ref.cell = kCell_Shovel;
      } else {
        ref.atlas = kHdAtlas_Items;
        ref.cell = 15;
      }
      break;
    case 14: ref.atlas = kHdAtlas_Items; ref.cell = 16; break;  // Bug Net
    case 15: ref.atlas = kHdAtlas_Items; ref.cell = 17; break;  // Book of Mudora
    case 17: ref.atlas = kHdAtlas_Items; ref.cell = 22; break;  // Cane of Somaria
    case 18: ref.atlas = kHdAtlas_Items; ref.cell = 23; break;  // Cane of Byrna
    case 19: ref.atlas = kHdAtlas_Items; ref.cell = 24; break;  // Magic Cape
    case 20: ref.atlas = kHdAtlas_Items; ref.cell = 25; break;  // Magic Mirror
    default: break;
  }
  return ref;
}

HdHudIconRef HdHud_MapSword(uint8_t sword_type) {
  HdHudIconRef ref = {kHdAtlas_None, -1};
  switch (sword_type) {
    case 1: ref.atlas = kHdAtlas_Status; ref.cell = kCell_SwordFighter;  break;
    case 2: ref.atlas = kHdAtlas_Items;  ref.cell = 34;                  break;  // Master Sword
    case 3: ref.atlas = kHdAtlas_Status; ref.cell = kCell_SwordTempered; break;
    case 4: ref.atlas = kHdAtlas_Status; ref.cell = kCell_SwordGolden;   break;
    default: break;
  }
  return ref;
}

HdHudIconRef HdHud_MapShield(uint8_t shield_type) {
  HdHudIconRef ref = {kHdAtlas_None, -1};
  switch (shield_type) {
    case 1: ref.atlas = kHdAtlas_Status; ref.cell = kCell_ShieldFighter; break;
    case 2: ref.atlas = kHdAtlas_Status; ref.cell = kCell_ShieldRed;     break;
    case 3: ref.atlas = kHdAtlas_Items;  ref.cell = 35;                  break;  // Mirror Shield
    default: break;
  }
  return ref;
}

HdHudIconRef HdHud_MapArmor(uint8_t armor_type) {
  HdHudIconRef ref = {kHdAtlas_Status, kCell_TunicGreen};
  if (armor_type == 1) ref.cell = kCell_TunicBlue;
  else if (armor_type >= 2) ref.cell = kCell_TunicRed;
  return ref;
}

int HdHud_ComputeHearts(uint8_t capacity, uint8_t current, HdHudHeartState out_hearts[20]) {
  int total = (int)(capacity >> 3);
  if (total < 0) total = 0;
  if (total > 20) total = 20;
  int hp = (int)((current + 3) & ~3);
  for (int i = 0; i < total; i++) {
    int rem = hp - i * 8;
    if (rem >= 5)
      out_hearts[i] = kHdHeart_Full;
    else if (rem >= 1)
      out_hearts[i] = kHdHeart_Half;
    else
      out_hearts[i] = kHdHeart_Empty;
  }
  return total;
}

HdHudRectF HdHud_ProjectHudRectToNdc(float bg3_x0, float bg3_y0,
                                     float bg3_x1, float bg3_y1,
                                     int snes_w, int snes_h,
                                     int hud_shift, bool is_right_block) {
  if (snes_w <= 0) snes_w = 256;
  if (snes_h <= 0) snes_h = 224;
  float x_origin = (float)(snes_w - 256) * 0.5f;
  float shift = is_right_block ? (float)hud_shift : -(float)hud_shift;
  float sx0 = x_origin + shift + bg3_x0;
  float sx1 = x_origin + shift + bg3_x1;

  HdHudRectF r;
  r.x0 = (sx0 / (float)snes_w) * 2.0f - 1.0f;
  r.x1 = (sx1 / (float)snes_w) * 2.0f - 1.0f;
  r.y0 = 1.0f - (bg3_y0 / (float)snes_h) * 2.0f;  // top
  r.y1 = 1.0f - (bg3_y1 / (float)snes_h) * 2.0f;  // bottom
  return r;
}

// ---------------------------------------------------------------------------
// Frame state & suppression hooks
// ---------------------------------------------------------------------------

static struct {
  bool fresh;   // set by the game for the coming frame
  bool active;
  float cx, cy, radius;
} g_spot;

float HdHud_SpotlightRadius(const uint16_t *table, int lines, float cx, float cy) {
  float best = 1e6f;
  for (int y = 0; y < lines; y++) {
    const int left = table[y] & 255, right = table[y] >> 8;
    float dy = fabsf((float)y + 0.5f - cy) - 0.5f, dx = 0.0f;
    if (dy < 0.0f) dy = 0.0f;
    if (left <= right) {
      // The window ends at the picture without a black pixel next to it.
      const float l = left > 0 ? cx - (float)left : 1e6f, r = right < 255 ? (float)(right + 1) - cx : 1e6f;
      dx = l < r ? l : r;
      if (dx < 0.0f) dx = 0.0f;
    }
    const float d = sqrtf(dx * dx + dy * dy);
    if (d < best) best = d;
  }
  return best;
}

void HdHud_SetSpotlight(const uint16_t *table, int center_x, int center_y) {
  g_spot.fresh = true;
  g_spot.cx = (float)center_x + 0.5f;
  g_spot.cy = (float)center_y + 0.5f;
  g_spot.radius = HdHud_SpotlightRadius(table, 224, g_spot.cx, g_spot.cy);
}

void HdHud_SyncFrame(const HdHudFrameState *state) {
  if (!state) return;
  g_hud.frame = *state;
  g_spot.active = g_spot.fresh;
  g_spot.fresh = false;
  if (g_hud.frame.snes_w <= 0) g_hud.frame.snes_w = 256;
  if (g_hud.frame.snes_h <= 0) g_hud.frame.snes_h = 224;
  g_hud.has_frame = true;
  g_hud.force_blank = (state->inidisp & 0x80) != 0;
  g_hud.brightness = (float)(state->inidisp & 0x0f) / 15.0f;

  bool is_ow_map = (state->main_mod == 14 && state->sub_mod == 7);
  bool is_dung_map = (state->main_mod == 14 && state->sub_mod == 3);
  if (!is_ow_map && !is_dung_map) {
    g_hud.marker_count = 0;
  }
}

void HdHud_ClearMapMarkers(void) {
  g_hud.marker_count = 0;
}

void HdHud_AddMapMarker(HdHudMapMarkerKind kind, float x, float y, float size) {
  if (g_hud.marker_count >= kHdHudMaxMapMarkers)
    return;
  HdMapMarker *m = &g_hud.markers[g_hud.marker_count++];
  m->kind = kind;
  m->x = x;
  m->y = y;
  m->size = size;
}

static bool IsHdHudReadyAndVisible(void) {
#ifndef HD_HUD_NO_GL
  if (!g_hud_gl.ready)
    return false;
#endif
  if (!g_hud.has_frame || g_hud.force_blank || g_hud.brightness <= 0.001f)
    return false;
  return true;
}

static bool IsGameplayHudDrawable(void) {
  if (!IsHdHudReadyAndVisible())
    return false;
  if (!g_hud.frame.hud_shown)
    return false;
  if (g_hud.frame.bg3_hofs != 0 || g_hud.frame.bg3_vofs != 0)
    return false;
  return true;
}

#ifndef HD_HUD_NO_GL
static bool IsPauseInventoryDrawable(void) {
  if (!IsHdHudReadyAndVisible())
    return false;
  if (g_hud.frame.main_mod != 14 || g_hud.frame.sub_mod != 1)
    return false;
  // Active while menu is visible or sliding (states 2..12).
  return g_hud.frame.ow_map_state >= 2 && g_hud.frame.ow_map_state <= 12;
}
#endif

bool HdHud_ShouldSuppressGameplayLine(int line, bool *out_suppress_left,
                                      bool *out_suppress_right) {
  if (!IsGameplayHudDrawable())
    return false;
  if (line < 16 || line >= 64)
    return false;
  // Left HUD block occupies y=16..63 (magic meter, item box, counters).
  // Right HUD block occupies y=16..39 (LIFE header + up to 2 rows of hearts);
  // keep y=40..63 on the right intact for dungeon floor indicator ("1F"/"B1").
  *out_suppress_left = true;
  *out_suppress_right = (line < 40);
  return true;
}

// ---------------------------------------------------------------------------
// OpenGL ES 3.0 renderer
// ---------------------------------------------------------------------------

#ifndef HD_HUD_NO_GL

static GLuint CompileShader(GLenum type, const char *src) {
  GLuint s = glCreateShader(type);
  glShaderSource(s, 1, &src, NULL);
  glCompileShader(s);
  GLint ok = 0;
  glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
  if (!ok) {
    char log[512];
    glGetShaderInfoLog(s, sizeof(log), NULL, log);
    HD_HUD_LOGW("HD HUD shader compile error: %s", log);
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
    HD_HUD_LOGW("HD HUD program link error: %s", log);
    glDeleteProgram(prog);
    return 0;
  }
  return prog;
}

static GLuint LoadAtlasTexture(const char *path, int expected_w, int expected_h) {
  int w = 0, h = 0, ch = 0;
  unsigned char *pixels = stbi_load(path, &w, &h, &ch, 4);
  if (!pixels || w != expected_w || h != expected_h) {
    HD_HUD_LOGW("HD HUD atlas unavailable or invalid: %s (%dx%d, expected %dx%d)",
                path, w, h, expected_w, expected_h);
    if (pixels) stbi_image_free(pixels);
    return 0;
  }
  GLuint tex = 0;
  glGenTextures(1, &tex);
  glBindTexture(GL_TEXTURE_2D, tex);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
  stbi_image_free(pixels);
  return tex;
}

static const char kHudVsEs[] =
    "#version 300 es\n"
    "layout(location = 0) in vec2 aPos;\n"
    "layout(location = 1) in vec2 aUv;\n"
    "layout(location = 2) in vec4 aColor;\n"
    "out vec2 vUv;\n"
    "out vec4 vColor;\n"
    "void main() {\n"
    "  gl_Position = vec4(aPos, 0.0, 1.0);\n"
    "  vUv = aUv;\n"
    "  vColor = aColor;\n"
    "}\n";

static const char kHudFsEs[] =
    "#version 300 es\n"
    "precision highp float;\n"
    "in vec2 vUv;\n"
    "in vec4 vColor;\n"
    "uniform sampler2D uTex;\n"
    "uniform float uBrightness;\n"
    "out vec4 FragColor;\n"
    "void main() {\n"
    "  vec4 t = texture(uTex, vUv) * vColor;\n"
    "  if (t.a < 0.004) discard;\n"
    "  FragColor = vec4(t.rgb * uBrightness, t.a);\n"
    "}\n";

void HdHud_GlInit(bool opengl_es) {
  HdHud_GlDestroy();
  g_hud_gl.opengl_es = opengl_es;
  if (!opengl_es)
    return;

  g_hud_gl.status_tex = LoadAtlasTexture(
      "hd-hud/hud_status_hd.png",
      kHdStatusAtlasCols * kHdStatusAtlasCell,
      kHdStatusAtlasRows * kHdStatusAtlasCell);
  g_hud_gl.items_tex = LoadAtlasTexture(
      "hd-hud/hud_items.png",
      kHdItemsAtlasCols * kHdItemsAtlasCell,
      kHdItemsAtlasRows * kHdItemsAtlasCell);
  if (!g_hud_gl.status_tex || !g_hud_gl.items_tex) {
    HdHud_GlDestroy();
    return;
  }

  // 1x1 opaque white texture for solid dark backing quads on inventory slots.
  const uint8_t white_px[4] = {255, 255, 255, 255};
  glGenTextures(1, &g_hud_gl.white_tex);
  glBindTexture(GL_TEXTURE_2D, g_hud_gl.white_tex);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, white_px);

  g_hud_gl.prog = LinkProgram(kHudVsEs, kHudFsEs);
  if (!g_hud_gl.prog) {
    HdHud_GlDestroy();
    return;
  }
  g_hud_gl.u_tex = glGetUniformLocation(g_hud_gl.prog, "uTex");
  g_hud_gl.u_brightness = glGetUniformLocation(g_hud_gl.prog, "uBrightness");

  glGenVertexArrays(1, &g_hud_gl.vao);
  glGenBuffers(1, &g_hud_gl.vbo);
  glBindVertexArray(g_hud_gl.vao);
  glBindBuffer(GL_ARRAY_BUFFER, g_hud_gl.vbo);
  glBufferData(GL_ARRAY_BUFFER, kHdHudMaxQuads * 6 * 8 * sizeof(float), NULL, GL_DYNAMIC_DRAW);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(2 * sizeof(float)));
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(4 * sizeof(float)));
  glEnableVertexAttribArray(2);
  glBindVertexArray(0);

  g_hud_gl.ready = true;
  HD_HUD_LOGI("HD HUD icons renderer ready (status 512x512 + items 384x384)");
}

void HdHud_GlDestroy(void) {
  if (g_hud_gl.status_tex) glDeleteTextures(1, &g_hud_gl.status_tex);
  if (g_hud_gl.items_tex) glDeleteTextures(1, &g_hud_gl.items_tex);
  if (g_hud_gl.white_tex) glDeleteTextures(1, &g_hud_gl.white_tex);
  if (g_hud_gl.prog) glDeleteProgram(g_hud_gl.prog);
  if (g_hud_gl.vao) glDeleteVertexArrays(1, &g_hud_gl.vao);
  if (g_hud_gl.vbo) glDeleteBuffers(1, &g_hud_gl.vbo);
  memset(&g_hud_gl, 0, sizeof(g_hud_gl));
}

typedef struct HudQuadBatch {
  float verts[kHdHudMaxQuads * 6 * 8];
  int count;
} HudQuadBatch;

static HudQuadBatch g_batch_bg;
static HudQuadBatch g_batch_status;
static HudQuadBatch g_batch_items;

static void PushQuad(HudQuadBatch *b, const HdHudRectF *ndc,
                     float u0, float v0, float u1, float v1,
                     const float rgba[4]) {
  if (b->count >= kHdHudMaxQuads)
    return;
  const float v[6][8] = {
    {ndc->x0, ndc->y0, u0, v0, rgba[0], rgba[1], rgba[2], rgba[3]},
    {ndc->x0, ndc->y1, u0, v1, rgba[0], rgba[1], rgba[2], rgba[3]},
    {ndc->x1, ndc->y0, u1, v0, rgba[0], rgba[1], rgba[2], rgba[3]},
    {ndc->x1, ndc->y0, u1, v0, rgba[0], rgba[1], rgba[2], rgba[3]},
    {ndc->x0, ndc->y1, u0, v1, rgba[0], rgba[1], rgba[2], rgba[3]},
    {ndc->x1, ndc->y1, u1, v1, rgba[0], rgba[1], rgba[2], rgba[3]},
  };
  memcpy(&b->verts[b->count * 6 * 8], v, sizeof(v));
  b->count++;
}

static void PushStatusRegion(float x0, float y0, float x1, float y1,
                             int col, int row, int w_cells, int h_cells,
                             int hud_shift, bool is_right, const float rgba[4]) {
  const float aw = (float)(kHdStatusAtlasCols * kHdStatusAtlasCell);
  const float ah = (float)(kHdStatusAtlasRows * kHdStatusAtlasCell);
  const float hu = 0.5f / aw;
  const float hv = 0.5f / ah;
  float u0 = (float)(col * kHdStatusAtlasCell) / aw + hu;
  float u1 = (float)((col + w_cells) * kHdStatusAtlasCell) / aw - hu;
  float v0 = (float)(row * kHdStatusAtlasCell) / ah + hv;
  float v1 = (float)((row + h_cells) * kHdStatusAtlasCell) / ah - hv;
  HdHudRectF ndc = HdHud_ProjectHudRectToNdc(
      x0, y0, x1, y1, g_hud.frame.snes_w, g_hud.frame.snes_h, hud_shift, is_right);
  PushQuad(&g_batch_status, &ndc, u0, v0, u1, v1, rgba);
}

static void PushStatusCell(float x0, float y0, float x1, float y1,
                           int cell, int hud_shift, bool is_right,
                           const float rgba[4]) {
  PushStatusRegion(x0, y0, x1, y1,
                   cell % kHdStatusAtlasCols, cell / kHdStatusAtlasCols,
                   1, 1, hud_shift, is_right, rgba);
}

static void PushItemsCell(float x0, float y0, float x1, float y1,
                          int cell, int hud_shift, bool is_right,
                          const float rgba[4]) {
  const float aw = (float)(kHdItemsAtlasCols * kHdItemsAtlasCell);
  const float ah = (float)(kHdItemsAtlasRows * kHdItemsAtlasCell);
  const float hu = 0.5f / aw;
  const float hv = 0.5f / ah;
  int col = cell % kHdItemsAtlasCols;
  int row = cell / kHdItemsAtlasCols;
  float u0 = (float)(col * kHdItemsAtlasCell) / aw + hu;
  float u1 = (float)((col + 1) * kHdItemsAtlasCell) / aw - hu;
  float v0 = (float)(row * kHdItemsAtlasCell) / ah + hv;
  float v1 = (float)((row + 1) * kHdItemsAtlasCell) / ah - hv;
  HdHudRectF ndc = HdHud_ProjectHudRectToNdc(
      x0, y0, x1, y1, g_hud.frame.snes_w, g_hud.frame.snes_h, hud_shift, is_right);
  PushQuad(&g_batch_items, &ndc, u0, v0, u1, v1, rgba);
}

static void PushIconRef(float x0, float y0, float x1, float y1,
                        HdHudIconRef ref, int hud_shift, bool is_right,
                        const float rgba[4]) {
  if (ref.atlas == kHdAtlas_Items && ref.cell >= 0) {
    PushItemsCell(x0, y0, x1, y1, ref.cell, hud_shift, is_right, rgba);
  } else if (ref.atlas == kHdAtlas_Status && ref.cell >= 0) {
    PushStatusCell(x0, y0, x1, y1, ref.cell, hud_shift, is_right, rgba);
  }
}

static void PushSolidRect(float x0, float y0, float x1, float y1,
                          const float rgba[4]) {
  HdHudRectF ndc = HdHud_ProjectHudRectToNdc(
      x0, y0, x1, y1, g_hud.frame.snes_w, g_hud.frame.snes_h, 0, false);
  PushQuad(&g_batch_bg, &ndc, 0.0f, 0.0f, 1.0f, 1.0f, rgba);
}

static void BuildGameplayHudQuads(void) {
  static const float kWhite[4] = {1.0f, 1.0f, 1.0f, 1.0f};
  static const float kGold[4]  = {1.0f, 0.90f, 0.36f, 1.0f};
  const HdHudFrameState *f = &g_hud.frame;
  const int shift = (int)f->hud_shift;

  // --- LEFT HUD BLOCK (x < 152, shifted left by hud_shift) ---

  // 1. Magic Meter (tx=2..4, ty=2..7 -> x=16..34, y=16..62)
  const float mx0 = 18.0f, mx1 = 34.0f;
  PushStatusCell(mx0, 16.0f, mx1, 24.0f,
                 f->magic_half ? kCell_MagicHalfCap : kCell_MagicCap,
                 shift, false, kWhite);
  PushStatusCell(mx0, 24.0f, mx1, 54.0f, kCell_MagicBody, shift, false, kWhite);
  PushStatusCell(mx0, 54.0f, mx1, 62.0f, kCell_MagicBot, shift, false, kWhite);
  if (f->magic_power > 0) {
    float frac = (float)f->magic_power / 128.0f;
    if (frac > 1.0f) frac = 1.0f;
    float fill_h = 30.0f * frac;
    PushStatusCell(mx0, 54.0f - fill_h, mx1, 54.0f, kCell_MagicFill, shift, false, kWhite);
  }

  // 2. Equipped Item Box Frame (tx=4..7, ty=2..5 -> x=36..62, y=18..44)
  PushStatusRegion(36.0f, 18.0f, 62.0f, 44.0f, 0, 4, 2, 2, shift, false, kWhite);
  if (f->cur_item >= 1 && f->cur_item <= 20) {
    uint8_t item_val = f->items[f->cur_item - 1];
    uint8_t bottle_val = (f->bottle_idx >= 1 && f->bottle_idx <= 4)
                             ? f->bottles[f->bottle_idx - 1]
                             : 0;
    HdHudIconRef eq = HdHud_MapInventoryItem(f->cur_item, item_val, bottle_val);
    PushIconRef(40.0f, 22.0f, 58.0f, 40.0f, eq, shift, false, kWhite);
  }

  // 3. Rupees, Bombs, Arrows, Keys
  bool four_digit_rupees = (f->rupees >= 1000);
  float base_x = four_digit_rupees ? 72.0f : 64.0f;

  // Rupee icon & digits
  float rup_icon_x = four_digit_rupees ? 76.0f : 71.0f;
  PushStatusCell(rup_icon_x, 15.0f, rup_icon_x + 10.0f, 25.0f, kCell_Rupee, shift, false, kWhite);
  const float *rup_col = (f->show_max_yellow && f->rupees >= f->max_rupees && f->max_rupees > 0)
                             ? kGold : kWhite;
  int r = f->rupees;
  if (four_digit_rupees) {
    PushStatusCell(64.0f, 24.5f, 72.0f, 32.5f, kCell_Digit0 + ((r / 1000) % 10), shift, false, rup_col);
  }
  PushStatusCell(base_x + 0.0f,  24.5f, base_x + 8.0f,  32.5f, kCell_Digit0 + ((r / 100) % 10), shift, false, rup_col);
  PushStatusCell(base_x + 8.0f,  24.5f, base_x + 16.0f, 32.5f, kCell_Digit0 + ((r / 10) % 10),  shift, false, rup_col);
  PushStatusCell(base_x + 16.0f, 24.5f, base_x + 24.0f, 32.5f, kCell_Digit0 + (r % 10),         shift, false, rup_col);

  // Bomb icon & 2 digits (tx=12..13 -> base_x + 32)
  float bx = base_x + 32.0f;
  PushStatusCell(bx + 3.0f, 15.0f, bx + 13.0f, 25.0f, kCell_Bomb, shift, false, kWhite);
  const float *bomb_col = (f->show_max_yellow && f->bombs >= f->max_bombs && f->max_bombs > 0)
                              ? kGold : kWhite;
  PushStatusCell(bx + 0.0f, 24.5f, bx + 8.0f,  32.5f, kCell_Digit0 + ((f->bombs / 10) % 10), shift, false, bomb_col);
  PushStatusCell(bx + 8.0f, 24.5f, bx + 16.0f, 32.5f, kCell_Digit0 + (f->bombs % 10),        shift, false, bomb_col);

  // Arrow icon & 2 digits (tx=15..16 -> base_x + 56)
  float ax = base_x + 56.0f;
  int arrow_cell = (f->items[0] >= 3) ? kCell_SilverArrow : kCell_Arrow;
  PushStatusCell(ax + 3.0f, 15.0f, ax + 13.0f, 25.0f, arrow_cell, shift, false, kWhite);
  const float *arrow_col = (f->show_max_yellow && f->arrows >= f->max_arrows && f->max_arrows > 0)
                               ? kGold : kWhite;
  PushStatusCell(ax + 0.0f, 24.5f, ax + 8.0f,  32.5f, kCell_Digit0 + ((f->arrows / 10) % 10), shift, false, arrow_col);
  PushStatusCell(ax + 8.0f, 24.5f, ax + 16.0f, 32.5f, kCell_Digit0 + (f->arrows % 10),        shift, false, arrow_col);

  // Small Key icon & 1 digit (only when in a dungeon: keys != 0xff)
  if (f->keys != 0xff) {
    float kx = base_x + 80.0f;
    PushStatusCell(kx - 1.0f, 15.0f, kx + 9.0f, 25.0f, kCell_Key, shift, false, kWhite);
    PushStatusCell(kx + 0.0f, 24.5f, kx + 8.0f, 32.5f, kCell_Digit0 + (f->keys % 10), shift, false, kWhite);
  }

  // --- RIGHT HUD BLOCK (x >= 152, shifted right by hud_shift) ---

  // 4. "— LIFE —" header (tx=22..27, ty=2 -> x=174..226, y=14.5..24.5)
  PushStatusRegion(174.0f, 14.5f, 226.0f, 24.5f, 0, 3, 4, 1, shift, true, kWhite);

  // 5. Hearts (tx=20..29, ty=3..4 -> x=160..240, y=24..40)
  HdHudHeartState hearts[20];
  int num_hearts = HdHud_ComputeHearts(f->health_capacity, f->health_current, hearts);
  for (int i = 0; i < num_hearts; i++) {
    int row = i / 10;
    int col = i % 10;
    float hx = 160.0f + (float)(col * 8);
    float hy = 24.5f + (float)(row * 8);
    int cell = (hearts[i] == kHdHeart_Full) ? kCell_HeartFull
             : (hearts[i] == kHdHeart_Half) ? kCell_HeartHalf
                                            : kCell_HeartEmpty;
    PushStatusCell(hx - 0.5f, hy - 0.5f, hx + 8.5f, hy + 8.5f, cell, shift, true, kWhite);
  }
}

static bool TileToInventoryScreenY(int ty, uint16_t bg3_vofs, float *out_y) {
  int sy = ((ty * 8) - (int)(bg3_vofs & 0xff)) & 0xff;
  if (sy >= 224)
    return false;
  *out_y = (float)sy;
  return true;
}

static void PushInventorySlotIcon(int tx, int ty, uint16_t bg3_vofs, HdHudIconRef ref) {
  static const float kWhite[4] = {1.0f, 1.0f, 1.0f, 1.0f};
  static const float kSlotBg[4] = {0.0f, 0.0f, 0.0f, 1.0f};
  if (ref.atlas == kHdAtlas_None || ref.cell < 0)
    return;
  float sy = 0.0f;
  if (!TileToInventoryScreenY(ty, bg3_vofs, &sy))
    return;
  float x0 = (float)(tx * 8);
  float y0 = sy;
  // Cleanly cover the underlying low-res 16x16 SNES icon pixels inside the box.
  PushSolidRect(x0, y0, x0 + 16.0f, y0 + 16.0f, kSlotBg);
  PushIconRef(x0 - 0.5f, y0 - 0.5f, x0 + 16.5f, y0 + 16.5f, ref, 0, false, kWhite);
}

static void BuildPauseInventoryQuads(void) {
  const HdHudFrameState *f = &g_hud.frame;
  const uint16_t vofs = f->bg3_vofs;

  // 1. 20 Y-Button Inventory Grid Slots (4 rows x 5 cols: tx=4,7,10,13,16; ty=7,10,13,16)
  for (int i = 0; i < 20; i++) {
    int col = i % 5;
    int row = i / 5;
    int tx = 4 + col * 3;
    int ty = 7 + row * 3;
    int item_id = (f->inv_order[i] != 0) ? (int)f->inv_order[i] : (i + 1);
    if (item_id < 1 || item_id > 20) continue;
    uint8_t item_val = f->items[item_id - 1];
    uint8_t bottle_val = (f->bottle_idx >= 1 && f->bottle_idx <= 4)
                             ? f->bottles[f->bottle_idx - 1]
                             : 0;
    HdHudIconRef ref = HdHud_MapInventoryItem(item_id, item_val, bottle_val);
    PushInventorySlotIcon(tx, ty, vofs, ref);
  }

  // 2. Selected Y-Button Preview Box (tx=25, ty=6)
  if (f->cur_item >= 1 && f->cur_item <= 20) {
    uint8_t item_val = f->items[f->cur_item - 1];
    uint8_t bottle_val = (f->bottle_idx >= 1 && f->bottle_idx <= 4)
                             ? f->bottles[f->bottle_idx - 1]
                             : 0;
    HdHudIconRef ref = HdHud_MapInventoryItem(f->cur_item, item_val, bottle_val);
    PushInventorySlotIcon(25, 6, vofs, ref);
  }

  // 3. Ability / Passive Items (Boots, Gloves, Flippers, Moon Pearl at ty=27)
  if (f->boots) {
    HdHudIconRef r = {kHdAtlas_Items, 28};
    PushInventorySlotIcon(4, 27, vofs, r);
  }
  if (f->gloves >= 1) {
    HdHudIconRef r = {kHdAtlas_Items, (f->gloves >= 2) ? 27 : 26};
    PushInventorySlotIcon(8, 27, vofs, r);
  }
  if (f->flippers) {
    HdHudIconRef r = {kHdAtlas_Items, 29};
    PushInventorySlotIcon(12, 27, vofs, r);
  }
  if (f->moon_pearl) {
    HdHudIconRef r = {kHdAtlas_Items, 30};
    PushInventorySlotIcon(16, 27, vofs, r);
  }

  // 4. Right side: either Bottle Submenu (ow_map_state == 10) or Progress + Equipment
  if (f->ow_map_state == 10) {
    for (int i = 0; i < 4; i++) {
      HdHudIconRef r = MapBottleVal(f->bottles[i]);
      PushInventorySlotIcon(25, 13 + i * 4, vofs, r);
    }
  } else if (f->ow_map_state <= 6 || f->ow_map_state == 12) {
    // Progress icons: Pendants (progress_ind < 3) or Crystals (>= 3)
    if (f->progress_ind < 3) {
      if (f->pendants & 1) {
        HdHudIconRef r = {kHdAtlas_Items, 31};  // Red Pendant
        PushInventorySlotIcon(25, 14, vofs, r);
      }
      if (f->pendants & 2) {
        HdHudIconRef r = {kHdAtlas_Items, 32};  // Blue Pendant
        PushInventorySlotIcon(23, 17, vofs, r);
      }
      if (f->pendants & 4) {
        HdHudIconRef r = {kHdAtlas_Items, 33};  // Green Pendant
        PushInventorySlotIcon(27, 17, vofs, r);
      }
    } else {
      static const int kCrysPos[7][2] = {
        {24, 14}, {26, 14}, {23, 16}, {25, 16}, {27, 16}, {24, 18}, {26, 18},
      };
      static const float kWhite[4] = {1.0f, 1.0f, 1.0f, 1.0f};
      static const float kSlotBg[4] = {0.0f, 0.0f, 0.0f, 1.0f};
      for (int i = 0; i < 7; i++) {
        if (f->crystals & (1 << i)) {
          float sy = 0.0f;
          if (TileToInventoryScreenY(kCrysPos[i][1], vofs, &sy)) {
            float cx0 = (float)(kCrysPos[i][0] * 8);
            PushSolidRect(cx0, sy, cx0 + 16.0f, sy + 8.0f, kSlotBg);
            PushStatusCell(cx0 + 2.0f, sy - 2.0f, cx0 + 14.0f, sy + 10.0f,
                           kCell_Crystal, 0, false, kWhite);
          }
        }
      }
    }

    // Equipment Box: Sword (22,23), Shield (25,23), Armor/Tunic (28,23)
    if (f->sword != 0xff && f->sword != 0) {
      PushInventorySlotIcon(22, 23, vofs, HdHud_MapSword(f->sword));
    }
    if (f->shield != 0) {
      PushInventorySlotIcon(25, 23, vofs, HdHud_MapShield(f->shield));
    }
    PushInventorySlotIcon(28, 23, vofs, HdHud_MapArmor(f->armor));
  }
}

static void BuildMapMarkerQuads(void) {
  static const float kWhite[4] = {1.0f, 1.0f, 1.0f, 1.0f};
  for (int i = 0; i < g_hud.marker_count; i++) {
    const HdMapMarker *m = &g_hud.markers[i];
    int cell = kCell_MapLink;
    switch (m->kind) {
      case kHdMapMarker_Link:   cell = kCell_MapLink;   break;
      case kHdMapMarker_Boss:   cell = kCell_MapBoss;   break;
      case kHdMapMarker_Beacon: cell = kCell_MapBeacon; break;
      case kHdMapMarker_Target: cell = kCell_MapTarget; break;
    }
    PushStatusCell(m->x, m->y, m->x + m->size, m->y + m->size, cell, 0, false, kWhite);
  }
}

static void FlushBatch(const HudQuadBatch *b, GLuint tex) {
  if (b->count <= 0)
    return;
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, tex);
  glUniform1i(g_hud_gl.u_tex, 0);
  glBufferSubData(GL_ARRAY_BUFFER, 0,
                  (GLsizeiptr)(b->count * 6 * 8 * sizeof(float)), b->verts);
  glDrawArrays(GL_TRIANGLES, 0, b->count * 6);
}

// Black ring with a soft inner edge over the steps of the window. It comes last,
// because the circle hides the HUD as well.
static void DrawSpotlight(void) {
  enum { kPerBatch = 60, kBatches = 3 };
  static const float kStep = 6.2831853f / (kPerBatch * kBatches);
  const float r[3] = {g_spot.radius - 0.75f > 0.0f ? g_spot.radius - 0.75f : 0.0f, g_spot.radius, 1000.0f};
  const float alpha[3] = {0.0f, 1.0f, 1.0f};
  for (int b = 0; b < kBatches; b++) {
    g_batch_bg.count = 0;
    for (int i = 0; i < kPerBatch; i++) {
      float dir[2][2];
      for (int e = 0; e < 2; e++) {
        const float angle = (float)(b * kPerBatch + i + e) * kStep;
        dir[e][0] = cosf(angle);
        dir[e][1] = sinf(angle);
      }
      for (int ring = 0; ring < 2; ring++) {
        static const uint8_t kCorner[6][2] = {{0, 0}, {0, 1}, {1, 0}, {1, 0}, {0, 1}, {1, 1}};
        float *v = &g_batch_bg.verts[g_batch_bg.count++ * 6 * 8];
        for (int k = 0; k < 6; k++, v += 8) {
          const int e = kCorner[k][0], q = ring + kCorner[k][1];
          const float x = g_spot.cx + dir[e][0] * r[q], y = g_spot.cy + dir[e][1] * r[q];
          const HdHudRectF p = HdHud_ProjectHudRectToNdc(x, y, x, y, g_hud.frame.snes_w, g_hud.frame.snes_h, 0, false);
          const float vert[8] = {p.x0, p.y0, 0.5f, 0.5f, 0.0f, 0.0f, 0.0f, alpha[q]};
          memcpy(v, vert, sizeof(vert));
        }
      }
    }
    FlushBatch(&g_batch_bg, g_hud_gl.white_tex);
  }
}

void HdHud_GlRender(int drawable_w, int drawable_h,
                    int vp_x, int vp_y, int vp_w, int vp_h) {
  (void)drawable_w;
  (void)drawable_h;
  if (!IsHdHudReadyAndVisible() || vp_w <= 0 || vp_h <= 0)
    return;

  g_batch_bg.count = 0;
  g_batch_status.count = 0;
  g_batch_items.count = 0;

  if (IsGameplayHudDrawable()) {
    BuildGameplayHudQuads();
  } else if (IsPauseInventoryDrawable()) {
    BuildPauseInventoryQuads();
  }

  if (g_hud.marker_count > 0) {
    BuildMapMarkerQuads();
  }

  if (g_batch_bg.count == 0 && g_batch_status.count == 0 && g_batch_items.count == 0 &&
      !g_spot.active)
    return;

  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glViewport(vp_x, vp_y, vp_w, vp_h);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glDisable(GL_DEPTH_TEST);
  glDisable(GL_SCISSOR_TEST);

  glUseProgram(g_hud_gl.prog);
  glUniform1f(g_hud_gl.u_brightness, g_hud.brightness);
  glBindVertexArray(g_hud_gl.vao);
  glBindBuffer(GL_ARRAY_BUFFER, g_hud_gl.vbo);

  FlushBatch(&g_batch_bg, g_hud_gl.white_tex);
  FlushBatch(&g_batch_status, g_hud_gl.status_tex);
  FlushBatch(&g_batch_items, g_hud_gl.items_tex);
  if (g_spot.active) DrawSpotlight();

  glBindVertexArray(0);
  glDisable(GL_BLEND);
}

#endif  // HD_HUD_NO_GL
