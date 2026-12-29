#ifndef MOONPEARL_HD_TILE_LAYER_H
#define MOONPEARL_HD_TILE_LAYER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "hd_shape_store.h"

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
  kHdTileMaxEntries = 3072,  // per group
  kHdTileMaxMap16Ids = 8,
  kHdTileMaxAnimFrames = 8,
  kHdTileMaxAnimPeriod = 255,
  kHdTileMaxPathLen = 256,
  kHdTileMaxIdLen = 64,
  kHdTileLineBufSize = 512,  // >= kPpuXPixels (256 + 2 * kPpuExtraLeftRight)
  kHdRoomPaletteColors = 128,
  kHdTextPalettes = 8,  // rows behind those of the rooms, 4 colours each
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
  // The pixel comes from the shape library: `slot` holds the 1-based cell of
  // the shape store in bits 0-11 and the palette row in bits 12-15, local_x/y
  // are 0..7.
  kHdTileFlag_Shape = 64,
  // Only with a shape of the subscreen: the SNES pixel is empty there, but the
  // redrawn outline reaches into it (translucent ice, the light of the lantern).
  kHdTileFlag_Overhang = 16,
  // Only with kHdTileFlag_Shape: bits 2 and 3 of the ground under it (HdTile_Grounds).
  kHdTileFlag_Ground4 = 32,
  kHdTileFlag_Ground8 = 128,
};

// Color-math operand flags packed into the alpha byte of the per-pixel RGBA8 math buffer.
enum {
  kHdMathFlag_Subtract = 1,
  kHdMathFlag_Half     = 2,
  // R, G, B are not a colour but the provenance bytes of a shape on the
  // subscreen. Its H/V flips are in bits 3 and 7 of G.
  kHdMathFlag_Shape    = 4,
  // From this bit on: entry of HdTile_Grounds under that shape, 0 = none.
  kHdMathGroundShift   = 3,
};

typedef enum HdTileSceneGroup {
  kHdScene_None = 0,
  kHdScene_OverworldLightWorld = 1,
  kHdScene_OverworldDarkWorld = 2,
  kHdScene_IndoorLinksHouse = 3,
  kHdScene_Dungeon = 4,
  kHdScene_Other = 5,
  kHdScene_DungeonMap = 6,
} HdTileSceneGroup;

// Only one group of tiles is resident at a time. The byte and entry limits of
// the manifest apply to each group.
typedef enum HdTileGroup {
  kHdTileGroup_None = -1,
  kHdTileGroup_Light = 0,  // light world, indoors and everything else
  kHdTileGroup_Dark = 1,   // overworld_darkworld
  kHdTileGroupCount = 2,
} HdTileGroup;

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
  uint8_t scene_fades;  // the scene below a map is still, or again, on the screen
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
  uint8_t fade_step;    // submodule step of the whirlpool
  uint8_t fade_dir;     // 2: towards white, 0: back
  uint16_t fade_count;  // steps of 1/31 done
  float link_u;
  float link_v;
} HdTileFrameState;

// The game turns its palette white (mirror) or blue (whirlpool) for a moment.
// Drawn tiles do the same: colour + add, at least lo, at most hi.
typedef struct HdTilePaletteEffect {
  bool active;
  float add[3], lo[3], hi[3];
} HdTilePaletteEffect;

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
  int group_count[kHdTileGroupCount];

  // Shape libraries of the rooms and the sprites, empty if the pack has none.
  char room_shapes_file[kHdTileMaxPathLen];
  char sprite_shapes_file[kHdTileMaxPathLen];

  HdTileMap16Slot *map16_table;
  int map16_cap;

  HdTileMap8Slot *map8_table;
  int map8_cap;

  HdTileCornerSlot *corner_table;
  int corner_cap;

  // Fast 1024-bit per-scene filter indexed by (tile_word & 0x3ff).
  uint32_t tile_idx_filter[6][32];
} HdTileRegistry;

typedef enum HdTileDecodeState {
  kHdDecode_Running = 0,
  kHdDecode_Done = 1,
  kHdDecode_Failed = 2,
} HdTileDecodeState;

typedef enum HdTileSwitchStage {
  kHdSwitch_Idle = 0,
  kHdSwitch_Decode,
  kHdSwitch_Alloc,
  kHdSwitch_Upload,
  kHdSwitch_Cancel,
} HdTileSwitchStage;

// What the renderer has to do after a step.
typedef enum HdTileSwitchAction {
  kHdSwitchDo_Nothing = 0,
  kHdSwitchDo_Start,     // decode `target` in the background
  kHdSwitchDo_Abort,     // stop decoding, delete a partial atlas
  kHdSwitchDo_Discard,   // the decoder has ended: free its memory
  kHdSwitchDo_Release,   // delete the old atlas
  kHdSwitchDo_Alloc,     // create the new atlas
  kHdSwitchDo_Upload,    // upload slice `slice`
  kHdSwitchDo_Activate,  // `resident` can be drawn from now on
} HdTileSwitchAction;

typedef struct HdTileSwitch {
  HdTileSwitchStage stage;
  HdTileGroup resident;  // group in the bound atlas
  HdTileGroup target;    // group being loaded
  uint8_t failed;        // bit per group that cannot be loaded
  int slice;
  int slices[kHdTileGroupCount];
} HdTileSwitch;

// Creates and fills the atlas on the GPU. `release` must accept a missing atlas.
typedef struct HdTileAtlasOps {
  void (*release)(void);
  bool (*alloc)(int cols, int width, int height, const uint8_t *meta, int entries);
  void (*upload)(int width, int y, int rows, const uint8_t *rgba);
  HdShapeOps rooms;  // the cells of the rooms' shape library
} HdTileAtlasOps;

// Returns RGBA pixels from malloc, or NULL. Called on the decoder thread.
typedef uint8_t *(*HdTileImageLoader)(const char *path, int *width, int *height);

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

// Splits the manifest: one registry with its own slot numbers per group.
bool HdTile_LoadManifestGroups(HdTileRegistry regs[kHdTileGroupCount], const char *path,
                               char *err_buf, size_t err_size);

void HdTile_GetPaletteEffect(const HdTileFrameState *state, const uint16_t *cgram,
                             HdTilePaletteEffect *out);
void HdTile_MatchMountainColours(int overworld_screen, const HdTilePaletteEffect *effect,
                                 const uint16_t *cgram, uint8_t *rgba);
// Longest wait for the graphics of a new scene, 1500 ms from the start.
void HdTile_SetMaxWait(int ms);
HdTileSceneGroup HdTile_ClassifyScene(const HdTileFrameState *state);

HdTileGroup HdTile_GroupOfScene(HdTileSceneGroup scene);
// Group this frame needs. `current` is the loaded or loading group. Rooms keep
// it: apart from Link's house they only use the shape library.
HdTileGroup HdTile_WantedGroup(const HdTileFrameState *state, HdTileSceneGroup scene,
                               HdTileGroup current);
// Atlas size of a registry. False if it is empty or exceeds a limit.
bool HdTile_AtlasLayout(const HdTileRegistry *reg, int gl_max_texture_size,
                        int *out_cols, int *out_w, int *out_h);

void HdTile_SwitchInit(HdTileSwitch *s);
// Advances by one frame. `decode` only matters after kHdSwitchDo_Start.
HdTileSwitchAction HdTile_SwitchStep(HdTileSwitch *s, HdTileGroup wanted,
                                     HdTileDecodeState decode);
// Gives up `target` after a failed kHdSwitchDo_Alloc.
void HdTile_SwitchFail(HdTileSwitch *s);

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

// Finds the ground that goes on under the furniture at (tx, ty). `word` returns
// false outside of the room, `kind` the HdShape_Ground of a tilemap word. `border`:
// the tile is the border of a carpet, which lies on the ground outside of it.
enum { kHdRoomGrounds = 15 };
typedef bool (*HdRoomWordFn)(void *ctx, int tx, int ty, uint16_t *out_word);
typedef int (*HdRoomKindFn)(void *ctx, uint16_t word);
bool HdRoom_FindGround(HdRoomWordFn word, HdRoomKindFn kind, void *ctx, int tx, int ty, bool border,
                       uint16_t *out_word);
// Things in a row, one behind the other (barrels): the map leaves out the foot of all but
// the front one, the top of the next covers it. For a top at (tx, ty) with another one
// behind it returns the foot, which belongs between that top and the ground.
bool HdRoom_FindBehind(HdRoomWordFn word, HdRoomKindFn kind, void *ctx, int tx, int ty, uint16_t *out_word);
// Slot and flips of the grounds used so far in this frame. From bit 8 of the flips on: the
// entry under this one, 0 = none.
int HdTile_Grounds(uint16_t out[kHdRoomGrounds][2]);

// In the desert (areas 0x30, 0x31, 0x38, 0x39) returns the slot with orange
// sand for a block that shows dry grass elsewhere. In areas 0x16 and 0x27
// returns the olive version of the red sanctuary trees. Otherwise returns `slot`.
uint16_t HdTile_DesertVariant(const HdTileRegistry *reg, int overworld_screen,
                              uint16_t slot);

// Dark world counterpart: the slot for `area` (0x40-0x7f), or 0 to keep the
// original graphics. Death Mountain only shows tiles listed for it (its moving
// tiles use another sheet); other areas fall back to `slot`.
uint16_t HdTile_DarkVariant(const HdTileRegistry *reg, int area, uint16_t slot);

// Dark Death Mountain and the pyramid add a layer (lava, sky, meadow) to the
// backdrop only. An HD tile that fills the backdrop must not receive it.
bool HdTile_SkipsBackdropMath(int overworld_screen, uint8_t main_layer, uint32_t main_prov);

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

// Shape library of the rooms. A key is FNV-1a-64 over the 64 colour indices of
// the smallest of the four mirrored versions of an 8x8 tile.
// `out_flags` receives the kHdTileFlag_HFlip/VFlip that turn the shape into the tile.
uint64_t HdRoom_ShapeKey(const uint8_t indices[64], uint8_t *out_flags);
void HdRoom_PaletteRgba(const uint16_t *cgram, uint8_t out[kHdRoomPaletteColors * 4]);

// Provenance & color-math packing & subpixel UV math.
uint32_t HdTile_PackProvenance(uint16_t slot, uint8_t local_x,
                               uint8_t local_y, uint8_t flags);
void HdTile_UnpackProvenance(uint32_t packed, uint16_t *out_slot,
                             uint8_t *out_local_x, uint8_t *out_local_y,
                             uint8_t *out_flags);
uint32_t HdTile_PackMath(uint8_t r2_5, uint8_t g2_5, uint8_t b2_5,
                         bool subtract, bool half);
// Math operand for a subscreen pixel that comes from the shape library.
uint32_t HdTile_PackShapeOperand(uint32_t sub_prov, bool subtract, bool half);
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

// Cells of the atlas for the whole world, for its map. `words`: 512 x 512 tilemap words,
// `out`: 256 x 256 blocks, 0 or (cell + 1) << 2 | flips. False if the tiles of that
// world are not loaded. The rules are the same as on the screen.
bool HdTile_WorldCells(bool dark, const uint16_t *words, uint32_t *out);

// Runtime hooks called from zelda3 (zelda_rtl.c / snes/ppu.c / opengl.c).
void HdTile_SetEnabled(bool enabled);
bool HdTile_IsEnabled(void);
void HdTile_SyncFrame(const HdTileFrameState *state);
// Call after HdTile_SyncFrame and before the first line: recognizes the
// background tiles in VRAM (from `tile_adr`) and takes the palette.
void HdTile_SyncGraphics(const uint16_t *vram, uint16_t tile_adr, uint16_t text_adr,
                         const uint16_t *cgram);
// Tile of the text layer (BG3), only behind the inventory and the dungeon map.
bool HdTile_LookupTextCell(uint16_t tile_word, HdTileMatch *out_match);
// The colour of the drawn ground below Link, for the blades of grass in front of him.
bool HdTile_GroundTone(uint8_t out_rgb[3]);
void HdTile_StepTone(float tone[3], bool known, const uint8_t mean[3]);
bool HdTile_RoomShapesReady(void);
bool HdTile_IsActive(void);
bool HdTile_FrameHasMath(void);
void HdTile_BeginLine(int line);
void HdTile_ClearLine(int line);
// The fixed colour of the math, which counts where the subscreen is empty.
void HdTile_SetMathBackdrop(uint16_t bgr555);
void HdTile_GetMathBackdrop(float out_rgb[3]);
// Whether the redrawn shape of `slot` (from a lookup) has something to show in
// this pixel of the tile. x and y are 0..7 as they lie on the screen.
bool HdTile_ShapeReaches(uint16_t slot, int x, int y, uint8_t flags);
bool HdTile_LookupActiveCell(const uint16_t *vram, uint16_t tilemap_adr,
                             bool wider, bool higher,
                             int tx, int ty, uint16_t tile_word,
                             HdTileMatch *out_match);
// False for a layer that never shows map tiles in `scene` (0 = BG1, 1 = BG2).
bool HdTile_LayerHasTiles(HdTileSceneGroup scene, uint8_t layer);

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

// Group loader behind HdTile_GlInit. `root` must outlive it. HdTile_SyncFrame
// drives it and calls `ops`; nothing is loaded before the first frame.
bool HdTile_GroupsInit(const char *root, int gl_max_texture_size,
                       HdTileImageLoader loader, const HdTileAtlasOps *ops);
void HdTile_GroupsDestroy(void);
HdTileGroup HdTile_ResidentGroup(void);
// Path of the sprites' shape library, or "" without one.
const char *HdTile_SpriteShapesPath(void);

// OpenGL ES renderer hooks called from glsl_shader.c / opengl.c.
void HdTile_GlInit(bool opengl_es);
void HdTile_GlDestroy(void);
void HdTile_ResetFrameComposite(void);
// Cells and palette of the rooms, for sprites that blend with a room. 0 = none.
void HdTile_GlShapeTextures(unsigned int *out_cells, unsigned int *out_palette);
bool HdTile_DidCompositePostXbr(void);
// Texture of the drawn tiles of the resident group: cells of 66 texels, `cols` in a row.
bool HdTile_GlAtlas(unsigned int *out_tex, int *out_cols);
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
