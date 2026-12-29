#ifndef MOONPEARL_HD_SPRITE_LAYER_H
#define MOONPEARL_HD_SPRITE_LAYER_H

// All sprites in 4x HD. Every 8x8 tile whose content is in the shape library
// (hd_shape_store.h) is taken out of the SNES picture, so that the background
// and the sprites behind it stay visible below its soft outline, and drawn by a
// shader on top. Tiles that are not in the library stay in the SNES picture.

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "hd_shape_store.h"

#ifdef __cplusplus
extern "C" {
#endif

enum {
  kHdSpriteLineBufSize = 512,  // >= kPpuXPixels (256 + 2 * kPpuExtraLeftRight)
  kHdSpriteLayers = 6,         // sprites on top of each other in one SNES pixel
  kHdSpritePaletteColors = 128,
};

// One sprite in one SNES pixel, front to back. 0 = none.
//   bits 0-9 cell - 1, 10-12 x, 13-15 y in the tile, 16-18 palette row,
//   19 H flip, 20 V flip, 21 behind the background, 22 grass, 24-31 set
enum {
  kHdSpriteLayer_HFlip = 1 << 19,
  kHdSpriteLayer_VFlip = 1 << 20,
  // The sprite is hidden, but still hides the sprites after it, as on the SNES.
  kHdSpriteLayer_Hidden = 1 << 21,
  kHdSpriteLayer_Grass = 1 << 22,  // in the colours of the drawn ground
  kHdSpriteLayer_Set = (int)0xff000000,
};

// Colour math of the sprites in one SNES pixel, in the alpha byte. R, G, B are
// the operand: a colour, or a tile of a room as in HdTile_PackShapeOperand.
enum {
  kHdSpriteMath_Subtract = 1,
  kHdSpriteMath_Half = 2,
  kHdSpriteMath_Shape = 4,
  kHdSpriteMath_Picture = 8,  // the operand is what is already below the sprite
  kHdSpriteMath_Self = 16,    // the operand is the sprite itself
  kHdSpriteMath_Clip = 32,    // the colour window makes the sprite black first
  kHdSpriteMath_On = 64,      // palettes 4-7 use the operand
};

enum { kHdSpriteCalcAdr = 0x5800, kHdSpriteCalcBytes = 0x800 };

typedef struct HdSpriteFrameState {
  bool drawable;     // background mode 1, drawn line by line at 1x
  uint8_t inidisp;
  int snes_w;
  int snes_h;
  const uint16_t *vram;
  uint16_t tile_adr1;
  uint16_t tile_adr2;
  const uint16_t *cgram;  // all 256 colours
  // The 64x64 picture that the game calculates (0x800 bytes), or NULL. It counts
  // while video memory holds the same at kHdSpriteCalcAdr.
  const uint8_t *calc;
} HdSpriteFrameState;

typedef struct HdSpriteMathPixel {
  bool clip;
  bool math;            // colour math applies to sprite palettes 4-7
  bool subtract;
  bool half;
  bool sub_hit;         // the operand comes from the subscreen
  bool sub_is_sprite;   // ... and shows the same sprite pixel
  bool sub_is_picture;  // ... and shows the background that is below the sprite
  uint32_t sub_prov;    // HD tile of the subscreen pixel, 0 = none
  uint16_t operand;     // BGR555
} HdSpriteMathPixel;

void HdSprite_SetEnabled(bool enabled);
bool HdSprite_IsEnabled(void);
// Loads `path` when it is needed. NULL or "" leaves all sprites as they are.
void HdSprite_Init(const char *path, const HdShapeOps *ops);
void HdSprite_Destroy(void);

// Hooks of zelda_rtl.c and snes/ppu.c. SyncFrame comes before the first line.
void HdSprite_SyncFrame(const HdSpriteFrameState *state);
bool HdSprite_IsActive(void);
// The palette of the grass around Link (row 1) for a ground of this colour.
void HdSprite_GrassPalette(const uint8_t from[64], const uint8_t tone[3], uint8_t out[64]);
void HdSprite_BeginLine(void);
// One row of a tile, sprites in OAM order. `x` is the buffer position of its
// left pixel. False if the tile is not HD.
bool HdSprite_AddSliver(int x, int tile, int row, int px_left, int px_right,
                        bool hflip, bool vflip, uint8_t palette, uint16_t z);
// A pixel of a sprite without HD covers all sprites after it. False if a sprite
// before it already does.
bool HdSprite_CloseLinePixel(int x);
bool HdSprite_LineHasPixel(int x);
// Where a window or the screen settings show sprites. All other pixels are empty.
// `bg` is the finished line without the HD sprites.
void HdSprite_ShowSpan(int from, int to, const uint16_t *bg);
void HdSprite_SetLineMath(int x, const HdSpriteMathPixel *m);
void HdSprite_CommitLine(int line, int snes_w, int buf_base);

uint32_t HdSprite_PackMath(const HdSpriteMathPixel *m);
// For tests: layer 0..kHdSpriteLayers-1, or -1 for the colour math.
uint32_t HdSprite_GetPixel(int layer, int x, int y);

void HdSprite_GlInit(bool opengl_es);  // after HdTile_GlInit
void HdSprite_GlDestroy(void);
void HdSprite_ResetFrameComposite(void);
bool HdSprite_DidCompositePostXbr(void);
bool HdSprite_GlRenderPostXbr(int fbo_w, int fbo_h);
void HdSprite_GlRender(int drawable_w, int drawable_h,
                       int vp_x, int vp_y, int vp_w, int vp_h);

#ifdef __cplusplus
}
#endif

#endif  // MOONPEARL_HD_SPRITE_LAYER_H
