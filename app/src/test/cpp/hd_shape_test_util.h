// Builds small shape libraries (hd_shape_store.h) for the host tests.
#ifndef MOONPEARL_HD_SHAPE_TEST_UTIL_H
#define MOONPEARL_HD_SHAPE_TEST_UTIL_H

#include "hd_shape_store.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>

// The app has the implementation in its picture loader.
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#include "third_party/stb/stb_image.h"
#pragma GCC diagnostic pop

enum { kPackedShapeBytes = kHdShapeBytes + 5 };

static inline void PutLe(uint8_t *p, uint64_t v, int bytes) {
  for (int i = 0; i < bytes; i++) p[i] = (uint8_t)(v >> (i * 8));
}

// `tiles` RGBA tiles, stored without compression. `keys` must ascend.
static inline uint8_t *BuildShapes(const uint64_t *keys, const uint16_t *refs, int key_count,
                                   const uint8_t (*tiles)[kHdShapeBytes], int tile_count, size_t *out_size) {
  const size_t head = 16 + (size_t)key_count * 10 + ((size_t)tile_count + 1) * 4;
  *out_size = head + (size_t)tile_count * kPackedShapeBytes + kHdShapeTail;
  uint8_t *file = (uint8_t *)calloc(1, *out_size), *p = file + 16;
  assert(file);
  memcpy(file, "MPSL", 4);
  PutLe(file + 4, 1, 4);
  PutLe(file + 8, (uint64_t)key_count, 4);
  PutLe(file + 12, (uint64_t)tile_count, 4);
  for (int i = 0; i < key_count; i++, p += 8) PutLe(p, keys[i], 8);
  for (int i = 0; i < key_count; i++, p += 2) PutLe(p, refs[i], 2);
  for (int i = 0; i <= tile_count; i++, p += 4) PutLe(p, (uint64_t)i * kPackedShapeBytes, 4);
  for (int i = 0; i < tile_count; i++) {
    *p++ = 1;  // last block, stored
    PutLe(p, kHdShapeBytes, 2);
    PutLe(p + 2, (uint16_t)~kHdShapeBytes, 2);
    p += 4;
    for (int c = 0; c < 4; c++)
      for (int t = 0; t < kHdShapeBytes / 4; t++) *p++ = tiles[i][t * 4 + c];
  }
  return file;
}

// 4x4 texels per pixel, transparent where the index is 0.
static inline void ShapeFromIndices(const uint8_t px[64], uint8_t rgba[kHdShapeBytes]) {
  memset(rgba, 0, kHdShapeBytes);
  for (int i = 0; i < kHdShapeBytes / 4; i++) {
    const uint8_t v = px[(i / 32 / 4) * 8 + i % 32 / 4];
    if (!v) continue;
    rgba[i * 4] = (uint8_t)(v | v << 4);
    rgba[i * 4 + 2] = 128;
    rgba[i * 4 + 3] = 255;
  }
}

static inline void PackTile(const uint8_t px[64], uint16_t words[16]) {
  memset(words, 0, 32);
  for (int i = 0; i < 64; i++)
    for (int p = 0; p < 4; p++)
      if (px[i] >> p & 1) words[(p >> 1) * 8 + i / 8] |= (uint16_t)(1 << ((p & 1) * 8 + 7 - i % 8));
}

#endif  // MOONPEARL_HD_SHAPE_TEST_UTIL_H
