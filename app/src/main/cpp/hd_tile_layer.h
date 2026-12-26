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
  kHdTileMaxEntries = 3072,  // per group
  kHdTileMaxMap16Ids = 8,
  kHdTileMaxAnimFrames = 8,
  kHdTileMaxAnimPeriod = 255,
  kHdTileMaxPathLen = 256,
  kHdTileMaxIdLen = 64,
  kHdTileLineBufSize = 512,  // >= kPpuXPixels (256 + 2 * kPpuExtraLeftRight)
  kHdRoomShapeSize = 32,     // one 8x8 tile in the shape library
  kHdRoomMaxShapes = 4095,   // 12 bits in the provenance
  kHdRoomTiles = 512,        // background tiles of a room in VRAM
  kHdRoomPaletteColors = 128,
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
  // The pixel comes from the shape library: `slot` holds the 1-based shape in
  // bits 0-11 and the palette row in bits 12-14, local_x/y are 0..7.
  kHdTileFlag_Shape = 64,
};

// Color-math operand flags packed into the alpha byte of the per-pixel RGBA8 math buffer.
enum {
  kHdMathFlag_Subtract = 1,
  kHdMathFlag_Half     = 2,
  // R, G, B are not a colour but the provenance bytes of a shape on the
  // subscreen. Its H/V flips are in bits 3 and 7 of G.
  kHdMathFlag_Shape    = 4,
};

typedef enum HdTileSceneGroup {
  kHdScene_None = 0,
  kHdScene_OverworldLightWorld = 1,
  kHdScene_OverworldDarkWorld = 2,
  kHdScene_IndoorLinksHouse = 3,
  kHdScene_Dungeon = 4,
  kHdScene_Other = 5,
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
  int group_count[kHdTileGroupCount];

  // Shape library of the rooms, empty if the pack has none.
  char room_shapes_file[kHdTileMaxPathLen];
  char room_shapes_keys[kHdTileMaxPathLen];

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
  // The same for the shape library of the rooms.
  void (*rooms_release)(void);
  bool (*rooms_alloc)(int width, int height);
  void (*rooms_upload)(int width, int y, int rows, const uint8_t *rgba);
} HdTileAtlasOps;

// Index of the shape library, sorted by key.
typedef struct HdRoomShapes {
  uint64_t *keys;
  int count;
  int cols;
} HdRoomShapes;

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
void HdRoom_UnpackTile(const uint16_t words[16], uint8_t out_indices[64]);
// `out_flags` receives the kHdTileFlag_HFlip/VFlip that turn the shape into the tile.
uint64_t HdRoom_ShapeKey(const uint8_t indices[64], uint8_t *out_flags);
bool HdRoom_ParseKeys(const uint8_t *data, size_t size, HdRoomShapes *out);
void HdRoom_FreeShapes(HdRoomShapes *shapes);
void HdRoom_SheetSize(const HdRoomShapes *shapes, int *out_w, int *out_h);
int HdRoom_FindShape(const HdRoomShapes *shapes, uint64_t key);  // 1-based, 0 = none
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

// Runtime hooks called from zelda3 (zelda_rtl.c / snes/ppu.c / opengl.c).
void HdTile_SetEnabled(bool enabled);
bool HdTile_IsEnabled(void);
void HdTile_SyncFrame(const HdTileFrameState *state);
// Call after HdTile_SyncFrame and before the first line: recognizes the
// background tiles in VRAM (from `tile_adr`) and takes the palette.
void HdTile_SyncGraphics(const uint16_t *vram, uint16_t tile_adr, const uint16_t *cgram);
bool HdTile_RoomShapesReady(void);
bool HdTile_IsActive(void);
bool HdTile_FrameHasMath(void);
void HdTile_BeginLine(int line);
void HdTile_ClearLine(int line);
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
