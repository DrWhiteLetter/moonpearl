#ifndef MOONPEARL_HD_SHAPE_STORE_H
#define MOONPEARL_HD_SHAPE_STORE_H

// 8x8 tiles redrawn as 32x32 texels of palette indices, found by the content of
// video memory. The library stays compressed in memory. A small texture (the
// cells) holds the tiles that are in video memory now, plus recently used ones.

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
  kHdShapeSize = 32,        // texels per tile edge
  kHdShapeBytes = kHdShapeSize * kHdShapeSize * 4,
  kHdShapeCols = 32,        // cells per texture row
  kHdShapeTiles = 512,      // tiles of a layer in video memory
  kHdShapeTextTiles = 384,  // tiles of the text layer, behind them
  kHdShapeAllTiles = kHdShapeTiles + kHdShapeTextTiles,
  kHdShapeMaxCells = 1024,  // 10 bits in the provenance of a sprite
  kHdShapeMaxTiles = 32767,
  kHdShapeMaxKeys = 65535,
  kHdShapeTail = 4,
  kHdShapeMaxFileBytes = 32 * 1024 * 1024,
  kHdShapeDecodesPerFrame = 128,
  // Both textures together. The last cells of the sprites hold the picture that
  // the game calculates itself (the turning crystals and triangles).
  kHdRoomCells = 896,
  kHdSpriteCells = 1024,
  kHdSpriteCalcCells = 64,
};

// File (little endian), written by scripts/hd_pack_shapes.py:
//   "MPSL", u32 version (1), u32 keys, u32 tiles
//   u64 key[keys]             strictly ascending
//   u16 ref[keys]             tile; bit 15: add 8 to every colour index
//   u32 offset[tiles + 1]     into the data, the first is 0
//   data                      per tile a raw deflate stream of 4 planes of 1024 bytes:
//                             A | B << 4, mix, shade, coverage
// Coverage in rooms: 0 = the pixel is empty, 255 = opaque, 129..253 = the ground
// under the furniture shows through with a share of (255 - coverage) / 127. 254 in
// the first texels of a tile marks it as ground, 253 anywhere a thing that stands in
// front of a wall (see HdShapeGround).
//   4 zero bytes              stb_image looks ahead at the end of a stream
typedef struct HdShapeLib {
  uint8_t *file;
  const uint8_t *keys;
  const uint8_t *refs;
  const uint8_t *offsets;
  const uint8_t *data;
  int key_count;
  int tile_count;
} HdShapeLib;

// Takes ownership of `file` (from malloc) only if it returns true.
bool HdShapeLib_Parse(uint8_t *file, size_t size, HdShapeLib *out);
void HdShapeLib_Free(HdShapeLib *lib);
int HdShapeLib_Find(const HdShapeLib *lib, uint64_t key);  // ref or -1
bool HdShapeLib_Decode(const HdShapeLib *lib, int ref, uint8_t rgba[kHdShapeBytes]);

void HdShape_UnpackTile(const uint16_t words[16], uint8_t out_indices[64]);
uint64_t HdShape_Hash(const uint8_t indices[64]);  // FNV-1a-64

// Creates and fills the texture of a store. `release` must accept a missing one.
typedef struct HdShapeOps {
  bool (*alloc)(int width, int height);
  void (*upload)(int x, int y, const uint8_t *rgba);  // one cell
  void (*release)(void);
} HdShapeOps;

// Key of a tile. `out_flags` belongs to the caller.
typedef uint64_t (*HdShapeKeyFn)(const uint8_t indices[64], uint8_t *out_flags);

typedef struct HdShapeStore HdShapeStore;

HdShapeStore *HdShapeStore_Create(const char *path, int cells, HdShapeKeyFn key,
                                  const HdShapeOps *ops);
void HdShapeStore_Destroy(HdShapeStore *s);
// Loads the library in the background after the first call. True once the store
// can be used. Call it on the thread that owns the graphics context.
bool HdShapeStore_Step(HdShapeStore *s);
bool HdShapeStore_Failed(const HdShapeStore *s);
const HdShapeLib *HdShapeStore_Lib(const HdShapeStore *s);
// Looks at the 512 tiles (`lo` 0..255, `hi` 256..511) and fills cells. Tiles
// that are not in the library, or not decoded yet, have no cell.
// `text` adds kHdShapeTextTiles tiles as 512..895, or is NULL. Without a limit
// (while the screen is dark) every tile gets its cell at once.
void HdShapeStore_Sync(HdShapeStore *s, const uint16_t *lo, const uint16_t *hi,
                       const uint16_t *text, bool no_limit);
void HdShape_CoverageMasks(const uint8_t *rgba, uint64_t *out_any, uint64_t *out_solid);
int HdShapeStore_Cell(const HdShapeStore *s, int tile);  // 1-based, 0 = none
uint8_t HdShapeStore_Flags(const HdShapeStore *s, int tile);
// Bit y * 8 + x: a sample inside this eighth of the tile may be covered at all /
// is certainly covered completely.
uint64_t HdShapeStore_AnyMask(const HdShapeStore *s, int cell);
uint64_t HdShapeStore_SolidMask(const HdShapeStore *s, int cell);
// Bit y * 8 + x: this eighth of the tile has a covered texel of its own.
uint64_t HdShape_OwnMask(const uint8_t *rgba);
uint64_t HdShapeStore_OwnMask(const HdShapeStore *s, int cell);

typedef enum HdShapeGround {
  kHdShapeGround_None = 0,
  kHdShapeGround_Floor,   // continues in every direction
  kHdShapeGround_AlongX,  // edge of the floor along a wall, continues sideways
  kHdShapeGround_AlongY,
  kHdShapeGround_Border,  // of a carpet: neither ground nor furniture
  kHdShapeGround_Carpet,  // a floor, but not under the fringes of its own border
  kHdShapeGround_Last,    // only if there is no other: moving water, conveyor belts, trims
  kHdShapeGround_Mask = 7,
  kHdShapeGround_SeeThrough = 8,  // a part of the tile shows the ground
  kHdShapeGround_Foot = 16,       // lowest tile of something that stands in rows, see HdRoom_FindBehind
  kHdShapeGround_Stands = 32,     // see through: its top can cover a wall or the curb in front of it
  kHdShapeGround_Row = 64,        // such a wall or curb: it goes on sideways behind the thing
  kHdShapeGround_Column = 128,    // or up and down
} HdShapeGround;

int HdShape_Ground(const uint8_t *rgba);
int HdShapeStore_Ground(const HdShapeStore *s, int cell);

#ifdef __cplusplus
}
#endif

#endif  // MOONPEARL_HD_SHAPE_STORE_H
