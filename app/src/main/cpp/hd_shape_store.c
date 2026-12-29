#include "hd_shape_store.h"

#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "third_party/stb/stb_image.h"

#ifdef __ANDROID__
#include <android/log.h>
#define HD_SHAPE_LOG(...) __android_log_print(ANDROID_LOG_INFO, "moonpearl", __VA_ARGS__)
#else
#define HD_SHAPE_LOG(...) (fprintf(stderr, __VA_ARGS__), fputc('\n', stderr))
#endif

static uint64_t ReadLe(const uint8_t *p, int bytes) {
  uint64_t v = 0;
  for (int i = bytes - 1; i >= 0; i--) v = v << 8 | p[i];
  return v;
}

bool HdShapeLib_Parse(uint8_t *file, size_t size, HdShapeLib *out) {
  memset(out, 0, sizeof(*out));
  if (!file || size < 16 || memcmp(file, "MPSL", 4) != 0 || ReadLe(file + 4, 4) != 1) return false;
  const uint64_t keys = ReadLe(file + 8, 4), tiles = ReadLe(file + 12, 4);
  if (keys < 1 || keys > kHdShapeMaxKeys || tiles < 1 || tiles > kHdShapeMaxTiles) return false;
  const size_t head = 16 + (size_t)keys * 10 + ((size_t)tiles + 1) * 4;
  if (size < head) return false;
  HdShapeLib lib = {file, file + 16, file + 16 + keys * 8, file + 16 + keys * 10, file + head,
                    (int)keys, (int)tiles};
  for (size_t i = 0; i < keys; i++) {
    if (i && ReadLe(lib.keys + i * 8, 8) <= ReadLe(lib.keys + i * 8 - 8, 8)) return false;
    if ((ReadLe(lib.refs + i * 2, 2) & 0x7fff) >= tiles) return false;
  }
  if (ReadLe(lib.offsets, 4) != 0 || ReadLe(lib.offsets + tiles * 4, 4) + kHdShapeTail != size - head) return false;
  for (size_t i = 0; i < tiles; i++)
    if (ReadLe(lib.offsets + i * 4, 4) >= ReadLe(lib.offsets + i * 4 + 4, 4)) return false;
  *out = lib;
  return true;
}

void HdShapeLib_Free(HdShapeLib *lib) {
  free(lib->file);
  memset(lib, 0, sizeof(*lib));
}

int HdShapeLib_Find(const HdShapeLib *lib, uint64_t key) {
  int lo = 0, hi = lib->key_count;
  while (lo < hi) {
    const int mid = (lo + hi) / 2;
    if (ReadLe(lib->keys + (size_t)mid * 8, 8) < key) lo = mid + 1; else hi = mid;
  }
  return lo < lib->key_count && ReadLe(lib->keys + (size_t)lo * 8, 8) == key
             ? (int)ReadLe(lib->refs + (size_t)lo * 2, 2) : -1;
}

bool HdShapeLib_Decode(const HdShapeLib *lib, int ref, uint8_t rgba[kHdShapeBytes]) {
  const int tile = ref & 0x7fff;
  if (ref < 0 || tile >= lib->tile_count) return false;
  const uint32_t from = (uint32_t)ReadLe(lib->offsets + (size_t)tile * 4, 4);
  const uint32_t to = (uint32_t)ReadLe(lib->offsets + (size_t)tile * 4 + 4, 4);
  enum { kPlane = kHdShapeSize * kHdShapeSize };
  uint8_t planes[kHdShapeBytes];
  if (stbi_zlib_decode_noheader_buffer((char *)planes, sizeof(planes), (const char *)lib->data + from,
                                       (int)(to - from) + kHdShapeTail) != (int)sizeof(planes)) return false;
  const uint8_t add = ref & 0x8000 ? 0x88 : 0;
  for (int i = 0; i < kPlane; i++) {
    rgba[i * 4] = (uint8_t)(planes[i] + (planes[i + kPlane * 3] ? add : 0));
    rgba[i * 4 + 1] = planes[i + kPlane];
    rgba[i * 4 + 2] = planes[i + kPlane * 2];
    rgba[i * 4 + 3] = planes[i + kPlane * 3];
  }
  return true;
}

void HdShape_UnpackTile(const uint16_t words[16], uint8_t out_indices[64]) {
  for (int y = 0; y < 8; y++) {
    const uint32_t lo = words[y], hi = words[y + 8];
    for (int x = 0; x < 8; x++) {
      const int bit = 7 - x;
      out_indices[y * 8 + x] = (uint8_t)(((lo >> bit) & 1) | ((lo >> (bit + 8)) & 1) << 1 |
                                         ((hi >> bit) & 1) << 2 | ((hi >> (bit + 8)) & 1) << 3);
    }
  }
}

uint64_t HdShape_Hash(const uint8_t indices[64]) {
  uint64_t h = 0xcbf29ce484222325ull;
  for (int i = 0; i < 64; i++) h = (h ^ indices[i]) * 0x100000001b3ull;
  return h;
}

// ---------------------------------------------------------------------------

typedef enum HdShapeStage {
  kStage_New = 0,
  kStage_Loading,
  kStage_Ready,
  kStage_Failed,
} HdShapeStage;

enum { kLoad_Running = 0, kLoad_Done, kLoad_Failed };

struct HdShapeStore {
  char path[320];
  int cells;
  HdShapeKeyFn key;
  const HdShapeOps *ops;
  HdShapeStage stage;
  pthread_t thread;
  atomic_int load;   // the thread owns `lib` until this is set
  HdShapeLib lib;
  bool allocated;

  bool tiles_valid;
  bool pending;      // a tile still waits for its cell
  bool text_valid;
  uint16_t tiles[kHdShapeAllTiles * 16];
  int32_t want[kHdShapeAllTiles];  // ref or -1
  uint16_t cell[kHdShapeAllTiles];
  uint8_t flags[kHdShapeAllTiles];

  uint32_t frame;
  int32_t cell_ref[kHdShapeMaxCells];  // -1 = empty
  uint32_t cell_used[kHdShapeMaxCells];
  uint64_t cell_any[kHdShapeMaxCells];
  uint64_t cell_solid[kHdShapeMaxCells];
  uint64_t cell_own[kHdShapeMaxCells];
  uint8_t cell_ground[kHdShapeMaxCells];
  uint16_t ref_cell[65536];            // 1-based
};

HdShapeStore *HdShapeStore_Create(const char *path, int cells, HdShapeKeyFn key,
                                  const HdShapeOps *ops) {
  if (cells < kHdShapeTiles || cells > kHdShapeMaxCells || cells % kHdShapeCols) return NULL;
  HdShapeStore *s = (HdShapeStore *)calloc(1, sizeof(*s));
  if (!s) return NULL;
  if (snprintf(s->path, sizeof(s->path), "%s", path) >= (int)sizeof(s->path)) {
    free(s);
    return NULL;
  }
  s->cells = cells;
  s->key = key;
  s->ops = ops;
  for (int i = 0; i < cells; i++) s->cell_ref[i] = -1;
  return s;
}

void HdShapeStore_Destroy(HdShapeStore *s) {
  if (!s) return;
  if (s->stage == kStage_Loading) pthread_join(s->thread, NULL);
  if (s->allocated) s->ops->release();
  HdShapeLib_Free(&s->lib);
  free(s);
}

static void *LoadMain(void *arg) {
  HdShapeStore *s = (HdShapeStore *)arg;
  bool ok = false;
  FILE *f = fopen(s->path, "rb");
  if (f) {
    long size = fseek(f, 0, SEEK_END) == 0 ? ftell(f) : -1;
    if (size > 0 && size <= kHdShapeMaxFileBytes && fseek(f, 0, SEEK_SET) == 0) {
      uint8_t *file = (uint8_t *)malloc((size_t)size);
      ok = file && fread(file, 1, (size_t)size, f) == (size_t)size &&
           HdShapeLib_Parse(file, (size_t)size, &s->lib);
      if (!ok) free(file);
    }
    fclose(f);
  }
  atomic_store(&s->load, ok ? kLoad_Done : kLoad_Failed);
  return NULL;
}

bool HdShapeStore_Step(HdShapeStore *s) {
  if (!s) return false;
  switch (s->stage) {
    case kStage_New:
      atomic_store(&s->load, kLoad_Running);
      s->stage = pthread_create(&s->thread, NULL, LoadMain, s) == 0 ? kStage_Loading : kStage_Failed;
      return false;
    case kStage_Loading: {
      const int load = atomic_load(&s->load);
      if (load == kLoad_Running) return false;
      pthread_join(s->thread, NULL);
      s->stage = kStage_Failed;
      if (load == kLoad_Done) {
        s->allocated = true;
        if (s->ops->alloc(kHdShapeCols * kHdShapeSize, s->cells / kHdShapeCols * kHdShapeSize))
          s->stage = kStage_Ready;
      }
      if (s->stage == kStage_Ready) {
        HD_SHAPE_LOG("HD shapes ready: %s (%d tiles, %d keys, %d cells)", s->path,
                     s->lib.tile_count, s->lib.key_count, s->cells);
      } else {
        HD_SHAPE_LOG("HD shapes not usable, the stock graphics stay: %s", s->path);
        HdShapeLib_Free(&s->lib);
      }
      return s->stage == kStage_Ready;
    }
    default:
      return s->stage == kStage_Ready;
  }
}

bool HdShapeStore_Failed(const HdShapeStore *s) {
  return !s || s->stage == kStage_Failed;
}

const HdShapeLib *HdShapeStore_Lib(const HdShapeStore *s) {
  return s && s->stage == kStage_Ready ? &s->lib : NULL;
}

// A bilinear sample reaches one texel beyond the 4x4 texels of its SNES pixel,
// but never beyond the tile.
void HdShape_CoverageMasks(const uint8_t *rgba, uint64_t *out_any, uint64_t *out_solid) {
  uint8_t lo[kHdShapeSize][8], hi[kHdShapeSize][8];
  for (int y = 0; y < kHdShapeSize; y++) {
    const uint8_t *row = rgba + y * kHdShapeSize * 4 + 3;
    for (int x = 0; x < 8; x++) {
      uint8_t a = 255, b = 0;
      const int from = x ? x * 4 - 1 : 0, to = x < 7 ? x * 4 + 4 : kHdShapeSize - 1;
      for (int i = from; i <= to; i++) {
        const uint8_t c = row[i * 4];
        if (c < a) a = c;
        if (c > b) b = c;
      }
      lo[y][x] = a;
      hi[y][x] = b;
    }
  }
  uint64_t any = 0, solid = 0;
  for (int y = 0; y < 8; y++) {
    const int from = y ? y * 4 - 1 : 0, to = y < 7 ? y * 4 + 4 : kHdShapeSize - 1;
    for (int x = 0; x < 8; x++) {
      uint8_t a = 255, b = 0;
      for (int i = from; i <= to; i++) {
        if (lo[i][x] < a) a = lo[i][x];
        if (hi[i][x] > b) b = hi[i][x];
      }
      any |= (uint64_t)(b != 0) << (y * 8 + x);
      solid |= (uint64_t)(a == 255) << (y * 8 + x);
    }
  }
  *out_any = any;
  *out_solid = solid;
}

uint64_t HdShape_OwnMask(const uint8_t *rgba) {
  uint64_t own = 0;
  for (int y = 0; y < kHdShapeSize; y++)
    for (int x = 0; x < kHdShapeSize; x++)
      own |= (uint64_t)(rgba[(y * kHdShapeSize + x) * 4 + 3] != 0) << (y / 4 * 8 + x / 4);
  return own;
}

int HdShape_Ground(const uint8_t *rgba) {
  int kind = 0;
  while (kind < kHdShapeGround_Last && rgba[kind * 4 + 3] == 254) kind++;
  // Leading texels never reach this one.
  const uint8_t *marks = rgba + kHdShapeSize * kHdShapeSize / 2 * 4 + 3;
  if (marks[0] == 254) kind |= kHdShapeGround_Foot;
  if (marks[4] == 254) kind |= kHdShapeGround_Row;
  if (marks[8] == 254) kind |= kHdShapeGround_Column;
  bool see_through = false;
  for (int i = 0; i < kHdShapeSize * kHdShapeSize; i++) {
    const uint8_t c = rgba[i * 4 + 3];
    if (c == 253) kind |= kHdShapeGround_Stands;
    see_through |= c > 128 && c < 254;
  }
  return kind | (see_through ? kHdShapeGround_SeeThrough : 0);
}

static int TakeCell(HdShapeStore *s) {
  int best = -1;
  for (int i = 0; i < s->cells; i++) {
    if (s->cell_ref[i] < 0) return i;
    if (s->cell_used[i] != s->frame &&
        (best < 0 || s->frame - s->cell_used[i] > s->frame - s->cell_used[best])) best = i;
  }
  if (best >= 0) s->ref_cell[s->cell_ref[best]] = 0;
  return best;
}

void HdShapeStore_Sync(HdShapeStore *s, const uint16_t *lo, const uint16_t *hi,
                       const uint16_t *text, bool no_limit) {
  if (!s || s->stage != kStage_Ready) return;
  enum { kHalfWords = kHdShapeTiles / 2 * 16, kTextWords = kHdShapeTextTiles * 16 };
  s->frame++;
  const int count = text ? kHdShapeAllTiles : kHdShapeTiles;
  if (!text && s->text_valid) {
    s->text_valid = false;
    memset(s->cell + kHdShapeTiles, 0, kHdShapeTextTiles * sizeof(s->cell[0]));
  }
  const bool changed = !s->tiles_valid || memcmp(s->tiles, lo, kHalfWords * 2) != 0 ||
                       memcmp(s->tiles + kHalfWords, hi, kHalfWords * 2) != 0 ||
                       (text && (!s->text_valid || memcmp(s->tiles + 2 * kHalfWords, text, kTextWords * 2) != 0));
  if (!changed && !s->pending) {
    // The cells in use must not look older than the leftovers next to them.
    for (int i = 0; i < count; i++)
      if (s->cell[i]) s->cell_used[s->cell[i] - 1] = s->frame;
    return;
  }
  for (int i = 0; i < count; i++) {
    const uint16_t *src = i < kHdShapeTiles / 2 ? lo + i * 16 :
                          i < kHdShapeTiles ? hi + (i - kHdShapeTiles / 2) * 16 : text + (i - kHdShapeTiles) * 16;
    uint16_t *known = s->tiles + i * 16;
    if (!(i < kHdShapeTiles ? s->tiles_valid : s->text_valid) || memcmp(known, src, 32) != 0) {
      memcpy(known, src, 32);
      uint8_t indices[64];
      HdShape_UnpackTile(known, indices);
      s->flags[i] = 0;
      s->want[i] = HdShapeLib_Find(&s->lib, s->key(indices, &s->flags[i]));
    }
    s->cell[i] = s->want[i] < 0 ? 0 : s->ref_cell[s->want[i]];
    if (s->cell[i]) s->cell_used[s->cell[i] - 1] = s->frame;
  }
  s->tiles_valid = true;
  s->text_valid = text != NULL;
  s->pending = false;

  int budget = no_limit ? kHdShapeAllTiles : kHdShapeDecodesPerFrame;
  for (int i = 0; i < count; i++) {
    const int ref = s->want[i];
    if (ref < 0 || s->cell[i]) continue;
    if (!s->ref_cell[ref]) {
      if (budget-- <= 0) {
        s->pending = true;
        break;
      }
      uint8_t rgba[kHdShapeBytes];
      const int cell = HdShapeLib_Decode(&s->lib, ref, rgba) ? TakeCell(s) : -1;
      if (cell < 0) {
        s->want[i] = -1;
        continue;
      }
      s->ops->upload(cell % kHdShapeCols * kHdShapeSize, cell / kHdShapeCols * kHdShapeSize, rgba);
      HdShape_CoverageMasks(rgba, &s->cell_any[cell], &s->cell_solid[cell]);
      s->cell_own[cell] = HdShape_OwnMask(rgba);
      s->cell_ground[cell] = (uint8_t)HdShape_Ground(rgba);
      s->cell_ref[cell] = ref;
      s->cell_used[cell] = s->frame;
      s->ref_cell[ref] = (uint16_t)(cell + 1);
    }
    s->cell[i] = s->ref_cell[ref];
  }
}

int HdShapeStore_Cell(const HdShapeStore *s, int tile) {
  return s->cell[tile];
}

uint8_t HdShapeStore_Flags(const HdShapeStore *s, int tile) {
  return s->flags[tile];
}

uint64_t HdShapeStore_AnyMask(const HdShapeStore *s, int cell) {
  return s->cell_any[cell - 1];
}

uint64_t HdShapeStore_SolidMask(const HdShapeStore *s, int cell) {
  return s->cell_solid[cell - 1];
}

uint64_t HdShapeStore_OwnMask(const HdShapeStore *s, int cell) {
  return s->cell_own[cell - 1];
}

int HdShapeStore_Ground(const HdShapeStore *s, int cell) {
  return s->cell_ground[cell - 1];
}
