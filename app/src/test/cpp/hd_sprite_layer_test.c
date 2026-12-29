// Host unit tests for hd_sprite_layer.c: which sprites a SNES pixel keeps, their
// order, priority and hiding, the colour math and when the layer is active.
//
// Compile & run (from moonpearl/):
//   cc -std=c11 -Wall -Wextra -Werror -DHD_SPRITE_NO_GL -DHD_TILE_NO_GL -Iapp/src/main/cpp -Iexternal/zelda3
//     app/src/main/cpp/hd_sprite_layer.c app/src/main/cpp/hd_tile_layer.c app/src/main/cpp/hd_shape_store.c
//     app/src/test/cpp/hd_sprite_layer_test.c -lm -lpthread
//     -o /tmp/hd_sprite_layer_test && /tmp/hd_sprite_layer_test

#define _POSIX_C_SOURCE 200809L  // nanosleep, getpid
#include "hd_sprite_layer.h"
#include "hd_tile_layer.h"
#include "hd_shape_test_util.h"

#include <stdio.h>
#include <time.h>
#include <unistd.h>

enum { kFull = 5, kLeft = 6, kDot = 7, kUnknown = 8, kX = 100, kY = 50 };

static uint16_t g_vram[0x8000], g_cgram[256];
static int g_uploads;

static bool Alloc(int w, int h) { return w == 1024 && h == kHdSpriteCells - kHdSpriteCalcCells; }
static void Upload(int x, int y, const uint8_t *rgba) { (void)x; (void)y; (void)rgba; g_uploads++; }
static void Release(void) {}
static const HdShapeOps kOps = {Alloc, Upload, Release};

static HdSpriteFrameState g_state;

static void Frame(void) {
  HdSprite_SyncFrame(&g_state);
  HdSprite_BeginLine();
}

static void Setup(char *path) {
  static uint8_t px[4][64], rgba[3][kHdShapeBytes];
  for (int i = 0; i < 64; i++) {
    px[0][i] = 3;
    px[1][i] = i % 8 < 4 ? 9 : 0;
    px[2][i] = i == 2 * 8 + 1 ? 4 : 0;
    px[3][i] = 7;
  }
  uint64_t keys[3];
  int order[3] = {0, 1, 2};
  for (int i = 0; i < 3; i++) keys[i] = HdShape_Hash(px[i]);
  for (int i = 0; i < 3; i++)
    for (int j = i + 1; j < 3; j++)
      if (keys[order[j]] < keys[order[i]]) { int t = order[i]; order[i] = order[j]; order[j] = t; }
  uint64_t sorted[3];
  uint16_t refs[3] = {0, 1, 2};
  for (int i = 0; i < 3; i++) {
    sorted[i] = keys[order[i]];
    ShapeFromIndices(px[order[i]], rgba[i]);
  }
  size_t size;
  uint8_t *file = BuildShapes(sorted, refs, 3, (const uint8_t (*)[kHdShapeBytes])rgba, 3, &size);
  FILE *f = fopen(path, "wb");
  assert(f && fwrite(file, 1, size, f) == size);
  fclose(f);
  free(file);
  for (int i = 0; i < 4; i++) PackTile(px[i], g_vram + 0x4000 + (kFull + i) * 16);
  PackTile(px[0], g_vram + 0x5000 + 255 * 16);
  g_state = (HdSpriteFrameState){.drawable = true, .inidisp = 15, .snes_w = 256, .snes_h = 224, .vram = g_vram,
                                 .tile_adr1 = 0x4000, .tile_adr2 = 0x5000, .cgram = g_cgram};
}

static void TestActive(const char *path) {
  HdSprite_SyncFrame(&g_state);
  assert(!HdSprite_IsActive());  // no library
  HdSprite_Init("", &kOps);
  HdSprite_SyncFrame(&g_state);
  assert(!HdSprite_IsActive());
  HdSprite_Init(path, &kOps);
  HdSprite_SetEnabled(false);
  for (int i = 0; i < 20; i++) HdSprite_SyncFrame(&g_state);
  assert(!HdSprite_IsActive() && !g_uploads);
  HdSprite_SetEnabled(true);
  // While the screen is dark the tiles are already prepared.
  g_state.inidisp = 0x80;
  for (int i = 0; i < 5000 && !g_uploads; i++) {
    HdSprite_SyncFrame(&g_state);
    nanosleep(&(struct timespec){0, 200000}, NULL);
  }
  assert(g_uploads == 3 && !HdSprite_IsActive());
  g_state.inidisp = 15;
  HdSprite_SyncFrame(&g_state);
  assert(HdSprite_IsActive());

  HdSpriteFrameState good = g_state;
#define STOCK(change) do { g_state = good; change; HdSprite_SyncFrame(&g_state); assert(!HdSprite_IsActive()); } while (0)
  STOCK(g_state.drawable = false);
  STOCK(g_state.inidisp = 0);
  STOCK(g_state.inidisp = 0x8f);
  STOCK(g_state.tile_adr2 = 0x6000);
  STOCK(g_state.tile_adr1 = 0x7000);
  STOCK(g_state.snes_w = kHdSpriteLineBufSize + 1);
  STOCK(g_state.snes_h = 0);
  STOCK(g_state.vram = NULL);
  g_state = good;
  HdSprite_SyncFrame(NULL);
  assert(!HdSprite_IsActive() && !HdSprite_AddSliver(0, kFull, 0, 0, 8, false, false, 0, 0));
  HdSprite_SyncFrame(&g_state);
  assert(HdSprite_IsActive());
  HdSprite_SetEnabled(false);
  assert(!HdSprite_IsActive());
  HdSprite_SetEnabled(true);
}

static uint16_t g_bg[kHdSpriteLineBufSize];

static void Show(uint16_t bg) {
  for (int i = 0; i < kHdSpriteLineBufSize; i++) g_bg[i] = bg;
  HdSprite_ShowSpan(0, kHdSpriteLineBufSize, g_bg);
  HdSprite_CommitLine(kY, 256, 0);
}

static int Layers(int x) {
  int n = 0;
  while (n < kHdSpriteLayers && HdSprite_GetPixel(n, x, kY)) n++;
  return n;
}

#define TX(p) ((int)((p) >> 10 & 7))
#define TY(p) ((int)((p) >> 13 & 7))
#define PAL(p) ((int)((p) >> 16 & 7))
#define ADD(tile, row, pal, z) HdSprite_AddSliver(kX, tile, row, 0, 8, false, false, pal, z)

enum { kLow = 0x2480, kMid = 0x6480, kHigh = 0xa480, kBg2 = 0x7100, kBackdrop = 0x0500 };

static void TestSlivers(void) {
  for (int flip = 0; flip < 4; flip++) {
    Frame();
    assert(HdSprite_AddSliver(kX, kLeft, 5, 0, 8, flip & 1, flip & 2, 3, kMid));
    Show(kBackdrop);
    // Four columns, and one more that the filter reaches.
    for (int i = 0; i < 8; i++) {
      const int tx = flip & 1 ? 7 - i : i;
      const uint32_t p = HdSprite_GetPixel(0, kX + i, kY);
      assert((p != 0) == (tx <= 4));
      if (!p) continue;
      assert(TX(p) == tx && TY(p) == 5 && PAL(p) == 3 && !(p & kHdSpriteLayer_Hidden));
      assert(!(p & kHdSpriteLayer_HFlip) == !(flip & 1) && !(p & kHdSpriteLayer_VFlip) == !(flip & 2));
    }
    assert(!Layers(kX - 1) && !Layers(kX + 8));
  }
  Frame();
  // Unknown tiles and tiles behind the second page stay in the SNES picture.
  assert(!ADD(kUnknown, 0, 0, kMid) && !ADD(0, 0, 0, kMid) && !ADD(512, 0, 0, kMid) && !ADD(-1, 0, 0, kMid));
  assert(ADD(511, 0, 0, kMid));
  // Cut at the side of the picture.
  assert(HdSprite_AddSliver(-4, kFull, 0, 4, 8, false, false, 0, kMid));
  Show(kBackdrop);
  assert(TX(HdSprite_GetPixel(0, 0, kY)) == 4 && Layers(3) == 1 && !Layers(4));
  // The next frame starts empty.
  Frame();
  assert(!Layers(kX) && !Layers(0));
}

static void TestOrder(void) {
  // A full tile covers everything after it.
  Frame();
  ADD(kFull, 0, 1, kMid);
  ADD(kFull, 0, 2, kHigh);
  assert(!HdSprite_CloseLinePixel(kX) && HdSprite_CloseLinePixel(kX + 8));
  Show(kBackdrop);
  assert(Layers(kX) == 1 && PAL(HdSprite_GetPixel(0, kX, kY)) == 1);

  // Below an outline the next sprites stay visible.
  Frame();
  ADD(kLeft, 0, 1, kMid);
  ADD(kFull, 0, 2, kMid);
  Show(kBackdrop);
  assert(Layers(kX) == 1 && Layers(kX + 3) == 2 && Layers(kX + 4) == 2 && Layers(kX + 5) == 1);
  assert(PAL(HdSprite_GetPixel(0, kX + 3, kY)) == 1 && PAL(HdSprite_GetPixel(1, kX + 3, kY)) == 2);

  // A sprite without HD: it covers what follows, but not what comes before.
  Frame();
  ADD(kLeft, 0, 1, kMid);
  assert(HdSprite_CloseLinePixel(kX + 3) && !HdSprite_CloseLinePixel(kX + 3));
  ADD(kFull, 0, 2, kMid);
  Show(kMid);
  assert(Layers(kX + 3) == 1 && PAL(HdSprite_GetPixel(0, kX + 3, kY)) == 1);

  // The same tile twice counts once. With too many outlines a covering tile replaces the last.
  Frame();
  for (int i = 0; i < 3; i++) ADD(kLeft, 0, 1, kMid);
  Show(kBackdrop);
  assert(Layers(kX + 3) == 1);
  Frame();
  for (int i = 0; i < 7; i++) ADD(kLeft, 0, i, kMid);
  ADD(kFull, 0, 7, kMid);
  Show(kBackdrop);
  assert(Layers(kX + 3) == kHdSpriteLayers);
  for (int i = 0; i < kHdSpriteLayers; i++)
    assert(PAL(HdSprite_GetPixel(i, kX + 3, kY)) == (i == kHdSpriteLayers - 1 ? 7 : i));
}

static void TestPriority(void) {
  // Behind the background.
  Frame();
  ADD(kFull, 0, 1, kLow);
  Show(kBg2);
  assert(!Layers(kX) && !HdSprite_LineHasPixel(kX));
  // Hidden, but its outline still takes away from the visible sprite after it, as on the SNES.
  Frame();
  ADD(kLeft, 0, 1, kLow);
  ADD(kFull, 0, 2, kHigh);
  Show(kBg2);
  assert(!Layers(kX) && Layers(kX + 3) == 2 && Layers(kX + 5) == 1);
  assert(HdSprite_GetPixel(0, kX + 3, kY) & kHdSpriteLayer_Hidden);
  assert(!(HdSprite_GetPixel(1, kX + 3, kY) & kHdSpriteLayer_Hidden));
  // The other way round nothing of the hidden one is left.
  Frame();
  ADD(kLeft, 0, 1, kHigh);
  ADD(kFull, 0, 2, kLow);
  Show(kBg2);
  assert(Layers(kX + 3) == 1 && Layers(kX + 5) == 0);
  // A visible sprite without HD below: same priority or higher is visible too.
  Frame();
  ADD(kLeft, 0, 1, kMid);
  ADD(kDot, 2, 1, kLow);
  Show(0x64ff);
  assert(Layers(kX + 3) == 1);
  // Outside of the span (a window, or sprites switched off) nothing is drawn.
  Frame();
  ADD(kFull, 0, 1, kHigh);
  HdSprite_ShowSpan(kX + 2, kX + 4, g_bg);
  HdSprite_CommitLine(kY, 256, 0);
  assert(!Layers(kX + 1) && Layers(kX + 2) == 1 && Layers(kX + 3) == 1 && !Layers(kX + 4));
}

static void TestMath(void) {
  HdSpriteMathPixel m = {0};
  assert(HdSprite_PackMath(&m) == 0);
  m.math = true;
  assert(HdSprite_PackMath(&m) == 0);  // adding black
  m.half = true;
  assert(HdSprite_PackMath(&m) == (uint32_t)(kHdSpriteMath_On | kHdSpriteMath_Half) << 24);
  m = (HdSpriteMathPixel){.math = true, .subtract = true, .operand = 31 | 16 << 10};
  assert(HdSprite_PackMath(&m) == ((uint32_t)(kHdSpriteMath_On | kHdSpriteMath_Subtract) << 24 | 132u << 16 | 255));
  m = (HdSpriteMathPixel){.clip = true, .operand = 31};
  assert(HdSprite_PackMath(&m) == (uint32_t)kHdSpriteMath_Clip << 24);
  m = (HdSpriteMathPixel){.math = true, .half = true, .sub_hit = true, .sub_is_picture = true, .operand = 5};
  assert(HdSprite_PackMath(&m) >> 24 == (kHdSpriteMath_On | kHdSpriteMath_Half | kHdSpriteMath_Picture));
  m.subtract = true;  // a blend over the picture cannot subtract it
  assert(!(HdSprite_PackMath(&m) >> 24 & kHdSpriteMath_Picture));
  m.sub_is_sprite = true;
  assert(HdSprite_PackMath(&m) >> 24 & kHdSpriteMath_Self);
  m = (HdSpriteMathPixel){.math = true, .sub_hit = true,
                          .sub_prov = HdTile_PackProvenance(0xabc | 5 << 12, 6, 7, kHdTileFlag_Shape)};
  assert(HdSprite_PackMath(&m) >> 24 == (kHdSpriteMath_On | kHdSpriteMath_Shape));
  assert((HdSprite_PackMath(&m) & 0xffffff) == (HdTile_PackShapeOperand(m.sub_prov, false, false) & 0xffffff));
  // The outline of a shape in an empty pixel of the subscreen.
  m.sub_prov |= (uint32_t)kHdTileFlag_Overhang << 24;
  assert(!(HdSprite_PackMath(&m) >> 24 & kHdSpriteMath_Shape));
  m.sub_hit = false;
  assert(HdSprite_PackMath(&m) >> 24 == (kHdSpriteMath_On | kHdSpriteMath_Shape));

  Frame();
  ADD(kFull, 0, 5, kHigh);
  for (int i = 0; i < kHdSpriteLineBufSize; i++) g_bg[i] = kBackdrop;
  HdSprite_ShowSpan(0, 512, g_bg);
  m = (HdSpriteMathPixel){.math = true, .operand = 31};
  HdSprite_SetLineMath(kX + 70, &m);
  HdSprite_SetLineMath(kX, &m);
  HdSprite_CommitLine(kY, 256, 0);
  assert(HdSprite_GetPixel(-1, kX, kY) == ((uint32_t)kHdSpriteMath_On << 24 | 255));
  assert(!HdSprite_GetPixel(-1, kX + 70, kY) && !HdSprite_GetPixel(-1, kX + 1, kY));
  Frame();
  assert(!HdSprite_GetPixel(-1, kX, kY));
}

static void TestWidescreen(void) {
  g_state.snes_w = 398;
  Frame();
  HdSprite_AddSliver(96 - 71, kFull, 0, 0, 8, false, false, 0, kHigh);
  HdSprite_AddSliver(96 + 256 + 71 - 1, kFull, 0, 0, 8, false, false, 0, kHigh);
  for (int i = 0; i < kHdSpriteLineBufSize; i++) g_bg[i] = kBackdrop;
  HdSprite_ShowSpan(0, 512, g_bg);
  HdSprite_CommitLine(223, 398, 96 - 71);
  HdSprite_CommitLine(224, 398, 96 - 71);  // outside of the picture
  assert(TX(HdSprite_GetPixel(0, 0, 223)) == 0 && HdSprite_GetPixel(0, 7, 223) && !HdSprite_GetPixel(0, 8, 223));
  assert(HdSprite_GetPixel(0, 397, 223) && !HdSprite_GetPixel(0, 398, 223) && !HdSprite_GetPixel(0, 0, 224));
}

// The picture that the game calculates gets its own cells, as long as video
// memory holds the same.
static void TestCalculated(void) {
  static uint8_t calc[kHdSpriteCalcBytes];
  for (int i = 0; i < 16; i += 2) calc[i] = 0xff;  // the first tile, colour 1
  const HdSpriteFrameState good = g_state;
  const int tile = (kHdSpriteCalcAdr - 0x4000) / 16;
  g_state.calc = calc;
  Frame();
  assert(!HdSprite_AddSliver(kX, tile, 3, 0, 8, false, false, 2, 0x4000));  // not in video memory yet
  memcpy(g_vram + kHdSpriteCalcAdr, calc, sizeof(calc));
  g_uploads = 0;
  Frame();
  assert(g_uploads == kHdSpriteCalcCells);
  assert(HdSprite_AddSliver(kX, tile, 3, 0, 8, false, false, 2, 0x4000));
  Frame();
  assert(g_uploads == kHdSpriteCalcCells);  // only once
  // The next picture is calculated already, the old one is still shown.
  calc[0] = 0;
  Frame();
  assert(HdSprite_AddSliver(kX, tile, 3, 0, 8, false, false, 2, 0x4000));
  // Other graphics in the same place.
  g_vram[kHdSpriteCalcAdr + 40] = 0x1234;
  Frame();
  assert(!HdSprite_AddSliver(kX, tile, 3, 0, 8, false, false, 2, 0x4000));
  memset(g_vram + kHdSpriteCalcAdr, 0, sizeof(calc));
  g_state = good;
}

static void TestGrassPalette(void) {
  uint8_t row[64], out[64];
  for (int i = 0; i < 64; i++) row[i] = (uint8_t)i;
  HdSprite_GrassPalette(row, (const uint8_t[3]){100, 160, 200}, out);
  assert(out[12] == 80 && out[13] == 128 && out[14] == 160 && out[15] == row[15]);  // dark blade
  assert(out[16] == 122 && out[4 + 2] == 255);                                     // light blade, white
  assert(memcmp(out + 8, row + 8, 4) == 0 && memcmp(out + 24, row + 24, 40) == 0);
}

int main(void) {
  TestGrassPalette();
  char path[64];
  snprintf(path, sizeof(path), "/tmp/hd_sprites_%ld.bin", (long)getpid());
  Setup(path);
  TestActive(path);
  remove(path);
  TestSlivers();
  TestOrder();
  TestPriority();
  TestMath();
  TestWidescreen();
  TestCalculated();
  HdSprite_Destroy();
  assert(!HdSprite_IsActive() && !HdSprite_GetPixel(0, 0, 0));
  puts("hd_sprite_layer_test: OK");
  return 0;
}
