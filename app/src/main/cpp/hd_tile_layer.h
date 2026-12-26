#ifndef MOONPEARL_HD_TILE_LAYER_H
#define MOONPEARL_HD_TILE_LAYER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
  kHdTileSize = 64,
  kHdTileSubtileSize = 32,
  kHdTileScale = 4,
  kHdTileAtlasGutter = 1,
  kHdTileAtlasStride = kHdTileSize + kHdTileAtlasGutter * 2,  // 66
  kHdTileMaxAtlasDim = 4096,
  kHdTileMaxDecodedBytes = 64 * 1024 * 1024,
  kHdTileMaxEntries = 3072,
  kHdTileMaxMap16Ids = 8,
  kHdTileMaxAnimFrames = 8,
  kHdTileMaxAnimPeriod = 255,
  kHdTileMaxPathLen = 256,
  kHdTileMaxIdLen = 64,
  kHdTileLineBufSize = 512,  // >= kPpuXPixels (256 + 2 * kPpuExtraLeftRight)
};

// Provenance flags packed into the alpha byte of the per-pixel RGBA8 buffer.
enum {
  kHdTileFlag_HFlip = 1,
  kHdTileFlag_VFlip = 2,
  kHdTileFlag_Bg1   = 4,
  kHdTileFlag_Math  = 8,
  // Screen-space continuations of shadows painted into adjacent cliff tiles.
  // Bits 4-5 identify mutually exclusive corner profiles.
  kHdTileFlag_CliffLeft = 16,
  kHdTileFlag_CliffRight = 32,
};

// Color-math operand flags packed into the alpha byte of the per-pixel RGBA8 math buffer.
enum {
  kHdMathFlag_Subtract = 1,
  kHdMathFlag_Half     = 2,
};

typedef enum HdTileSceneGroup {
  kHdScene_None = 0,
  kHdScene_OverworldLightWorld = 1,
  kHdScene_OverworldDarkWorld = 2,
  kHdScene_IndoorLinksHouse = 3,
  kHdScene_Dungeon = 4,
  kHdScene_Other = 5,
} HdTileSceneGroup;

typedef enum HdTileCompositeMode {
  kHdTileComposite_None = 0,
  kHdTileComposite_PostXbr = 1,
  kHdTileComposite_FinalFramebuffer = 2,
} HdTileCompositeMode;

typedef enum HdTileMaterialClass {
  kHdMat_Default = 0,
  kHdMat_Ground = 1,
  kHdMat_Foliage = 2,
  kHdMat_Wall = 3,
} HdTileMaterialClass;

typedef enum HdTileAnimKind {
  kHdAnim_None = 0,
  kHdAnim_Water = 1,
  kHdAnim_Flower = 2,
  kHdAnim_Torch = 3,
} HdTileAnimKind;

typedef struct HdTileLightingParams {
  float harmonize_strength;
  float contact_shadow;
  float material_relief;
  float lamp_strength;
  float lamp_radius;
  float lamp_u;
  float lamp_v;
  float ambient_warmth;
  float post_xbr_mode;
} HdTileLightingParams;

typedef struct HdTileFrameState {
  uint8_t main_mod;
  uint8_t sub_mod;
  uint8_t saved_mod;
  uint8_t is_indoors;
  uint8_t main_tile_theme;
  uint16_t overworld_screen;
  uint16_t cam_x;  // overworld camera in world pixels
  uint16_t cam_y;
  uint16_t dungeon_room;
  uint8_t inidisp;
  int snes_w;
  int snes_h;
  uint8_t has_lamp;
  uint8_t dark_room;
  uint8_t lit_torches;
  uint8_t anim_frame;
  float link_u;
  float link_v;
} HdTileFrameState;

typedef struct HdTileEntry {
  char id[kHdTileMaxIdLen];
  char file[kHdTileMaxPathLen];
  HdTileSceneGroup scene_group;
  bool align_even_only;
  bool repeatable;
  bool alpha_cutout;
  HdTileAnimKind anim_kind;
  uint8_t anim_period;
  uint8_t frame_count;
  char frame_files[kHdTileMaxAnimFrames][kHdTileMaxPathLen];
  uint16_t map16_ids[kHdTileMaxMap16Ids];
  uint8_t map16_count;
  uint16_t map8_words[4];  // [TL, TR, BL, BR]
} HdTileEntry;

typedef struct HdTileMatch {
  uint16_t slot;      // 1-based slot (0 = no match)
  uint8_t origin_x;   // 0 or 1: column of this 8x8 tile within the 2x2 cell
  uint8_t origin_y;   // 0 or 1: row of this 8x8 tile within the 2x2 cell
  uint8_t flags;      // kHdTileFlag_HFlip / kHdTileFlag_VFlip
} HdTileMatch;

typedef struct HdTileMap16Slot {
  uint64_t key;       // (scene_group << 32) | map16_id
  uint16_t slot;      // 1-based
  uint8_t used;
} HdTileMap16Slot;

typedef struct HdTileMap8Slot {
  uint64_t words_key; // packed 4 x uint16 [TL, TR, BL, BR]
  uint8_t scene;
  uint8_t flags;      // kHdTileFlag_HFlip / kHdTileFlag_VFlip
  uint8_t used;
  uint8_t explicit_entry;
  uint16_t slot;      // 1-based
} HdTileMap8Slot;

typedef struct HdTileCornerSlot {
  uint32_t key;       // (scene_group << 16) | tile_word
  uint8_t corner_mask; // bit (cy*2+cx): tile_word can be at corner (cx, cy)
  uint8_t used;
} HdTileCornerSlot;

typedef struct HdTileRegistry {
  int schema_version;
  int scale;
  int tile_size;
  int subtile_size;
  int max_atlas_dim;
  size_t max_decoded_bytes;

  HdTileEntry *entries;
  int entry_count;
  int entry_cap;

  HdTileMap16Slot *map16_table;
  int map16_cap;

  HdTileMap8Slot *map8_table;
  int map8_cap;

  HdTileCornerSlot *corner_table;
  int corner_cap;

  // Fast 1024-bit per-scene filter indexed by (tile_word & 0x3ff).
  uint32_t tile_idx_filter[6][32];
} HdTileRegistry;

// Pure registry & lookup helpers (unit-testable with -DHD_TILE_NO_GL).
void HdTile_RegistryInit(HdTileRegistry *reg);
void HdTile_RegistryFree(HdTileRegistry *reg);
HdTileSceneGroup HdTile_ParseSceneGroup(const char *name);
bool HdTile_ParseAnimKind(const char *name, HdTileAnimKind *out_kind);
int HdTile_TotalAtlasSlots(const HdTileRegistry *reg);
int HdTile_SelectAnimFrameIndex(uint32_t anim_clock, uint8_t frame_count,
                                uint8_t anim_period);
bool HdTile_IsSafeRelativePath(const char *path);
bool HdTile_RegistryAddTile(HdTileRegistry *reg, const HdTileEntry *entry);
bool HdTile_RegistryLoadManifestString(HdTileRegistry *reg, const char *json_text,
                                       char *err_buf, size_t err_size);
bool HdTile_RegistryLoadManifestFile(HdTileRegistry *reg, const char *path,
                                     char *err_buf, size_t err_size);

HdTileSceneGroup HdTile_ClassifyScene(const HdTileFrameState *state);

// Lighting & shader composition helpers (unit-testable with -DHD_TILE_NO_GL).
HdTileCompositeMode HdTile_SelectCompositeMode(bool is_diorama_shader,
                                               int n_pass,
                                               const char *pass0_file,
                                               const char *pass1_file);
HdTileMaterialClass HdTile_ClassifyMaterial(const char *tile_id);
void HdTile_ComputeLightingParams(HdTileSceneGroup scene,
                                  const HdTileFrameState *state,
                                  bool post_xbr_mode,
                                  HdTileLightingParams *out_params);
bool HdTile_FillsBackdrop(uint16_t word);
void HdTile_JoinCrownRows(uint8_t *upper, uint8_t *lower, int atlas_width);
void HdTile_BalanceGround(uint8_t *rgba, const uint8_t *bank, int id);
void HdTile_ComputeTileMeanRgb(const uint8_t *rgba, int width, int height,
                               uint8_t out_rgb[3]);

// Deterministic lookup by (scene_group, map16_id). Returns 1-based slot or 0.
uint16_t HdTile_LookupByMap16(const HdTileRegistry *reg,
                              HdTileSceneGroup scene, uint16_t map16_id);

// Deterministic lookup by (scene_group, [TL, TR, BL, BR] tilemap words).
// Exact entries take precedence; otherwise rigid H/V/HV flipped variants match
// with kHdTileFlag_HFlip / kHdTileFlag_VFlip set.
bool HdTile_LookupByMap8Block(const HdTileRegistry *reg,
                              HdTileSceneGroup scene,
                              uint16_t w_tl, uint16_t w_tr,
                              uint16_t w_bl, uint16_t w_br,
                              HdTileMatch *out_match);

// Light World area (0-63) under tilemap position (tx, ty) for this camera.
// While the screen scrolls to a new area, both areas are visible, but the game
// has already switched its area number.
int HdTile_AreaAtTile(uint16_t cam_x, uint16_t cam_y, int tx, int ty);

// In the desert (areas 0x30, 0x31, 0x38, 0x39) returns the slot with orange
// sand for a block that shows dry grass elsewhere. In areas 0x16 and 0x27
// returns the olive version of the red sanctuary trees. Otherwise returns `slot`.
uint16_t HdTile_DesertVariant(const HdTileRegistry *reg, int overworld_screen,
                              uint16_t slot);

// Resolves the 2x2 cell containing tilemap position (tx, ty) in VRAM.
// Enforces even-aligned Map16 grid for Overworld Light World; allows arbitrary
// alignment (using per-tile candidate corner masks) for Indoors.
bool HdTile_ResolveAtTilemapPos(const HdTileRegistry *reg,
                                HdTileSceneGroup scene,
                                const uint16_t *vram,
                                uint16_t tilemap_adr,
                                bool wider, bool higher,
                                int tx, int ty,
                                uint16_t tile_word,
                                HdTileMatch *out_match);

// Provenance & color-math packing & subpixel UV math.
uint32_t HdTile_PackProvenance(uint16_t slot, uint8_t local_x,
                               uint8_t local_y, uint8_t flags);
void HdTile_UnpackProvenance(uint32_t packed, uint16_t *out_slot,
                             uint8_t *out_local_x, uint8_t *out_local_y,
                             uint8_t *out_flags);
uint32_t HdTile_PackMath(uint8_t r2_5, uint8_t g2_5, uint8_t b2_5,
                         bool subtract, bool half);
void HdTile_UnpackMath(uint32_t packed, uint8_t *out_r2_8, uint8_t *out_g2_8,
                       uint8_t *out_b2_8, uint8_t *out_flags);
bool HdTile_ResolveMathPixel(uint32_t main_prov, uint32_t sub_prov,
                             uint8_t main_layer, bool clip_main,
                             bool math_applies, bool add_subscreen,
                             bool sub_hit, bool subtract_color,
                             bool half_applied, uint16_t main_bgr555,
                             uint16_t operand_bgr555,
                             uint32_t *out_prov, uint32_t *out_math);
void HdTile_ComputeAtlasDims(int tile_count, int tile_size, int gutter,
                             int max_atlas_dim, int *out_cols, int *out_rows,
                             int *out_w, int *out_h);
// Whether the GPU can hold the atlas and the per-tile metadata row.
bool HdTile_FitsTextureLimit(int atlas_w, int atlas_h, int entry_count,
                             int gl_max_texture_size);
void HdTile_ComputeAtlasUv(int slot_0based, int atlas_cols,
                           int atlas_w, int atlas_h,
                           float local_x, float local_y,
                           uint8_t flags, float *out_u, float *out_v);

// Runtime hooks called from zelda3 (zelda_rtl.c / snes/ppu.c / opengl.c).
void HdTile_SetEnabled(bool enabled);
bool HdTile_IsEnabled(void);
void HdTile_SyncFrame(const HdTileFrameState *state);
bool HdTile_IsActive(void);
bool HdTile_FrameHasMath(void);
void HdTile_BeginLine(int line);
void HdTile_ClearLine(int line);
bool HdTile_LookupActiveCell(const uint16_t *vram, uint16_t tilemap_adr,
                             bool wider, bool higher,
                             int tx, int ty, uint16_t tile_word,
                             HdTileMatch *out_match);
bool HdTile_LookupActiveCellForLayer(const uint16_t *vram, uint16_t tilemap_adr,
                                     bool wider, bool higher,
                                     int tx, int ty, uint16_t tile_word,
                                     bool sub, uint8_t layer,
                                     HdTileMatch *out_match);
void HdTile_SetLinePixel(int buf_x, uint32_t packed_prov);
void HdTile_SetLinePixelForScreen(bool sub, int buf_x, uint32_t packed_prov);
void HdTile_ClearLinePixel(int buf_x);
void HdTile_ClearLinePixelForScreen(bool sub, int buf_x);
uint32_t HdTile_GetLinePixelForScreen(bool sub, int buf_x);
uint32_t HdTile_GetLineMathPixel(int buf_x);
void HdTile_ApplyLineMathPixel(int buf_x, uint8_t main_layer,
                               bool clip_main, bool math_applies,
                               bool add_subscreen, bool sub_hit,
                               bool subtract_color, bool half_applied,
                               uint16_t main_bgr555, uint16_t operand_bgr555);
void HdTile_CommitLine(int line, int snes_w, int extra_lr);

// OpenGL ES renderer hooks called from glsl_shader.c / opengl.c.
void HdTile_GlInit(bool opengl_es);
void HdTile_GlDestroy(void);
void HdTile_ResetFrameComposite(void);
bool HdTile_DidCompositePostXbr(void);
bool HdTile_GlRenderPostXbr(int fbo_w, int fbo_h, unsigned int snes_tex,
                            bool is_diorama_shader, int n_pass,
                            const char *pass0_file, const char *pass1_file);
void HdTile_GlRenderWithSnes(int drawable_w, int drawable_h,
                             int vp_x, int vp_y, int vp_w, int vp_h,
                             unsigned int snes_tex);
void HdTile_GlRender(int drawable_w, int drawable_h,
                     int vp_x, int vp_y, int vp_w, int vp_h);

#ifdef __cplusplus
}
#endif

#endif  // MOONPEARL_HD_TILE_LAYER_H
