// Sprites in 4x HD, see hd_sprite_layer.h.
//
// snes/ppu.c reports every tile row of a sprite in OAM order. For each SNES
// pixel up to six sprites are kept, front to back, with the texel block they
// show and whether the background hides them. The shader colours the palette
// indices, filters them, applies the colour math and composes the sprites with
// their soft coverage. It only blends over the picture, so everything that a
// soft outline leaves open is the picture without the sprite.

#include "hd_sprite_layer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "hd_tile_layer.h"

#ifndef HD_SPRITE_NO_GL
#include "third_party/gl_core/gl_core_3_1.h"
#ifdef __ANDROID__
#include <android/log.h>
#define HD_SPR_LOGI(...) __android_log_print(ANDROID_LOG_INFO, "moonpearl", __VA_ARGS__)
#define HD_SPR_LOGW(...) __android_log_print(ANDROID_LOG_WARN, "moonpearl", __VA_ARGS__)
#else
#define HD_SPR_LOGI(...) (fprintf(stderr, __VA_ARGS__), fputc('\n', stderr))
#define HD_SPR_LOGW(...) (fprintf(stderr, __VA_ARGS__), fputc('\n', stderr))
#endif
#endif

enum { kBlocks = kHdSpriteLayers + 1 };  // colour math, then the layers

static bool g_enabled = true;
static bool g_active;
static HdShapeStore *g_store;
static const HdShapeOps *g_ops;
static float g_brightness = 1.0f;

// The turning crystals and triangles: 64 tiles that no library can know.
static struct {
  bool shown;
  uint16_t vram[kHdSpriteCalcBytes / 2];
  uint64_t any[kHdSpriteCalcCells], solid[kHdSpriteCalcCells];
} g_calc;
// The last row: the grass in the colours of the drawn ground.
enum { kGrassRow = 8, kGrassPalette = 1, kGrassTile = 0xc8, kGrassTiles = 3 };
static uint8_t g_palette[(kHdSpritePaletteColors + 16) * 4];
static bool g_has_grass;
static bool g_palette_dirty;

static bool g_line_used;
static uint8_t g_line_count[kHdSpriteLineBufSize];
static uint8_t g_line_closed[kHdSpriteLineBufSize];
static uint8_t g_line_shown[kHdSpriteLineBufSize];
static uint32_t g_line_layer[kHdSpriteLineBufSize][kHdSpriteLayers];
static uint16_t g_line_z[kHdSpriteLineBufSize][kHdSpriteLayers];
static uint32_t g_line_math[kHdSpriteLineBufSize];

// kBlocks pictures below each other: g_buf[(block * h + y) * w + x].
static uint32_t *g_buf;
static int g_w, g_h;
static int g_first_line, g_last_line;  // with sprites; empty if first > last
static int g_layers;                   // used in this frame
static bool g_has_math;
static bool g_dirty;
static bool g_composited_post_xbr;

void HdSprite_SetEnabled(bool enabled) {
  g_enabled = enabled;
  if (!enabled) g_active = false;
}

bool HdSprite_IsEnabled(void) {
  return g_enabled;
}

static uint64_t SpriteKey(const uint8_t indices[64], uint8_t *out_flags) {
  (void)out_flags;  // sprites are drawn per orientation, mirrored tiles are not shared
  return HdShape_Hash(indices);
}

void HdSprite_Init(const char *path, const HdShapeOps *ops) {
  HdSprite_Destroy();
  if (path && path[0]) g_store = HdShapeStore_Create(path, kHdSpriteCells - kHdSpriteCalcCells, SpriteKey, ops);
  g_ops = ops;
  g_calc.shown = false;
  g_palette_dirty = true;
}

void HdSprite_Destroy(void) {
  HdShapeStore_Destroy(g_store);
  g_store = NULL;
  g_active = false;
  free(g_buf);
  g_buf = NULL;
  g_w = g_h = 0;
  g_first_line = 0;
  g_last_line = -1;
  g_layers = 0;
  g_has_math = false;
  g_dirty = false;
  g_line_used = true;  // clear the line buffers before their next use
}

static bool PrepareBuffer(int w, int h) {
  if (g_buf && w == g_w && h == g_h) {
    if (g_first_line <= g_last_line) {
      for (int b = 0; b < kBlocks; b++)
        memset(g_buf + (size_t)(b * h + g_first_line) * (size_t)w, 0,
               (size_t)(g_last_line - g_first_line + 1) * (size_t)w * 4);
    }
  } else {
    free(g_buf);
    g_buf = (uint32_t *)calloc((size_t)w * (size_t)h * kBlocks, 4);
    g_w = g_buf ? w : 0;
    g_h = g_buf ? h : 0;
  }
  g_first_line = h;
  g_last_line = -1;
  g_layers = 0;
  g_has_math = false;
  g_dirty = true;
  return g_buf != NULL;
}

// Tile of the calculated picture: rows 0-3 are on the left half of the page,
// rows 4-7 on the right.
static int CalcTile(int tx, int ty) {
  return (ty & 3) * 16 + (ty >= 4 ? 8 : 0) + tx;
}

// Smooths the picture as a whole: every pixel spreads its colour, the two
// strongest colours of a texel are mixed. No shape changes.
static void SmoothCalc(void) {
  enum { kSize = 64, kPad = 2, kWide = kSize + 2 * kPad, kReach = 5 };
  uint8_t pic[kWide * kWide];
  memset(pic, 0, sizeof(pic));
  for (int t = 0; t < 64; t++) {
    uint8_t px[64];
    HdShape_UnpackTile(g_calc.vram + CalcTile(t & 7, t >> 3) * 16, px);
    for (int y = 0; y < 8; y++) memcpy(pic + ((t >> 3) * 8 + y + kPad) * kWide + (t & 7) * 8 + kPad, px + y * 8, 8);
  }
  // Gauss with a sigma of 0.8 pixels for the four texels of a pixel.
  static const float kWeight[4][kReach] = {
    {0.0657f, 0.3414f, 0.3995f, 0.1702f, 0.0232f}, {0.0350f, 0.2550f, 0.4500f, 0.2210f, 0.0390f},
    {0.0390f, 0.2210f, 0.4500f, 0.2550f, 0.0350f}, {0.0232f, 0.1702f, 0.3995f, 0.3414f, 0.0657f},
  };
  for (int t = 0; t < 64; t++) {
    uint8_t rgba[kHdShapeBytes];
    const int slot = CalcTile(t & 7, t >> 3);
    for (int y = 0; y < kHdShapeSize; y++) {
      for (int x = 0; x < kHdShapeSize; x++) {
        const uint8_t *p = pic + ((t >> 3) * 8 + (y >> 2)) * kWide + (t & 7) * 8 + (x >> 2);
        uint8_t *o = rgba + (y * kHdShapeSize + x) * 4;
        float w[16] = {0};
        for (int j = 0; j < kReach; j++)
          for (int i = 0; i < kReach; i++) w[p[j * kWide + i]] += kWeight[y & 3][j] * kWeight[x & 3][i];
        int a = 0, b = 0;
        float full = 0;
        for (int c = 1; c < 16; c++) {
          full += w[c];
          if (w[c] <= 0) continue;
          if (!a || w[c] > w[a]) { b = a; a = c; } else if (!b || w[c] > w[b]) b = c;
        }
        float cover = 0.5f + (full - w[0]) * 2.0f;
        cover = cover < 0 ? 0 : cover > 1 ? 1 : cover;
        if (!a || cover < 0.016f) {
          memset(o, 0, 4);
          continue;
        }
        if (!b) b = a;
        const float mix = a == b ? 0 : 0.5f - (w[a] - w[b]) * 2.5f;
        o[0] = (uint8_t)(a | b << 4);
        o[1] = mix > 0 ? (uint8_t)(mix * 255.0f) : 0;
        o[2] = 128;
        o[3] = (uint8_t)(cover * 255.0f);
      }
    }
    const int cell = kHdSpriteCells - kHdSpriteCalcCells + slot;
    HdShape_CoverageMasks(rgba, &g_calc.any[slot], &g_calc.solid[slot]);
    g_ops->upload(cell % kHdShapeCols * kHdShapeSize, cell / kHdShapeCols * kHdShapeSize, rgba);
  }
}

static void SyncCalc(const HdSpriteFrameState *st) {
  const uint16_t *vram = st->vram + kHdSpriteCalcAdr;
  if (g_calc.shown && memcmp(vram, g_calc.vram, kHdSpriteCalcBytes) == 0) return;
  g_calc.shown = false;
  if (!st->calc || st->tile_adr1 != 0x4000 || memcmp(vram, st->calc, kHdSpriteCalcBytes) != 0) return;
  bool empty = true;
  for (int i = 0; i < kHdSpriteCalcBytes && empty; i++) empty = !st->calc[i];
  if (empty) return;
  memcpy(g_calc.vram, vram, kHdSpriteCalcBytes);
  SmoothCalc();
  g_calc.shown = true;
}

void HdSprite_GrassPalette(const uint8_t from[64], const uint8_t tone[3], uint8_t out[64]) {
  // White, dark blade, light blade and outline of the game, in shares of the ground.
  static const struct { uint8_t color; float share; } kShares[] = {{1, 1.45f}, {3, 0.80f}, {4, 1.22f}, {5, 0.50f}};
  memcpy(out, from, 64);
  for (size_t i = 0; i < sizeof(kShares) / sizeof(kShares[0]); i++)
    for (int c = 0; c < 3; c++) {
      const float v = tone[c] * kShares[i].share + 0.5f;
      out[kShares[i].color * 4 + c] = (uint8_t)(v > 255.0f ? 255.0f : v);
    }
}

void HdSprite_SyncFrame(const HdSpriteFrameState *st) {
  g_active = false;
  if (!g_enabled || !g_store || !st) return;
  // The first visible picture waits for the library instead of showing stock figures.
  static bool waited;
  const bool first = !waited && !(st->inidisp & 0x80) && (st->inidisp & 15);
  for (int i = 0; first && i < 1000 && !HdShapeStore_Step(g_store) && !HdShapeStore_Failed(g_store); i++) {
    const struct timespec pause = {0, 1000000};
    nanosleep(&pause, NULL);
  }
  if (first) waited = true;
  if (!HdShapeStore_Step(g_store)) return;
  if (!st->vram || !st->cgram || st->tile_adr1 > 0x6000 || st->tile_adr2 != st->tile_adr1 + 0x1000) return;
  // Also while the screen is dark: new graphics are ready before they show up.
  const bool dark = (st->inidisp & 0x80) || !(st->inidisp & 15);
  HdShapeStore_Sync(g_store, st->vram + st->tile_adr1, st->vram + st->tile_adr2, NULL, dark || first);
  SyncCalc(st);
  if (!st->drawable || (st->inidisp & 0x80) || !(st->inidisp & 15) || st->snes_w <= 0 || st->snes_h <= 0 ||
      st->snes_w > kHdSpriteLineBufSize) return;
  uint8_t palette[sizeof(g_palette)];
  uint8_t cgram_rgba[kHdRoomPaletteColors * 4];
  HdRoom_PaletteRgba(st->cgram + 128, cgram_rgba);
  memcpy(palette, cgram_rgba, sizeof(cgram_rgba));
  uint8_t tone[3] = {0};
  g_has_grass = HdTile_GroundTone(tone);
  HdSprite_GrassPalette(palette + kGrassPalette * 64, tone, palette + kGrassRow * 64);
  if (memcmp(palette, g_palette, sizeof(palette)) != 0) {
    memcpy(g_palette, palette, sizeof(palette));
    g_palette_dirty = true;
  }
  g_brightness = (float)(st->inidisp & 15) / 15.0f;
  g_active = PrepareBuffer(st->snes_w, st->snes_h);
}

bool HdSprite_IsActive(void) {
  return g_active;
}

void HdSprite_BeginLine(void) {
  if (!g_line_used) return;
  memset(g_line_count, 0, sizeof(g_line_count));
  memset(g_line_closed, 0, sizeof(g_line_closed));
  memset(g_line_shown, 0, sizeof(g_line_shown));
  memset(g_line_math, 0, sizeof(g_line_math));
  g_line_used = false;
}

bool HdSprite_AddSliver(int x, int tile, int row, int px_left, int px_right,
                        bool hflip, bool vflip, uint8_t palette, uint16_t z) {
  // The last row of a tall sprite can run past the second page.
  if (!g_active || (unsigned)tile >= kHdShapeTiles) return false;
  const int calc = tile - (kHdSpriteCalcAdr - 0x4000) / 16;
  const bool is_calc = g_calc.shown && calc >= 0 && calc < kHdSpriteCalcCells;
  const int cell = is_calc ? kHdSpriteCells - kHdSpriteCalcCells + calc + 1 : HdShapeStore_Cell(g_store, tile);
  if (!cell) return false;
  row &= 7;
  const unsigned any = (unsigned)((is_calc ? g_calc.any[calc] : HdShapeStore_AnyMask(g_store, cell)) >> (row * 8)) & 255;
  const unsigned solid = (unsigned)((is_calc ? g_calc.solid[calc] : HdShapeStore_SolidMask(g_store, cell)) >> (row * 8)) & 255;
  const uint32_t base = (uint32_t)kHdSpriteLayer_Set | (uint32_t)(cell - 1) | (uint32_t)row << 13 |
                        (uint32_t)(palette & 7) << 16 | (hflip ? (uint32_t)kHdSpriteLayer_HFlip : 0u) |
                        (vflip ? (uint32_t)kHdSpriteLayer_VFlip : 0u) |
                        (g_has_grass && palette == kGrassPalette && tile >= kGrassTile && tile < kGrassTile + kGrassTiles
                             ? (uint32_t)kHdSpriteLayer_Grass : 0u);
  for (int px = px_left; px < px_right; px++) {
    const int tx = hflip ? 7 - px : px, bx = x + px;
    if (!(any >> tx & 1) || (unsigned)bx >= kHdSpriteLineBufSize || g_line_closed[bx]) continue;
    const bool covers = solid >> tx & 1;
    int n = g_line_count[bx];
    // The game stacks some sprites exactly on top of themselves.
    if (n && g_line_layer[bx][n - 1] == (base | (uint32_t)tx << 10)) continue;
    if (n == kHdSpriteLayers) {
      // Too many outlines: the first sprite that covers the pixel is worth more than the last of them.
      if (!covers) continue;
      n--;
    }
    g_line_count[bx] = (uint8_t)(n + 1);
    g_line_layer[bx][n] = base | (uint32_t)tx << 10;
    g_line_z[bx][n] = z;
    g_line_closed[bx] = covers;
    g_line_used = true;
  }
  return true;
}

bool HdSprite_CloseLinePixel(int x) {
  if ((unsigned)x >= kHdSpriteLineBufSize || g_line_closed[x]) return false;
  g_line_closed[x] = 1;
  g_line_used = true;
  return true;
}

bool HdSprite_LineHasPixel(int x) {
  return (unsigned)x < kHdSpriteLineBufSize && g_line_shown[x];
}

void HdSprite_ShowSpan(int from, int to, const uint16_t *bg) {
  if (from < 0) from = 0;
  if (to > kHdSpriteLineBufSize) to = kHdSpriteLineBufSize;
  for (int x = from; x < to; x++) {
    int last = 0;
    // A sprite without HD that is still in the line comes after all of these. It
    // is visible, so sprites of the same or a higher priority are as well.
    const int layer = bg[x] >> 8 & 15;
    const uint16_t z = layer == 4 || layer == 6 ? bg[x] & 0xf000 : bg[x];
    for (int i = 0; i < g_line_count[x]; i++) {
      if (g_line_z[x][i] >= z) last = i + 1;
      else g_line_layer[x][i] |= (uint32_t)kHdSpriteLayer_Hidden;
    }
    g_line_count[x] = (uint8_t)last;
    g_line_shown[x] = last != 0;
  }
}

static inline uint32_t Expand5To8(uint32_t c) {
  c &= 31;
  return c << 3 | c >> 2;
}

uint32_t HdSprite_PackMath(const HdSpriteMathPixel *m) {
  uint32_t flags = m->clip ? kHdSpriteMath_Clip : 0u, operand = 0;
  // Where the subscreen is empty, only the outline of a shape can reach in.
  const uint32_t over = (uint32_t)(kHdTileFlag_Shape | kHdTileFlag_Overhang) << 24;
  const bool overhang = (m->sub_prov & over) == over;
  const bool sub_shape = ((m->sub_prov >> 24) & kHdTileFlag_Shape) && m->sub_hit != overhang && !(overhang && m->half);
  if (m->math && (m->half || m->operand || sub_shape || (m->sub_hit && m->sub_prov))) {
    flags |= kHdSpriteMath_On | (m->subtract ? kHdSpriteMath_Subtract : 0u) |
             (m->half ? kHdSpriteMath_Half : 0u);
    operand = Expand5To8(m->operand) | Expand5To8(m->operand >> 5) << 8 | Expand5To8(m->operand >> 10) << 16;
    if (m->sub_hit && m->sub_is_sprite) {
      flags |= kHdSpriteMath_Self;
    } else if (m->sub_hit && m->sub_is_picture && !m->subtract) {
      flags |= kHdSpriteMath_Picture;
    } else if (sub_shape) {
      flags |= kHdSpriteMath_Shape;
      operand = HdTile_PackShapeOperand(m->sub_prov, false, false) & 0xffffffu;
    }
  }
  return operand | flags << 24;
}

void HdSprite_SetLineMath(int x, const HdSpriteMathPixel *m) {
  if ((unsigned)x < kHdSpriteLineBufSize) g_line_math[x] = HdSprite_PackMath(m);
}

void HdSprite_CommitLine(int line, int snes_w, int buf_base) {
  if (!g_active || !g_line_used || line < 0 || line >= g_h || buf_base < 0) return;
  if (snes_w > g_w) snes_w = g_w;
  if (buf_base + snes_w > kHdSpriteLineBufSize) snes_w = kHdSpriteLineBufSize - buf_base;
  bool any = false;
  for (int x = 0; x < snes_w; x++) {
    const int bx = buf_base + x;
    if (!g_line_shown[bx]) continue;
    any = true;
    const int n = g_line_count[bx];
    if (n > g_layers) g_layers = n;
    for (int i = 0; i < n; i++)
      g_buf[(size_t)((i + 1) * g_h + line) * (size_t)g_w + (size_t)x] = g_line_layer[bx][i];
    if (g_line_math[bx]) {
      g_buf[(size_t)line * (size_t)g_w + (size_t)x] = g_line_math[bx];
      g_has_math = true;
    }
  }
  if (!any) return;
  if (line < g_first_line) g_first_line = line;
  if (line > g_last_line) g_last_line = line;
}

uint32_t HdSprite_GetPixel(int layer, int x, int y) {
  if (!g_buf || layer < -1 || layer >= kHdSpriteLayers || x < 0 || x >= g_w || y < 0 || y >= g_h) return 0;
  return g_buf[(size_t)((layer + 1) * g_h + y) * (size_t)g_w + (size_t)x];
}

void HdSprite_ResetFrameComposite(void) {
  g_composited_post_xbr = false;
}

bool HdSprite_DidCompositePostXbr(void) {
  return g_composited_post_xbr;
}

// ---------------------------------------------------------------------------
// OpenGL ES 3.0 compositor
// ---------------------------------------------------------------------------

#ifndef HD_SPRITE_NO_GL

typedef struct HdSpriteGl {
  GLuint prog;
  GLuint vao;
  GLuint vbo;
  GLuint cell_tex;
  GLuint palette_tex;
  GLuint layer_tex;
  int layer_w;
  int layer_h;
  GLint u_flip_y;
  GLint u_rows;
  GLint u_snes_size;
  GLint u_layers;
  GLint u_has_math;
  GLint u_math_backdrop;
  GLint u_brightness;
} HdSpriteGl;

static HdSpriteGl g_gl;

static const char kSpriteVsEs[] =
    "#version 300 es\n"
    "layout(location = 0) in vec2 aUv;\n"
    "uniform float uFlipY;\n"
    "uniform vec2 uRows;\n"  // first and last edge of the lines with sprites
    "out vec2 vUv;\n"
    "void main() {\n"
    "  vUv = vec2(aUv.x, mix(uRows.x, uRows.y, aUv.y));\n"
    "  float y = vUv.y * 2.0 - 1.0;\n"
    "  gl_Position = vec4(vUv.x * 2.0 - 1.0, uFlipY > 0.5 ? y : -y, 0.0, 1.0);\n"
    "}\n";

static const char kSpriteFsEs[] =
    "#version 300 es\n"
    "precision highp float;\n"
    "precision highp int;\n"
    "in vec2 vUv;\n"
    "uniform highp sampler2D uLayerTex;\n"
    "uniform highp sampler2D uCellTex;\n"
    "uniform highp sampler2D uPaletteTex;\n"
    "uniform highp sampler2D uRoomTex;\n"
    "uniform highp sampler2D uRoomPaletteTex;\n"
    "uniform ivec2 uSnesSize;\n"
    "uniform int uLayers;\n"
    "uniform int uHasMath;\n"
    "uniform float uBrightness;\n"
    "uniform vec3 uMathBackdrop;\n"
    "out vec4 FragColor;\n"
    "ivec4 toBytes(vec4 v) {\n"
    "  return ivec4(floor(v * 255.0 + 0.5));\n"
    "}\n"
    "// Colour of one texel, multiplied by its coverage.\n"
    "vec4 texel(highp sampler2D cells, highp sampler2D colors, ivec2 origin, int pal, ivec2 t) {\n"
    "  vec4 s = texelFetch(cells, origin + clamp(t, ivec2(0), ivec2(31)), 0);\n"
    "  if (s.a <= 0.0) return vec4(0.0);\n"
    "  int ab = int(floor(s.r * 255.0 + 0.5));\n"
    "  vec3 a = texelFetch(colors, ivec2(ab & 15, pal), 0).rgb;\n"
    "  vec3 b = texelFetch(colors, ivec2(ab >> 4, pal), 0).rgb;\n"
    "  return vec4(min(mix(a, b, s.g) * (s.b * (255.0 / 128.0)), vec3(1.0)) * s.a, s.a);\n"
    "}\n"
    "// The cells hold palette indices, so they are filtered here, after colouring.\n"
    "// Samples stop at the edge texels of a tile: the neighbour of the same figure\n"
    "// starts with its own edge texels, so a full edge stays full.\n"
    "vec4 cellColor(highp sampler2D cells, highp sampler2D colors, int cell, int pal, vec2 q) {\n"
    "  ivec2 origin = ivec2(cell & 31, cell >> 5) * 32;\n"
    "  q -= 0.5;\n"
    "  vec2 f = fract(q);\n"
    "  ivec2 t = ivec2(floor(q));\n"
    "  return mix(mix(texel(cells, colors, origin, pal, t), texel(cells, colors, origin, pal, t + ivec2(1, 0)), f.x),\n"
    "             mix(texel(cells, colors, origin, pal, t + ivec2(0, 1)), texel(cells, colors, origin, pal, t + ivec2(1, 1)), f.x), f.y);\n"
    "}\n"
    "vec2 tilePos(ivec2 local, bvec2 flip, vec2 sub) {\n"
    "  return (vec2(local) + mix(sub, 1.0 - sub, vec2(flip))) * 4.0;\n"
    "}\n"
    "void main() {\n"
    "  vec2 pos = clamp(vUv, 0.0, 0.999999) * vec2(uSnesSize);\n"
    "  ivec2 p = ivec2(floor(pos));\n"
    "  if (toBytes(texelFetch(uLayerTex, ivec2(p.x, p.y + uSnesSize.y), 0)).a == 0) discard;\n"
    "  vec2 sub = fract(pos);\n"
    "  vec4 mathTexel = uHasMath != 0 ? texelFetch(uLayerTex, p, 0) : vec4(0.0);\n"
    "  ivec4 m = toBytes(mathTexel);\n"
    "  vec3 operand = mathTexel.rgb;\n"
    "  if ((m.a & 4) != 0) {\n"
    "    // Same packing as the math operand of the tile layer, but the tile flips whole.\n"
    "    vec2 q = (vec2(float(m.g & 7), float((m.g >> 4) & 7)) + sub) * 4.0;\n"
    "    if ((m.g & 8) != 0) q.x = 32.0 - q.x;\n"
    "    if ((m.g & 128) != 0) q.y = 32.0 - q.y;\n"
    "    vec4 room = cellColor(uRoomTex, uRoomPaletteTex, m.r + (m.b & 15) * 256 - 1, (m.b >> 4) & 15, q);\n"
    "    operand = (m.a & 2) != 0 ? room.rgb / max(room.a, 0.01) : room.rgb + uMathBackdrop * (1.0 - room.a);\n"
    "  }\n"
    "  vec3 rgb = vec3(0.0);\n"
    "  float open = 1.0;\n"     // not covered by the sprites so far
    "  float picture = 0.0;\n"  // share of the picture inside the covered part
    "  for (int i = 1; i <= uLayers; i++) {\n"
    "    ivec4 l = toBytes(texelFetch(uLayerTex, ivec2(p.x, p.y + i * uSnesSize.y), 0));\n"
    "    if (l.a == 0) break;\n"
    "    // Grass belongs to the ground: its colours, and dark in the rain like it.\n"
    "    int pal = (l.b & 64) != 0 ? 8 : l.b & 7;\n"
    "    vec2 q = tilePos(ivec2((l.g >> 2) & 7, l.g >> 5), bvec2((l.b & 8) != 0, (l.b & 16) != 0), sub);\n"
    "    vec4 c = cellColor(uCellTex, uPaletteTex, l.r + (l.g & 3) * 256, pal, q);\n"
    "    // Its lower edge runs out in tufts instead of a straight line.\n"
    "    if (pal == 8) c *= 1.0 - smoothstep(0.0, 4.0, q.y - 25.0 - 3.0 * sin(q.x * 0.9) * sin(q.x * 0.37 + 1.0));\n"
    "    if (c.a < 0.002) continue;\n"
    "    float a = c.a * open;\n"
    "    open -= a;\n"
    "    if ((l.b & 32) != 0) {\n"
    "      picture += a;\n"
    "      continue;\n"
    "    }\n"
    "    vec3 color = (m.a & 32) != 0 ? vec3(0.0) : c.rgb / c.a;\n"
    "    if ((m.a & 64) != 0 && pal >= 4) {\n"
    "      float share = (m.a & 2) != 0 ? 0.5 : 1.0;\n"
    "      if ((m.a & 8) != 0) {\n"
    "        picture += a * share;\n"
    "      } else {\n"
    "        vec3 o = (m.a & 16) != 0 ? color : operand;\n"
    "        color = (m.a & 1) != 0 ? max(color - o, vec3(0.0)) : color + o;\n"
    "      }\n"
    "      color = min(color * share, vec3(1.0));\n"
    "    }\n"
    "    rgb += color * a;\n"
    "    if (open < 0.002) break;\n"
    "  }\n"
    "  float alpha = clamp(1.0 - open - picture, 0.0, 1.0);\n"
    "  if (alpha <= 0.0 && rgb == vec3(0.0)) discard;\n"
    "  FragColor = vec4(rgb * uBrightness, alpha);\n"
    "}\n";

static GLuint CompileShader(GLenum type, const char *src) {
  GLuint s = glCreateShader(type);
  glShaderSource(s, 1, &src, NULL);
  glCompileShader(s);
  GLint ok = 0;
  glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
  if (ok) return s;
  char log[512];
  glGetShaderInfoLog(s, sizeof(log), NULL, log);
  HD_SPR_LOGW("HD sprite shader compile error: %s", log);
  glDeleteShader(s);
  return 0;
}

static GLuint LinkProgram(const char *vs_src, const char *fs_src) {
  GLuint vs = CompileShader(GL_VERTEX_SHADER, vs_src);
  GLuint fs = CompileShader(GL_FRAGMENT_SHADER, fs_src);
  GLuint prog = 0;
  if (vs && fs) {
    prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);
    GLint ok = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok) {
      char log[512];
      glGetProgramInfoLog(prog, sizeof(log), NULL, log);
      HD_SPR_LOGW("HD sprite program link error: %s", log);
      glDeleteProgram(prog);
      prog = 0;
    }
  }
  if (vs) glDeleteShader(vs);
  if (fs) glDeleteShader(fs);
  return prog;
}

// All textures hold numbers: never let the GPU interpolate them.
static GLuint CreateTexture(int w, int h) {
  GLuint tex = 0;
  glGenTextures(1, &tex);
  glBindTexture(GL_TEXTURE_2D, tex);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
  return tex;
}

static bool GlAllocCells(int width, int height) {
  GLint prev = 0;
  glGetIntegerv(GL_TEXTURE_BINDING_2D, &prev);
  for (int i = 0; i < 8 && glGetError() != GL_NO_ERROR; i++) {}
  // The store does not know about the cells of the calculated picture.
  g_gl.cell_tex = CreateTexture(width, height + kHdSpriteCalcCells / kHdShapeCols * kHdShapeSize);
  const bool ok = glGetError() == GL_NO_ERROR;
  glBindTexture(GL_TEXTURE_2D, (GLuint)prev);
  return ok;
}

static void GlUploadCell(int x, int y, const uint8_t *rgba) {
  GLint prev = 0;
  glGetIntegerv(GL_TEXTURE_BINDING_2D, &prev);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
  glBindTexture(GL_TEXTURE_2D, g_gl.cell_tex);
  glTexSubImage2D(GL_TEXTURE_2D, 0, x, y, kHdShapeSize, kHdShapeSize, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
  glBindTexture(GL_TEXTURE_2D, (GLuint)prev);
}

static void GlReleaseCells(void) {
  if (g_gl.cell_tex) glDeleteTextures(1, &g_gl.cell_tex);
  g_gl.cell_tex = 0;
}

static const HdShapeOps kGlOps = {GlAllocCells, GlUploadCell, GlReleaseCells};

void HdSprite_GlInit(bool opengl_es) {
  HdSprite_GlDestroy();
  const char *path = HdTile_SpriteShapesPath();
  if (!opengl_es || !path[0]) return;
  g_gl.prog = LinkProgram(kSpriteVsEs, kSpriteFsEs);
  if (!g_gl.prog) return;
  g_gl.u_flip_y = glGetUniformLocation(g_gl.prog, "uFlipY");
  g_gl.u_rows = glGetUniformLocation(g_gl.prog, "uRows");
  g_gl.u_snes_size = glGetUniformLocation(g_gl.prog, "uSnesSize");
  g_gl.u_layers = glGetUniformLocation(g_gl.prog, "uLayers");
  g_gl.u_has_math = glGetUniformLocation(g_gl.prog, "uHasMath");
  g_gl.u_math_backdrop = glGetUniformLocation(g_gl.prog, "uMathBackdrop");
  g_gl.u_brightness = glGetUniformLocation(g_gl.prog, "uBrightness");
  static const char *const kSamplers[] = {"uLayerTex", "uCellTex", "uPaletteTex", "uRoomTex", "uRoomPaletteTex"};
  glUseProgram(g_gl.prog);
  for (int i = 0; i < 5; i++) glUniform1i(glGetUniformLocation(g_gl.prog, kSamplers[i]), i);
  glUseProgram(0);

  static const float kQuad[] = {0, 0, 0, 1, 1, 0, 1, 1};
  glGenVertexArrays(1, &g_gl.vao);
  glGenBuffers(1, &g_gl.vbo);
  glBindVertexArray(g_gl.vao);
  glBindBuffer(GL_ARRAY_BUFFER, g_gl.vbo);
  glBufferData(GL_ARRAY_BUFFER, sizeof(kQuad), kQuad, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  glBindVertexArray(0);
  g_gl.palette_tex = CreateTexture(16, 9);
  HdSprite_Init(path, &kGlOps);
}

void HdSprite_GlDestroy(void) {
  HdSprite_Destroy();
  if (g_gl.palette_tex) glDeleteTextures(1, &g_gl.palette_tex);
  if (g_gl.layer_tex) glDeleteTextures(1, &g_gl.layer_tex);
  if (g_gl.prog) glDeleteProgram(g_gl.prog);
  if (g_gl.vao) glDeleteVertexArrays(1, &g_gl.vao);
  if (g_gl.vbo) glDeleteBuffers(1, &g_gl.vbo);
  memset(&g_gl, 0, sizeof(g_gl));
  g_composited_post_xbr = false;
}

static void UploadLayers(void) {
  glActiveTexture(GL_TEXTURE0);
  if (!g_gl.layer_tex || g_gl.layer_w != g_w || g_gl.layer_h != g_h) {
    if (g_gl.layer_tex) glDeleteTextures(1, &g_gl.layer_tex);
    g_gl.layer_tex = CreateTexture(g_w, g_h * kBlocks);
    g_gl.layer_w = g_w;
    g_gl.layer_h = g_h;
    g_dirty = true;
  }
  glBindTexture(GL_TEXTURE_2D, g_gl.layer_tex);
  if (!g_dirty) return;
  for (int b = g_has_math ? 0 : 1; b <= g_layers; b++) {
    const int y = b * g_h + g_first_line;
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, y, g_w, g_last_line - g_first_line + 1, GL_RGBA,
                    GL_UNSIGNED_BYTE, g_buf + (size_t)y * (size_t)g_w);
  }
  g_dirty = false;
}

static void RenderSprites(int vp_x, int vp_y, int vp_w, int vp_h, bool post_xbr_mode) {
  GLint prev_fbo = 0, prev_vao = 0, prev_vbo = 0, prev_prog = 0, prev_active_tex = GL_TEXTURE0;
  const GLboolean prev_blend = glIsEnabled(GL_BLEND);
  glGetIntegerv(GL_FRAMEBUFFER_BINDING, &prev_fbo);
  glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &prev_vao);
  glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &prev_vbo);
  glGetIntegerv(GL_CURRENT_PROGRAM, &prev_prog);
  glGetIntegerv(GL_ACTIVE_TEXTURE, &prev_active_tex);

  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
  UploadLayers();
  glActiveTexture(GL_TEXTURE1);
  glBindTexture(GL_TEXTURE_2D, g_gl.cell_tex);
  glActiveTexture(GL_TEXTURE2);
  glBindTexture(GL_TEXTURE_2D, g_gl.palette_tex);
  if (g_palette_dirty) {
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 16, 9, GL_RGBA, GL_UNSIGNED_BYTE, g_palette);
    g_palette_dirty = false;
  }
  // Without rooms the shader never samples these, but every sampler needs a texture.
  unsigned int room_cells = 0, room_palette = 0;
  HdTile_GlShapeTextures(&room_cells, &room_palette);
  glActiveTexture(GL_TEXTURE3);
  glBindTexture(GL_TEXTURE_2D, room_cells ? room_cells : g_gl.palette_tex);
  glActiveTexture(GL_TEXTURE4);
  glBindTexture(GL_TEXTURE_2D, room_palette ? room_palette : g_gl.palette_tex);

  if (!post_xbr_mode) glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glViewport(vp_x, vp_y, vp_w, vp_h);
  glEnable(GL_BLEND);
  if (post_xbr_mode) {
    // As in the tile layer: alpha 0 keeps lighting.glsl from mixing the original
    // picture, which has no sprites, onto them.
    glBlendFuncSeparate(GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_ZERO, GL_ONE_MINUS_SRC_ALPHA);
  } else {
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
  }
  glDisable(GL_DEPTH_TEST);
  glDisable(GL_SCISSOR_TEST);

  glUseProgram(g_gl.prog);
  glUniform1f(g_gl.u_flip_y, post_xbr_mode ? 1.0f : 0.0f);
  glUniform2f(g_gl.u_rows, (float)g_first_line / (float)g_h, (float)(g_last_line + 1) / (float)g_h);
  glUniform2i(g_gl.u_snes_size, g_w, g_h);
  glUniform1i(g_gl.u_layers, g_layers);
  glUniform1i(g_gl.u_has_math, g_has_math ? 1 : 0);
  float backdrop[3];
  HdTile_GetMathBackdrop(backdrop);
  glUniform3fv(g_gl.u_math_backdrop, 1, backdrop);
  glUniform1f(g_gl.u_brightness, g_brightness);
  glBindVertexArray(g_gl.vao);
  glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

  glBindVertexArray((GLuint)prev_vao);
  glBindBuffer(GL_ARRAY_BUFFER, (GLuint)prev_vbo);
  glUseProgram((GLuint)prev_prog);
  if (!prev_blend) glDisable(GL_BLEND);
  glActiveTexture((GLenum)prev_active_tex);
  if (!post_xbr_mode) glBindFramebuffer(GL_FRAMEBUFFER, (GLuint)prev_fbo);
}

static bool CanRender(int w, int h) {
  return g_active && g_gl.prog && g_first_line <= g_last_line && w > 0 && h > 0;
}

bool HdSprite_GlRenderPostXbr(int fbo_w, int fbo_h) {
  if (!CanRender(fbo_w, fbo_h)) return false;
  RenderSprites(0, 0, fbo_w, fbo_h, true);
  g_composited_post_xbr = true;
  return true;
}

void HdSprite_GlRender(int drawable_w, int drawable_h,
                       int vp_x, int vp_y, int vp_w, int vp_h) {
  (void)drawable_w;
  (void)drawable_h;
  if (g_composited_post_xbr || !CanRender(vp_w, vp_h)) return;
  RenderSprites(vp_x, vp_y, vp_w, vp_h, false);
}

#endif  // HD_SPRITE_NO_GL
