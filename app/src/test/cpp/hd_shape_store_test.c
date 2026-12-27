// Host unit tests for hd_shape_store.c: file checks, lookup, decompression and
// the choice of the texture cells.
//
// Compile & run (from moonpearl/):
//   cc -std=c11 -Wall -Wextra -Werror -Iapp/src/main/cpp -Iexternal/zelda3
//     app/src/main/cpp/hd_shape_store.c app/src/test/cpp/hd_shape_store_test.c -lm -lpthread
//     -o /tmp/hd_shape_store_test && /tmp/hd_shape_store_test

#define _POSIX_C_SOURCE 200809L  // nanosleep, getpid
#include "hd_shape_test_util.h"

#include <stdio.h>
#include <time.h>
#include <unistd.h>

enum { kTiles = 1400 };

static uint8_t g_px[kTiles][64];
static uint8_t g_rgba[kTiles][kHdShapeBytes];
static uint64_t g_keys[kTiles];
static uint16_t g_refs[kTiles];
static char g_path[64];

static struct {
  bool allocated, fail;
  int w, h, allocs, uploads;
  uint8_t cells[kHdShapeMaxCells][kHdShapeBytes];
} g_gpu;

static bool Alloc(int w, int h) {
  assert(!g_gpu.allocated);
  g_gpu.w = w;
  g_gpu.h = h;
  g_gpu.allocs++;
  return g_gpu.allocated = !g_gpu.fail;
}

static void Upload(int x, int y, const uint8_t *rgba) {
  assert(g_gpu.allocated && x % 32 == 0 && y % 32 == 0 && x + 32 <= g_gpu.w && y + 32 <= g_gpu.h);
  memcpy(g_gpu.cells[y / 32 * kHdShapeCols + x / 32], rgba, kHdShapeBytes);
  g_gpu.uploads++;
}

static void Release(void) { g_gpu.allocated = false; }

static const HdShapeOps kOps = {Alloc, Upload, Release};

static uint64_t Key(const uint8_t px[64], uint8_t *flags) {
  *flags = px[0];
  return HdShape_Hash(px);
}

static int CompareTiles(const void *a, const void *b) {
  const uint64_t x = HdShape_Hash((const uint8_t *)a), y = HdShape_Hash((const uint8_t *)b);
  return x < y ? -1 : x > y;
}

static void MakeTiles(void) {
  uint32_t r = 1;
  for (int i = 0; i < kTiles; i++)
    for (int j = 0; j < 64; j++) {
      r = r * 1103515245u + 12345u;
      g_px[i][j] = (uint8_t)(r >> 20 & 15);
    }
  qsort(g_px, kTiles, 64, CompareTiles);
  for (int i = 0; i < kTiles; i++) {
    g_keys[i] = HdShape_Hash(g_px[i]);
    g_refs[i] = (uint16_t)i;
    ShapeFromIndices(g_px[i], g_rgba[i]);
  }
}

static void TestFile(void) {
  const uint64_t keys[3] = {5, 1ull << 56, 1ull << 63};
  const uint16_t refs[3] = {1, 0, 0x8001};
  static uint8_t tiles[2][kHdShapeBytes];
  uint8_t px[64];
  for (int i = 0; i < 64; i++) px[i] = (uint8_t)(i & 7);
  ShapeFromIndices(px, tiles[1]);
  memset(tiles[0], 0x55, kHdShapeBytes);
  size_t size;
  uint8_t *file = BuildShapes(keys, refs, 3, (const uint8_t (*)[kHdShapeBytes])tiles, 2, &size);
  HdShapeLib lib;
  assert(HdShapeLib_Parse(file, size, &lib));
  assert(HdShapeLib_Find(&lib, 5) == 1 && HdShapeLib_Find(&lib, 1ull << 56) == 0);
  assert(HdShapeLib_Find(&lib, 1ull << 63) == 0x8001);
  assert(HdShapeLib_Find(&lib, 0) < 0 && HdShapeLib_Find(&lib, 6) < 0 && HdShapeLib_Find(&lib, ~0ull) < 0);
  uint8_t rgba[kHdShapeBytes];
  assert(HdShapeLib_Decode(&lib, 0, rgba) && memcmp(rgba, tiles[0], sizeof(rgba)) == 0);
  assert(HdShapeLib_Decode(&lib, 1, rgba) && memcmp(rgba, tiles[1], sizeof(rgba)) == 0);
  // Bit 15: 8 more in both indices, but only where the tile is covered.
  assert(HdShapeLib_Decode(&lib, 0x8001, rgba));
  for (int i = 0; i < kHdShapeBytes; i++)
    assert(rgba[i] == tiles[1][i] + (i % 4 == 0 && tiles[1][i + 3] ? 0x88 : 0));
  assert(!HdShapeLib_Decode(&lib, 2, rgba) && !HdShapeLib_Decode(&lib, -1, rgba));

  const size_t offsets = 16 + 30, data = offsets + 12;
  const struct { size_t at; uint8_t value; } kBad[] = {
    {0, 'X'}, {4, 2}, {8, 0}, {8, 4}, {11, 1}, {12, 0}, {12, 3}, {14, 1}, {16 + 15, 0}, {40, 2},
    {offsets, 1}, {offsets + 5, 0x80}, {offsets + 8, 0}, {offsets + 11, 1}};
  for (size_t i = 0; i < sizeof(kBad) / sizeof(kBad[0]); i++) {
    const uint8_t old = file[kBad[i].at];
    file[kBad[i].at] = kBad[i].value;
    HdShapeLib bad;
    assert(!HdShapeLib_Parse(file, size, &bad) && !bad.file);
    file[kBad[i].at] = old;
  }
  HdShapeLib bad;
  assert(!HdShapeLib_Parse(NULL, 0, &bad) && !HdShapeLib_Parse(file, 15, &bad));
  assert(!HdShapeLib_Parse(file, size - 1, &bad) && !HdShapeLib_Parse(file, offsets, &bad));
  // A broken tile is found when it is needed.
  file[data] = 7;
  assert(!HdShapeLib_Decode(&lib, 0, rgba) && HdShapeLib_Decode(&lib, 1, rgba));
  HdShapeLib_Free(&lib);
  assert(!lib.file);
}

// Every tile of the libraries in the pack.
static void TestBundledLibraries(void) {
  static const char *const kFiles[] = {"app/src/main/assets/hd-pack/tiles/rooms/shapes.bin",
                                       "app/src/main/assets/hd-pack/sprites/shapes.bin"};
  for (int i = 0; i < 2; i++) {
    FILE *f = fopen(kFiles[i], "rb");
    assert(f && fseek(f, 0, SEEK_END) == 0);
    const size_t size = (size_t)ftell(f);
    rewind(f);
    uint8_t *file = (uint8_t *)malloc(size);
    assert(file && fread(file, 1, size, f) == size);
    fclose(f);
    HdShapeLib lib;
    assert(HdShapeLib_Parse(file, size, &lib) && lib.key_count > 2000);
    uint8_t rgba[kHdShapeBytes];
    for (int t = 0; t < lib.tile_count; t++) assert(HdShapeLib_Decode(&lib, t, rgba));
    HdShapeLib_Free(&lib);
  }
}

static void TestUnpack(void) {
  uint16_t words[16];
  uint8_t back[64];
  PackTile(g_px[3], words);
  HdShape_UnpackTile(words, back);
  assert(memcmp(back, g_px[3], 64) == 0);
}

static HdShapeStore *Open(int cells) {
  HdShapeStore *s = HdShapeStore_Create(g_path, cells, Key, &kOps);
  assert(s && !HdShapeStore_Lib(s));
  for (int i = 0; i < 5000 && !HdShapeStore_Step(s) && !HdShapeStore_Failed(s); i++)
    nanosleep(&(struct timespec){0, 200000}, NULL);
  return s;
}

static uint16_t g_vram[kHdShapeTiles * 16];

static void Sync(HdShapeStore *s) {
  HdShapeStore_Sync(s, g_vram, g_vram + kHdShapeTiles / 2 * 16, NULL, false);
}

static void CheckAll(const HdShapeStore *s, int first) {
  for (int i = 0; i < kHdShapeTiles; i++) {
    const int cell = HdShapeStore_Cell(s, i), tile = first + i;
    assert(cell >= 1 && memcmp(g_gpu.cells[cell - 1], g_rgba[tile], kHdShapeBytes) == 0);
    assert(HdShapeStore_Flags(s, i) == g_px[tile][0]);
  }
}

static void ShowTiles(int first) {
  for (int i = 0; i < kHdShapeTiles; i++) PackTile(g_px[first + i], g_vram + i * 16);
}

static void TestStore(void) {
  size_t size;
  uint8_t *file = BuildShapes(g_keys, g_refs, kTiles, (const uint8_t (*)[kHdShapeBytes])g_rgba, kTiles, &size);
  FILE *f = fopen(g_path, "wb");
  assert(f && fwrite(file, 1, size, f) == size);
  fclose(f);
  assert(!HdShapeStore_Create(g_path, 500, Key, &kOps) && !HdShapeStore_Create(g_path, 2048, Key, &kOps));

  static const int kCells[2] = {kHdRoomCells, kHdSpriteCells};
  for (int c = 0; c < 2; c++) {
    HdShapeStore *s = Open(kCells[c]);
    assert(HdShapeStore_Lib(s) && g_gpu.w == 1024 && g_gpu.h == kCells[c]);
    // A new screen arrives over a few frames, then nothing is left to do.
    g_gpu.uploads = 0;
    ShowTiles(0);
    for (int i = 1; i <= kHdShapeTiles / kHdShapeDecodesPerFrame; i++) {
      Sync(s);
      assert(g_gpu.uploads == i * kHdShapeDecodesPerFrame);
      assert(HdShapeStore_Cell(s, kHdShapeTiles - 1) == 0 || i * kHdShapeDecodesPerFrame == kHdShapeTiles);
    }
    CheckAll(s, 0);
    Sync(s);
    assert(g_gpu.uploads == kHdShapeTiles);
    // One tile changes to unknown content and back.
    g_vram[7 * 16] ^= 1;
    Sync(s);
    assert(HdShapeStore_Cell(s, 7) == 0 && HdShapeStore_Cell(s, 8) != 0);
    g_vram[7 * 16] ^= 1;
    Sync(s);
    CheckAll(s, 0);
    assert(g_gpu.uploads == kHdShapeTiles);
    // The same tile twice shares a cell.
    memcpy(g_vram + 9 * 16, g_vram + 10 * 16, 32);
    Sync(s);
    assert(HdShapeStore_Cell(s, 9) == HdShapeStore_Cell(s, 10) && g_gpu.uploads == kHdShapeTiles);
    // Completely different tiles: cells in use are never taken away.
    ShowTiles(600);
    for (int i = 0; i < kHdShapeTiles / kHdShapeDecodesPerFrame; i++) Sync(s);
    CheckAll(s, 600);
    // Back: the smaller texture had to give some of them away.
    g_gpu.uploads = 0;
    ShowTiles(0);
    for (int i = 0; i < kHdShapeTiles / kHdShapeDecodesPerFrame; i++) Sync(s);
    CheckAll(s, 0);
    assert(c ? g_gpu.uploads == 0 : g_gpu.uploads > 0);
    // Many single changes keep the rest.
    for (int i = 0; i < 3000; i++) {
      PackTile(g_px[i * 7 % kTiles], g_vram + 100 * 16);
      Sync(s);
      const int cell = HdShapeStore_Cell(s, 100);
      assert(cell && memcmp(g_gpu.cells[cell - 1], g_rgba[i * 7 % kTiles], kHdShapeBytes) == 0);
    }
    PackTile(g_px[100], g_vram + 100 * 16);
    Sync(s);
    CheckAll(s, 0);
    // The text layer follows as 512..895 and goes away again; without a limit all
    // tiles come at once.
    HdShapeStore_Sync(s, g_vram, g_vram + kHdShapeTiles / 2 * 16, g_vram + 16, true);
    CheckAll(s, 0);
    for (int i = 0; i < kHdShapeTextTiles; i++)
      assert(HdShapeStore_Cell(s, kHdShapeTiles + i) == HdShapeStore_Cell(s, i + 1));
    Sync(s);
    assert(HdShapeStore_Cell(s, kHdShapeTiles) == 0);
    ShowTiles(600);
    HdShapeStore_Sync(s, g_vram, g_vram + kHdShapeTiles / 2 * 16, NULL, true);
    CheckAll(s, 600);
    HdShapeStore_Destroy(s);
    assert(!g_gpu.allocated);
  }

  // No memory on the GPU, a broken or a missing file.
  for (int broken = 0; broken < 3; broken++) {
    g_gpu.fail = broken == 0;
    if (broken == 1) assert(truncate(g_path, (off_t)size - 1) == 0);
    if (broken == 2) remove(g_path);
    g_gpu.allocs = 0;
    HdShapeStore *s = Open(kHdSpriteCells);
    assert(HdShapeStore_Failed(s) && !HdShapeStore_Lib(s) && g_gpu.allocs == (broken == 0));
    Sync(s);
    assert(!HdShapeStore_Step(s) && HdShapeStore_Cell(s, 0) == 0 && g_gpu.allocs == (broken == 0));
    HdShapeStore_Destroy(s);
  }
  assert(HdShapeStore_Failed(NULL) && !HdShapeStore_Step(NULL));
  HdShapeStore_Destroy(HdShapeStore_Create(g_path, kHdRoomCells, Key, &kOps));  // never started
  free(file);
}

static void TestMasks(void) {
  // Pixel 3,2 is covered completely, one texel of pixel 5,2 a little.
  uint8_t px[64] = {0};
  px[2 * 8 + 3] = 4;
  uint8_t rgba[1][kHdShapeBytes];
  ShapeFromIndices(px, rgba[0]);
  uint8_t *t = rgba[0] + ((2 * 4 + 1) * 32 + 5 * 4 + 1) * 4;
  t[0] = 0x44;
  t[3] = 9;
  const uint64_t key = HdShape_Hash(px);
  const uint16_t ref = 0;
  size_t size;
  uint8_t *file = BuildShapes(&key, &ref, 1, (const uint8_t (*)[kHdShapeBytes])rgba, 1, &size);
  FILE *f = fopen(g_path, "wb");
  assert(f && fwrite(file, 1, size, f) == size);
  fclose(f);
  free(file);
  g_gpu.fail = false;
  HdShapeStore *s = Open(kHdSpriteCells);
  memset(g_vram, 0, sizeof(g_vram));
  PackTile(px, g_vram + 300 * 16);
  Sync(s);
  assert(!HdShapeStore_Cell(s, 0));
  const int cell = HdShapeStore_Cell(s, 300);
  // Filtering spreads a full pixel by one texel into its neighbours, so it is not solid itself.
  uint64_t any = 1ull << (2 * 8 + 5);
  for (int y = 1; y <= 3; y++)
    for (int x = 2; x <= 4; x++) any |= 1ull << (y * 8 + x);
  assert(HdShapeStore_AnyMask(s, cell) == any && HdShapeStore_SolidMask(s, cell) == 0);
  // In a full tile everything is solid: samples stop at its edge.
  HdShapeStore_Destroy(s);
  memset(px, 3, sizeof(px));
  ShapeFromIndices(px, rgba[0]);
  const uint64_t full = HdShape_Hash(px);
  file = BuildShapes(&full, &ref, 1, (const uint8_t (*)[kHdShapeBytes])rgba, 1, &size);
  f = fopen(g_path, "wb");
  assert(f && fwrite(file, 1, size, f) == size);
  fclose(f);
  free(file);
  s = Open(kHdSpriteCells);
  PackTile(px, g_vram);
  Sync(s);
  assert(HdShapeStore_SolidMask(s, HdShapeStore_Cell(s, 0)) == ~0ull);
  HdShapeStore_Destroy(s);
  remove(g_path);
}

static void TestOwnMask(void) {
  static uint8_t rgba[kHdShapeBytes];
  assert(HdShape_OwnMask(rgba) == 0);
  rgba[(4 * kHdShapeSize + 3) * 4 + 3] = 255;    // last texel of pixel 0,1
  rgba[(31 * kHdShapeSize + 31) * 4 + 3] = 255;  // pixel 7,7
  assert(HdShape_OwnMask(rgba) == (1ull << 8 | 1ull << 63));
}

int main(void) {
  TestOwnMask();
  snprintf(g_path, sizeof(g_path), "/tmp/hd_shapes_%ld.bin", (long)getpid());
  MakeTiles();
  TestFile();
  TestBundledLibraries();
  TestUnpack();
  TestStore();
  TestMasks();
  puts("hd_shape_store_test: OK");
  return 0;
}
