// Host unit tests for hd_tile_layer.c (manifest loading & validation, Map16 &
// 2x2 Map8 lookup, flip/palette/priority/scene-group isolation, alignment rules,
// tilemap wraparound, provenance packing, atlas dimensions, and subpixel UV math).
//
// Compile & run (from moonpearl/):
//   cc -std=c11 -Wall -Wextra -Werror -DHD_TILE_NO_GL -Iapp/src/main/cpp -Iexternal/zelda3 \
//     app/src/main/cpp/hd_tile_layer.c app/src/main/cpp/hd_shape_store.c \
//     app/src/test/cpp/hd_tile_layer_test.c -lm -lpthread \
//     -o /tmp/hd_tile_layer_test && /tmp/hd_tile_layer_test

#define _POSIX_C_SOURCE 200809L  // nanosleep, getpid
#include "hd_tile_layer.h"
#include "hd_shape_test_util.h"

#include <assert.h>
#include <math.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

static void AssertNear(float actual, float expected, float eps, const char *label) {
  if (fabsf(actual - expected) > eps) {
    fprintf(stderr, "FAIL %s: expected %.6f, got %.6f\n", label, expected, actual);
    assert(0);
  }
}

static void WriteTilemap(uint16_t *vram, uint16_t adr, bool wider, bool higher,
                         int tx, int ty, uint16_t word) {
  tx &= wider ? 0x3f : 0x1f;
  ty &= higher ? 0x3f : 0x1f;
  int addr = (int)adr + ((ty & 0x1f) << 5) + (tx & 0x1f);
  if (tx & 0x20) addr += 0x400;
  if (ty & 0x20) addr += wider ? 0x800 : 0x400;
  vram[addr & 0x7fff] = word;
}

static void TestLoadBundledManifestAndLookups(void) {
  HdTileRegistry reg;
  HdTile_RegistryInit(&reg);
  char err[192] = {0};
  bool ok = HdTile_RegistryLoadManifestFile(
      &reg, "app/src/main/assets/hd-pack/manifest.json", err, sizeof(err));
  if (!ok) {
    fprintf(stderr, "Manifest load failed: %s\n", err);
    assert(ok);
  }
  assert(reg.entry_count > 0);
  for (int id = 929; id <= 932; id++) {
    uint16_t slot = HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, id);
    assert(slot && strncmp(reg.entries[slot - 1].id, "ow_bank_canopy_", 15) == 0);
  }

  // Eastern bank, bridge paving and the last tuft before the bridge. Test the actual VRAM words as well as the IDs.
  const uint16_t bank[][5] = {
    {823,  0x5998, 0x5988, 0x14aa, 0x5998},
    {1569, 0x487c, 0x087a, 0x1988, 0x487c},
    {596,  0x088e, 0x884f, 0x08a5, 0x084f},
    {898,  0x599b, 0x08aa, 0x08aa, 0x08aa},
    {669,  0x08aa, 0x198a, 0x08aa, 0x199a},
    {266,  0x08aa, 0x1988, 0x08aa, 0x1998},
    {821,  0x08aa, 0x08aa, 0x1988, 0x08aa},
    {1566, 0x14aa, 0x1988, 0x1988, 0x5998},
    {1567, 0x1998, 0x08aa, 0x08aa, 0x48b8},
    {877,  0x15a8, 0x15a9, 0x15b8, 0x15b9},
    {570, 0x4852, 0x4847, 0x4863, 0x4874},
    {924, 0x884e, 0x48b5, 0x084e, 0x488e},
    {1157, 0x192d, 0x190f, 0x9d04, 0x9d05},
    {1215, 0x590f, 0x590f, 0xdd05, 0xdd04},
    {1208, 0x1d42, 0x1d02, 0x1d04, 0x1d05},
    {1209, 0x5d02, 0x1d42, 0x5d05, 0x5d04},
    {270, 0x088b, 0x488b, 0x488b, 0x08aa},
    {934, 0x487c, 0x087a, 0x14aa, 0x487c},
    {935, 0x1988, 0x14aa, 0x1998, 0x1988},
    {941, 0x1989, 0x198a, 0x1999, 0x199a},
    {1230, 0x487c, 0x087a, 0x14bd, 0x487c},
    {1525, 0x086b, 0x1998, 0x087b, 0x086b},
    {1541, 0x1d42, 0x1d42, 0x1d52, 0x1d73},
    {1238, 0x08aa, 0x08aa, 0x08aa, 0x8cfd},
    {1239, 0x08aa, 0x08aa, 0x0d0e, 0x0d0e},
    {1240, 0x08aa, 0x08aa, 0x0cfd, 0x08aa},
    {1243, 0x08aa, 0x0d0e, 0x08aa, 0x0d0e},
    {1244, 0x0d0e, 0x08aa, 0x0d0e, 0x08aa},
    {1245, 0x08aa, 0x4cfd, 0x08aa, 0x08aa},
    {1246, 0x0d0e, 0x0d0e, 0x08aa, 0x08aa},
    {1247, 0xccfd, 0x08aa, 0x08aa, 0x08aa},
    {1534, 0x1d42, 0x1d42, 0x1d04, 0x1d04},
    {1529, 0x5d65, 0x5d12, 0x5d7e, 0x1d64},
    {1530, 0x14bf, 0x14bc, 0x1d74, 0x5d74},
    {1531, 0x14bc, 0x14bc, 0x1d74, 0x5d74},
    {1532, 0x14bc, 0x14bc, 0x5d43, 0x5d01},
    {1558, 0x1d12, 0x1d65, 0x5d64, 0x1d7e},
    {1107, 0x1d20, 0x1d71, 0x1d34, 0x1d31},
    {1115, 0x1d6f, 0x1d62, 0x1d70, 0x1d71},
    {1124, 0x1d42, 0x1d20, 0x1d42, 0x1d34},
    {1149, 0x1d20, 0x1d71, 0x1d7a, 0x1d31},
    {1234, 0x1d71, 0x5d20, 0x5d31, 0x5d7a},
    {1535, 0x5d7e, 0x3d64, 0x1d42, 0x3d42},
    {1536, 0x3d44, 0x3d47, 0x3d42, 0x3d42},
    {1537, 0x3d3d, 0x3d3d, 0x3d1d, 0x3d1d},
    {1538, 0x1d42, 0x3d42, 0x5d73, 0x3d52},
    {1539, 0x3d42, 0x3d42, 0x3d52, 0x3d41},
    {1540, 0x3d1d, 0x3d1d, 0x3d7c, 0x7d7c},
    {1542, 0x5d7f, 0x3d61, 0x5d65, 0x5d75},
    {1543, 0x3d61, 0x3d46, 0x1d71, 0x1d72},
    {1544, 0x3d7d, 0x7d7d, 0x3945, 0x7945},
    {1545, 0x1d71, 0x1d25, 0x1d31, 0x1d78},
    {1546, 0x1955, 0x5955, 0x1935, 0x5935},
    {1550, 0x1d22, 0x5d22, 0x1d14, 0x5d14},
    {1552, 0x1d14, 0x5d14, 0x1d14, 0x5d14},
    {1555, 0x1d24, 0x5d24, 0x1d32, 0x5d32},
    {1559, 0x7d47, 0x3d44, 0x3d42, 0x3d42},
    {1560, 0x7d64, 0x1d7e, 0x3d42, 0x1d42},
    {1561, 0x3d42, 0x3d42, 0x7d41, 0x7d52},
    {1562, 0x3d42, 0x1d42, 0x7d52, 0x1d73},
    {1563, 0x7d46, 0x7d61, 0x5d72, 0x1d71},
    {1564, 0x7d61, 0x1d7f, 0x1d75, 0x1d65},
    {1565, 0x5d25, 0x1d71, 0x5d78, 0x1d31},
    {3518, 0x0d1e, 0x090c, 0x4d1e, 0x090c},
    {3519, 0x090c, 0x090c, 0x090c, 0x090c},
    {3520, 0x090c, 0x4d1e, 0x090c, 0x0d1e},
    {3521, 0x3d7d, 0x7d7d, 0x4d1e, 0x090c},
    {3522, 0x3d7d, 0x7d7d, 0x090c, 0x090c},
    {3523, 0x3d7d, 0x7d7d, 0x090c, 0x0d1e},
    {1137, 0x190f, 0x1d18, 0x190f, 0x1d28},
    {1138, 0x5d18, 0x190f, 0x5d28, 0x190f},
    {1153, 0x190f, 0x1d19, 0x190f, 0x1d28},
    {1155, 0x5d19, 0x190f, 0x5d28, 0x190f},
    {1232, 0x3d42, 0x1d42, 0x3d52, 0x1d52},
    {1233, 0x1d42, 0x1d42, 0x1d52, 0x5d52},
    {1222, 0x5d20, 0x1d42, 0x5d34, 0x1d42},
    {1227, 0x5d62, 0x5d6f, 0x1d71, 0x5d70},
    {1250, 0x8cfd, 0x0cfd, 0x4cfd, 0xccfd},
    {1121, 0x5d62, 0x1d61, 0x1d71, 0x1d71},
    {1229, 0x1d61, 0x1d62, 0x5d71, 0x1d71},
    {1140, 0x1d42, 0x1d42, 0x1d2f, 0x1d52},
    {1547, 0x1d42, 0x1d42, 0x1d52, 0x5d2f},
    {1533, 0x0d2e, 0x0d0e, 0x0d2e, 0x0d0e},
    {1548, 0x0d2e, 0x0d0e, 0x0d0e, 0x0d0e},
    {1557, 0x0d0f, 0x4d1f, 0x0d0f, 0x0d1f},
    {900,  0x08aa, 0x199b, 0x08aa, 0x08aa},
    {1133, 0x198a, 0x1989, 0x199a, 0x1999},
    {1553, 0x7034, 0x5033, 0x7001, 0x7000},
    {1554, 0x484c, 0x484c, 0x5038, 0x087d},
    {1549, 0x4d1f, 0x0d0f, 0x0d1f, 0x0d0f},
    {1551, 0x0d1c, 0x0d0e, 0x0d1c, 0x0d0e},
    {1556, 0x0d1c, 0x0d0e, 0x0d1c, 0x4d1f},
    {1568, 0x0d0e, 0x0d0e, 0x0d1f, 0x0d0e},
  };
  for (size_t i = 0; i < sizeof(bank) / sizeof(bank[0]); i++) {
    const uint16_t *b = bank[i];
    HdTileMatch match;
    assert(HdTile_LookupByMap8Block(&reg, kHdScene_OverworldLightWorld,
                                   b[1], b[2], b[3], b[4], &match));
    assert(match.slot == HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, b[0]));
    assert(match.flags == 0);
  }

  // Map16 lookup in Light World vs Dark World vs Indoors
  uint16_t s_grass = HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, 52);
  uint16_t s_bush = HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, 54);
  uint16_t s_dirt = HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, 198);
  assert(s_grass > 0 && strcmp(reg.entries[s_grass - 1].id, "ow_grass") == 0);
  assert(s_bush > 0 && strcmp(reg.entries[s_bush - 1].id, "ow_bush") == 0);
  assert(s_dirt > 0 && strcmp(reg.entries[s_dirt - 1].id, "ow_dirt") == 0);
  assert(HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, 9999) == 0);
  // The dark world has a tile of its own for the same block.
  uint16_t dark = HdTile_LookupByMap16(&reg, kHdScene_OverworldDarkWorld, 52);
  assert(dark != 0);
  assert(dark != HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, 52));
  assert(strcmp(reg.entries[dark - 1].id, "dw_m16_0052") == 0);
  assert(HdTile_LookupByMap16(&reg, kHdScene_IndoorLinksHouse, 52) == 0);
  assert(HdTile_LookupByMap16(&reg, kHdScene_Dungeon, 52) == 0);
  // Full 0x104 room grid lookup (14x11 = 154 cells starting at map16_id 10000)
  assert(HdTile_LookupByMap16(&reg, kHdScene_IndoorLinksHouse, 10000) > 0);
  assert(HdTile_LookupByMap16(&reg, kHdScene_IndoorLinksHouse, 10153) > 0);

  // Palette and priority mismatch MUST miss.
  assert(!HdTile_LookupByMap8Block(&reg, kHdScene_OverworldLightWorld,
                                   0x0caa, 0x08aa, 0x08aa, 0x08aa, NULL));  // wrong palette
  assert(!HdTile_LookupByMap8Block(&reg, kHdScene_OverworldLightWorld,
                                   0x28aa, 0x08aa, 0x08aa, 0x08aa, NULL));  // wrong priority

  // Scene isolation on 2x2 word lookup.
  HdTileMatch dark_match;
  assert(HdTile_LookupByMap8Block(&reg, kHdScene_OverworldDarkWorld,
                                  0x08aa, 0x08aa, 0x08aa, 0x08aa, &dark_match));
  assert(dark_match.slot == dark);
  assert(!HdTile_LookupByMap8Block(&reg, kHdScene_Dungeon,
                                   0x0d28, 0x4d28, 0x0d38, 0x4d38, NULL));
  assert(!HdTile_LookupByMap8Block(&reg, kHdScene_OverworldLightWorld,
                                   0x0d28, 0x4d28, 0x0d38, 0x4d38, NULL));

  HdTileMatch m_pot;
  assert(HdTile_LookupByMap8Block(&reg, kHdScene_IndoorLinksHouse,
                                  0x0d28, 0x4d28, 0x0d38, 0x4d38, &m_pot));
  assert(strcmp(reg.entries[m_pot.slot - 1].id, "in_pot") == 0 && m_pot.flags == 0);

  HdTile_RegistryFree(&reg);
}

static void TestAutoFlipVariantsAndPrecedence(void) {
  HdTileRegistry reg;
  HdTile_RegistryInit(&reg);
  HdTileEntry e;
  memset(&e, 0, sizeof(e));
  strcpy(e.id, "synth_corner");
  strcpy(e.file, "tiles/overworld/synth.png");
  e.scene_group = kHdScene_OverworldLightWorld;
  e.align_even_only = true;
  e.map8_words[0] = 0x0101;
  e.map8_words[1] = 0x0102;
  e.map8_words[2] = 0x0103;
  e.map8_words[3] = 0x0104;
  assert(HdTile_RegistryAddTile(&reg, &e));

  HdTileMatch m;
  assert(HdTile_LookupByMap8Block(&reg, kHdScene_OverworldLightWorld,
                                  0x0101, 0x0102, 0x0103, 0x0104, &m));
  assert(m.slot == 1 && m.flags == 0);

  // H-flip
  assert(HdTile_LookupByMap8Block(&reg, kHdScene_OverworldLightWorld,
                                  0x4102, 0x4101, 0x4104, 0x4103, &m));
  assert(m.slot == 1 && m.flags == kHdTileFlag_HFlip);

  // V-flip
  assert(HdTile_LookupByMap8Block(&reg, kHdScene_OverworldLightWorld,
                                  0x8103, 0x8104, 0x8101, 0x8102, &m));
  assert(m.slot == 1 && m.flags == kHdTileFlag_VFlip);

  // HV-flip
  assert(HdTile_LookupByMap8Block(&reg, kHdScene_OverworldLightWorld,
                                  0xc104, 0xc103, 0xc102, 0xc101, &m));
  assert(m.slot == 1 && m.flags == (kHdTileFlag_HFlip | kHdTileFlag_VFlip));

  // Adding explicit H-flipped tile later overrides auto-flip with flags == 0.
  HdTileEntry eh = e;
  strcpy(eh.id, "synth_corner_h");
  strcpy(eh.file, "tiles/overworld/synth_h.png");
  eh.map8_words[0] = 0x4102;
  eh.map8_words[1] = 0x4101;
  eh.map8_words[2] = 0x4104;
  eh.map8_words[3] = 0x4103;
  assert(HdTile_RegistryAddTile(&reg, &eh));
  assert(HdTile_LookupByMap8Block(&reg, kHdScene_OverworldLightWorld,
                                  0x4102, 0x4101, 0x4104, 0x4103, &m));
  assert(m.slot == 2 && m.flags == 0);

  // Adding duplicate ID fails cleanly.
  assert(!HdTile_RegistryAddTile(&reg, &e));

  HdTile_RegistryFree(&reg);
}

static void TestManifestValidationRejections(void) {
  HdTileRegistry reg;
  HdTile_RegistryInit(&reg);
  char err[128];

  const char *bad_scale =
      "{\"schema_version\":1,\"scale\":2,\"tile_size\":64,\"subtile_size\":32,"
      "\"max_atlas_dimension\":2048,\"max_total_decoded_bytes\":16777216,\"terrain_tiles\":[]}";
  assert(!HdTile_RegistryLoadManifestString(&reg, bad_scale, err, sizeof(err)));

  const char *bad_path =
      "{\"schema_version\":1,\"scale\":4,\"tile_size\":64,\"subtile_size\":32,"
      "\"max_atlas_dimension\":2048,\"max_total_decoded_bytes\":16777216,"
      "\"terrain_tiles\":[{\"id\":\"x\",\"file\":\"../evil.png\","
      "\"scene_group\":\"overworld_lightworld\",\"map16_ids\":[1],"
      "\"map8_words\":[\"0x0001\",\"0x0002\",\"0x0003\",\"0x0004\"],"
      "\"repeatable\":false,\"alpha_cutout\":false}]}";
  assert(!HdTile_RegistryLoadManifestString(&reg, bad_path, err, sizeof(err)));

  const char *bad_word =
      "{\"schema_version\":1,\"scale\":4,\"tile_size\":64,\"subtile_size\":32,"
      "\"max_atlas_dimension\":2048,\"max_total_decoded_bytes\":16777216,"
      "\"terrain_tiles\":[{\"id\":\"x\",\"file\":\"tiles/a.png\","
      "\"scene_group\":\"overworld_lightworld\",\"map16_ids\":[1],"
      "\"map8_words\":[\"0xZZZZ\",\"0x0002\",\"0x0003\",\"0x0004\"],"
      "\"repeatable\":false,\"alpha_cutout\":false}]}";
  assert(!HdTile_RegistryLoadManifestString(&reg, bad_word, err, sizeof(err)));

  assert(!HdTile_IsSafeRelativePath("/abs.png"));
  assert(!HdTile_IsSafeRelativePath("a\\b.png"));
  assert(!HdTile_IsSafeRelativePath("a/../b.png"));
  assert(HdTile_IsSafeRelativePath("tiles/overworld/ow_grass.png"));
}

static void TestSceneClassification(void) {
  HdTileFrameState fs;
  memset(&fs, 0, sizeof(fs));
  fs.main_mod = 9;
  fs.main_tile_theme = 0x20;
  fs.overworld_screen = 0x1e;
  fs.inidisp = 0x0f;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_OverworldLightWorld);

  // Dark World must never classify as Light World.
  fs.overworld_screen = 0x40;
  fs.main_tile_theme = 0x21;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_OverworldDarkWorld);
  fs.overworld_screen = 0x5a;
  fs.main_tile_theme = 0x20;  // even if theme happens to differ
  assert(HdTile_ClassifyScene(&fs) == kHdScene_OverworldDarkWorld);
  // Death Mountain and the pyramid pick their tiles per area (TestDarkVariants).
  static const uint8_t own_layer[] = {0x43, 0x45, 0x47, 0x5b};
  for (int i = 0; i < 4; i++) {
    fs.overworld_screen = own_layer[i];
    assert(HdTile_ClassifyScene(&fs) == kHdScene_OverworldDarkWorld);
  }

  // Special Overworld area >= 0x80.
  fs.overworld_screen = 0x80;
  fs.main_tile_theme = 0x20;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_Other);
  fs.main_mod = 11;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_Other);
  fs.main_mod = 9;
  fs.overworld_screen = 0x88;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_Other);

  // Title, file selection, story, the Triforce and the names of the ending use the library.
  static const uint8_t screens[] = {0, 1, 2, 3, 4, 20, 25};
  for (int i = 0; i < 7; i++) {
    fs.main_mod = screens[i];
    assert(HdTile_ClassifyScene(&fs) == kHdScene_Other);
  }
  fs.main_mod = 26;
  fs.sub_mod = 34;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_Other);
  fs.sub_mod = 1;
  fs.overworld_screen = 0x1b;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_OverworldLightWorld);
  fs.is_indoors = 1;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_Dungeon);
  fs.sub_mod = 0;
  fs.main_mod = 5;  // a saved game loads behind a dark screen
  assert(HdTile_ClassifyScene(&fs) == kHdScene_None);

  // Indoors Link's House (0x104) vs Dungeon (0x002).
  fs.main_mod = 7;
  fs.is_indoors = 1;
  fs.dungeon_room = 0x104;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_IndoorLinksHouse);
  fs.dungeon_room = 0x002;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_Dungeon);

  // Maps disable terrain; the inventory and dialogue over the light world keep it.
  fs.main_mod = 14;
  fs.sub_mod = 1;
  fs.saved_mod = 9;
  fs.is_indoors = 0;
  fs.overworld_screen = 0x2c;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_OverworldLightWorld);
  fs.sub_mod = 3;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_DungeonMap);
  fs.sub_mod = 7;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_None);
  // While the screen fades for a map, the place is still there.
  fs.scene_fades = 1;
  for (int sub = 3; sub <= 10; sub++) {
    fs.sub_mod = (uint8_t)sub;
    assert(HdTile_ClassifyScene(&fs) == kHdScene_OverworldLightWorld);
  }
  fs.scene_fades = 0;
  fs.sub_mod = 2;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_OverworldLightWorld);
  // The circle at a door, a victory and the end of the game keep the place, too.
  for (int mod = 15; mod <= 24; mod++) {
    if (mod == 20) continue;
    fs.main_mod = (uint8_t)mod;
    fs.is_indoors = 0;
    assert(HdTile_ClassifyScene(&fs) == kHdScene_OverworldLightWorld);
    fs.is_indoors = 1;
    assert(HdTile_ClassifyScene(&fs) == kHdScene_Dungeon);
  }
}

static void WriteOverworldBlock(const HdTileRegistry *reg, uint16_t *vram, int x, int y, int id) {
  uint16_t slot = HdTile_LookupByMap16(reg, kHdScene_OverworldLightWorld, id);
  assert(slot);
  const HdTileEntry *entry = &reg->entries[slot - 1];
  for (int i = 0; i < 4; i++)
    WriteTilemap(vram, 0, true, true, x + (i & 1), y + (i >> 1), entry->map8_words[i]);
}

static void TestTurretFlanks(void) {
  HdTileRegistry reg;
  HdTile_RegistryInit(&reg);
  assert(HdTile_RegistryLoadManifestFile(
      &reg, "app/src/main/assets/hd-pack/manifest.json", NULL, 0));
  uint16_t *vram = calloc(0x8000, sizeof(uint16_t));
  assert(vram);
  for (int side = 0; side < 2; side++) {
    int flank = side ? 1143 : 1141;
    WriteOverworldBlock(&reg, vram, 0, 0, flank);
    for (int bend = 0; bend < 2; bend++) {
      WriteOverworldBlock(&reg, vram, 0, 62, bend ? (side ? 1183 : 1156) : 1163);
      for (int j = 0; j < 4; j++) {
        HdTileMatch match;
        int x = j & 1, y = j >> 1;
        assert(HdTile_ResolveAtTilemapPos(&reg, kHdScene_OverworldLightWorld,
            vram, 0, true, true, x, y, vram[y * 32 + x], &match));
        int expected = bend && x == side ? (side ? 1547 : 1140) : flank;
        assert(match.slot == HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, expected));
        assert(match.origin_x == x && match.origin_y == y);
      }
    }
  }
  free(vram);
  HdTile_RegistryFree(&reg);
}

static void TestParapetEnds(void) {
  HdTileRegistry reg;
  HdTile_RegistryInit(&reg);
  assert(HdTile_RegistryLoadManifestFile(
      &reg, "app/src/main/assets/hd-pack/manifest.json", NULL, 0));
  uint16_t *vram = calloc(0x8000, sizeof(uint16_t));
  assert(vram);
  // Wall block, block below, expected block. Elsewhere nothing changes.
  static const int cases[][3] = {
    {1111, 1117, 1184}, {1112, 1117, 1184}, {1111, 1120, 1253}, {1112, 1120, 1253},
    {1111, 1116, 1111}, {1112, 1118, 1112}, {1112, 1119, 1112}, {1232, 1120, 1232},
    // The basin shadow ends above open floor and continues below a coping.
    {1135, 1136, 4135}, {1135, 1135, 1135}, {1135, 1182, 1135},
    {1208, 1135, 4208}, {1208, 1136, 1208}, {1534, 1135, 4534}, {1534, 1136, 1534},
  };
  for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
    // The second position reads the lower block across the tilemap wrap.
    for (int row = 0; row <= 62; row += 62) {
      WriteOverworldBlock(&reg, vram, 0, row, cases[i][0]);
      WriteOverworldBlock(&reg, vram, 0, (row + 2) & 63, cases[i][1]);
      for (int j = 0; j < 4; j++) {
        HdTileMatch match;
        const uint16_t *words = reg.entries[HdTile_LookupByMap16(&reg,
            kHdScene_OverworldLightWorld, cases[i][0]) - 1].map8_words;
        assert(HdTile_ResolveAtTilemapPos(&reg, kHdScene_OverworldLightWorld,
            vram, 0, true, true, j & 1, row + (j >> 1), words[j], &match));
        assert(match.slot == HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, cases[i][2]));
        assert(match.origin_x == (j & 1) && match.origin_y == (j >> 1));
      }
    }
  }
  // The tower shadow on the path begins softly below the open path only.
  static const int shade[][2] = {{1197, 4533}, {1533, 1533}, {1545, 1533}};
  for (int i = 0; i < 3; i++) {
    HdTileMatch match;
    WriteOverworldBlock(&reg, vram, 0, 4, shade[i][0]);
    WriteOverworldBlock(&reg, vram, 0, 6, 1533);
    assert(HdTile_ResolveAtTilemapPos(&reg, kHdScene_OverworldLightWorld, vram, 0, true, true, 0, 6, 0x0d2e, &match));
    assert(match.slot == HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, (uint16_t)shade[i][1]));
  }
  // Cliff edges end in black rings next to the chasm (632) and in rock elsewhere (52 is grass).
  static const int edges[] = {262, 325, 357, 358, 435, 498, 562, 563, 564, 656};
  for (size_t i = 0; i < sizeof(edges) / sizeof(edges[0]); i++)
    for (int chasm = 0; chasm < 2; chasm++) {
      HdTileMatch match;
      for (int y = 8; y < 14; y += 2)
        for (int x = 0; x < 6; x += 2) WriteOverworldBlock(&reg, vram, x, y, chasm && y == 8 ? 632 : 52);
      WriteOverworldBlock(&reg, vram, 2, 10, edges[i]);
      const uint16_t *words = reg.entries[HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, (uint16_t)edges[i]) - 1].map8_words;
      assert(HdTile_ResolveAtTilemapPos(&reg, kHdScene_OverworldLightWorld, vram, 0, true, true, 2, 10, words[0], &match));
      assert(match.slot == HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, (uint16_t)(edges[i] + (chasm ? 44000 : 0))));
    }
  free(vram);
  HdTile_RegistryFree(&reg);
}

static void TestAreaAtTile(void) {
  // Middle of the desert, then the scroll from area 0x3a to 0x39: tiles left
  // of world column 128 belong to the desert, those right of it do not.
  assert(HdTile_AreaAtTile(577, 3794, (577 / 8) & 63, (3794 / 8) & 63) == 0x39);
  for (int cam = 768; cam <= 1024; cam += 8)
    for (int t = cam / 8 - 8; t < cam / 8 + 40; t++) {
      assert(HdTile_AreaAtTile(cam, 3808, t & 63, 20) == (t < 128 ? 0x39 : 0x3a));
      assert(HdTile_AreaAtTile(cam, 3808, t, 20) == (t < 128 ? 0x39 : 0x3a));
    }
  // North to south across world row 384 and at the edges of the world.
  assert(HdTile_AreaAtTile(300, 2960, 40, 383 & 63) == 0x28);
  assert(HdTile_AreaAtTile(300, 2960, 40, 384 & 63) == 0x30);
  assert(HdTile_AreaAtTile(0, 3700, 60, 20) == 0x38);
  assert(HdTile_AreaAtTile(3840, 0, 2, 62) == 0x07);
}

static void TestDesertVariants(void) {
  HdTileRegistry reg;
  HdTile_RegistryInit(&reg);
  assert(HdTile_RegistryLoadManifestFile(
      &reg, "app/src/main/assets/hd-pack/manifest.json", NULL, 0));
  static const int desert[] = {0x30, 0x31, 0x38, 0x39};
  static const int meadow[] = {0x0f, 0x17, 0x2f, 0x32, 0x3a, 0x3f, 0x70, 0x79};
  // Sand edge, bush, cliff shadow: the map words find the meadow tile, only
  // the desert areas swap it. Plain sand has no second version.
  static const int ids[] = {1764, 1834, 1431, 1767};
  int found = 0;
  for (int i = 0; i < reg.entry_count; i++)
    if (reg.entries[i].map16_count && reg.entries[i].map16_ids[0] >= 20000 &&
        reg.entries[i].map16_ids[0] < 24000) {
      // Every variant belongs to an unmirrored block that its map words find.
      uint16_t base = HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld,
                                           reg.entries[i].map16_ids[0] - 20000);
      assert(base);
      const uint16_t *w = reg.entries[base - 1].map8_words;
      HdTileMatch match;
      assert(HdTile_LookupByMap8Block(&reg, kHdScene_OverworldLightWorld, w[0], w[1], w[2], w[3], &match));
      assert(match.slot == base && !match.flags);
      assert(HdTile_DesertVariant(&reg, 0x31, base) == i + 1);
      assert(HdTile_DesertVariant(&reg, 0x3a, base) == base);
      found++;
    }
  assert(found == 102);
  for (int k = 0; k < 4; k++) {
    uint16_t slot = HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, ids[k]);
    uint16_t orange = HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, 20000 + ids[k]);
    assert(slot && !orange == (k == 3));
    for (int i = 0; i < 4; i++)
      assert(HdTile_DesertVariant(&reg, desert[i], slot) == (orange ? orange : slot));
    for (int i = 0; i < 8; i++)
      assert(HdTile_DesertVariant(&reg, meadow[i], slot) == slot);
  }
  assert(HdTile_DesertVariant(&reg, 0x30, 0) == 0);
  // The trees are red at the sanctuary (0x13) and olive in 0x16 and 0x27.
  int olive = 0;
  for (int i = 0; i < reg.entry_count; i++)
    if (reg.entries[i].map16_count && reg.entries[i].map16_ids[0] >= 24000 &&
        reg.entries[i].map16_ids[0] < 28000) {
      uint16_t base = HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld,
                                           reg.entries[i].map16_ids[0] - 24000);
      assert(base);
      const uint16_t *w = reg.entries[base - 1].map8_words;
      HdTileMatch match;
      assert(HdTile_LookupByMap8Block(&reg, kHdScene_OverworldLightWorld, w[0], w[1], w[2], w[3], &match));
      assert(match.slot == base && !match.flags);
      assert(HdTile_DesertVariant(&reg, 0x16, base) == i + 1);
      assert(HdTile_DesertVariant(&reg, 0x27, base) == i + 1);
      assert(HdTile_DesertVariant(&reg, 0x13, base) == base);
      assert(HdTile_DesertVariant(&reg, 0x31, base) == base);
      olive++;
    }
  assert(olive == 16);
  // Area 0x21 draws a jar with the map words of the mountain boulder.
  uint16_t boulder = HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, 516);
  uint16_t jar = HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, 40516);
  HdTileMatch top;
  assert(boulder && jar && boulder != jar);
  assert(HdTile_LookupByMap8Block(&reg, kHdScene_OverworldLightWorld,
                                  0x0956, 0x4956, 0x0966, 0x4966, &top));
  assert(top.slot == boulder);
  assert(HdTile_DesertVariant(&reg, 0x21, boulder) == jar);
  assert(HdTile_DesertVariant(&reg, 0x04, boulder) == boulder);
  // Dry meadow keeps its olive ground in area 0x27.
  uint16_t meadow_slot = HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, 1764);
  assert(HdTile_DesertVariant(&reg, 0x27, meadow_slot) == meadow_slot);
  HdTile_RegistryFree(&reg);
}

static void AddDarkTile(HdTileRegistry *reg, const char *id, uint16_t word,
                        uint16_t map16, uint16_t second) {
  HdTileEntry e;
  memset(&e, 0, sizeof(e));
  snprintf(e.id, sizeof(e.id), "%s", id);
  snprintf(e.file, sizeof(e.file), "tiles/%s.png", id);
  e.scene_group = kHdScene_OverworldDarkWorld;
  e.map16_ids[0] = map16;
  e.map16_ids[1] = second;
  e.map16_count = second ? 2 : 1;
  for (int i = 0; i < 4; i++) e.map8_words[i] = (uint16_t)(word + i);
  assert(HdTile_RegistryAddTile(reg, &e));
}

static void TestDarkVariants(void) {
  HdTileRegistry reg;
  HdTile_RegistryInit(&reg);
  AddDarkTile(&reg, "ground", 0x100, 52, 0);
  AddDarkTile(&reg, "ground_mountain", 0x100, 28052, 0);
  AddDarkTile(&reg, "tree", 0x110, 869, 0);
  AddDarkTile(&reg, "tree_pyramid", 0x110, 32869, 0);
  AddDarkTile(&reg, "tree_golden", 0x110, 36869, 0);
  AddDarkTile(&reg, "boulder", 0x120, 545, 28545);  // only on the mountain
  AddDarkTile(&reg, "event", 0x130, 31530, 0);      // no version elsewhere
  AddDarkTile(&reg, "water", 0x1c0, 291, 0);        // moving, other sheet there
  static const uint8_t mountain[] = {0x43, 0x44, 0x4b, 0x4c, 0x45, 0x46, 0x4d, 0x4e, 0x47};
  for (int i = 0; i < 9; i++) {
    static const uint16_t want[] = {0, 2, 2, 0, 0, 0, 6, 7, 0};
    for (uint16_t slot = 0; slot < 9; slot++)
      if (slot < 4 || slot > 5) assert(HdTile_DarkVariant(&reg, mountain[i], slot) == want[slot]);
  }
  static const uint8_t pyramid[] = {0x5b, 0x5c, 0x63, 0x64};
  for (int i = 0; i < 4; i++) {
    assert(HdTile_DarkVariant(&reg, pyramid[i], 1) == 1);
    assert(HdTile_DarkVariant(&reg, pyramid[i], 3) == 4);
    assert(HdTile_DarkVariant(&reg, pyramid[i], 7) == 0);
    assert(HdTile_DarkVariant(&reg, pyramid[i], 8) == 8);
  }
  assert(HdTile_DarkVariant(&reg, 0x67, 3) == 5 && HdTile_DarkVariant(&reg, 0x67, 1) == 1);
  assert(HdTile_DarkVariant(&reg, 0x58, 3) == 3 && HdTile_DarkVariant(&reg, 0x58, 1) == 1);
  assert(HdTile_DarkVariant(&reg, 0x58, 7) == 0 && HdTile_DarkVariant(&reg, 0x58, 0) == 0);
  HdTile_RegistryFree(&reg);

  // In the pack every version belongs to a block that its map words find.
  HdTile_RegistryInit(&reg);
  assert(HdTile_RegistryLoadManifestFile(
      &reg, "app/src/main/assets/hd-pack/manifest.json", NULL, 0));
  for (int i = 0; i < reg.entry_count; i++) {
    const HdTileEntry *e = &reg.entries[i];
    if (e->scene_group != kHdScene_OverworldDarkWorld || !e->map16_count) continue;
    int id = e->map16_ids[e->map16_count - 1];
    if (id < 28000) continue;
    const uint16_t *w = e->map8_words;
    int area = id < 32000 ? 0x43 : id < 36000 ? 0x5b : 0x67;
    HdTileMatch match;
    assert(HdTile_LookupByMap8Block(&reg, kHdScene_OverworldDarkWorld, w[0], w[1], w[2], w[3], &match));
    assert(!match.flags && HdTile_DarkVariant(&reg, area, match.slot) == i + 1);
    uint16_t elsewhere = HdTile_DarkVariant(&reg, 0x40, match.slot);
    assert(!elsewhere || reg.entries[elsewhere - 1].map16_ids[0] < 28000);
  }
  HdTile_RegistryFree(&reg);

  // The layer behind the ground is only added to the bare backdrop.
  assert(HdTile_SkipsBackdropMath(0x43, 5, 1u) && HdTile_SkipsBackdropMath(0x5b, 5, 1u));
  assert(!HdTile_SkipsBackdropMath(0x43, 5, 0u) && !HdTile_SkipsBackdropMath(0x43, 1, 1u));
  assert(!HdTile_SkipsBackdropMath(0x70, 5, 1u) && !HdTile_SkipsBackdropMath(0x67, 5, 1u));
}

static void TestWallEdges(void) {
  const int row = 4 * kHdTileSize;
  uint8_t *tile = malloc(kHdTileSize * row);
  uint8_t *open = malloc(kHdTileSize * row);
  assert(tile && open);
  // Shadow on the basin floor: full on top, gone at the open lower edge.
  for (int i = 0; i < kHdTileSize * kHdTileSize; i++) {
    memcpy(tile + 4 * i, (uint8_t[]){39, 110, 128, 255}, 4);
    memcpy(open + 4 * i, tile + 4 * i, 4);
  }
  HdTile_BalanceGround(tile, NULL, 1135);
  HdTile_BalanceGround(open, NULL, 4135);
  assert(!memcmp(tile, open, 16 * row));
  assert(tile[63 * row + 1] < 90);
  assert(open[63 * row + 1] >= 109);
  assert(!memcmp(open + 63 * row, open + 63 * row + 4 * 63, 3));
  // Outer corner: the shadow beside the wall (240) meets the turn (1025).
  static const uint8_t meadow[] = {138, 179, 85, 255};
  for (int i = 0; i < kHdTileSize * kHdTileSize; i++) {
    memcpy(tile + 4 * i, meadow, 4);
    memcpy(open + 4 * i, meadow, 4);
  }
  HdTile_BalanceGround(tile, NULL, 240);
  HdTile_BalanceGround(open, NULL, 1025);
  for (int x = 0; x < kHdTileSize; x++)
    for (int c = 0; c < 3; c++)
      assert(abs(tile[4 * x + c] - open[63 * row + 4 * x + c]) <= 3);
  // The coping at the opening (1161) moves up by two pixels.
  for (int i = 0; i < kHdTileSize * kHdTileSize; i++)
    memset(tile + 4 * i, i / kHdTileSize == 34 ? 40 : 200, 3);
  HdTile_BalanceGround(tile, NULL, 1161);
  assert(tile[32 * row] == 40 && tile[34 * row] == 200);
  free(tile);
  free(open);
}

static void TestCliffContinuations(void) {
  HdTileRegistry reg;
  HdTile_RegistryInit(&reg);
  assert(HdTile_RegistryLoadManifestFile(
      &reg, "app/src/main/assets/hd-pack/manifest.json", NULL, 0));
  uint16_t *vram = calloc(0x8000, sizeof(uint16_t));
  assert(vram);
  // The two sides of the narrow path and the diagonal below the sand cliff.
  const struct { int above, left, ground, flags; } cases[] = {
    {629, 630, 158, kHdTileFlag_CliffLeft},
    {685, 159, 380, kHdTileFlag_CliffRight},
    {599, 599, 198, 0},
    {599, 198, 198, 0},
    {198, 599, 198, 0},
    {198, 383, 198, 0},
    {204, 198, 198, 0},
    {52, 52, 158, 0}, {52, 52, 380, 0}, {198, 198, 198, 0},
  };
  for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
    WriteOverworldBlock(&reg, vram, 0, 62, cases[i].above);
    WriteOverworldBlock(&reg, vram, 62, 0, cases[i].left);
    WriteOverworldBlock(&reg, vram, 0, 0, cases[i].ground);
    for (int j = 0; j < 4; j++) {
      HdTileMatch match;
      int x = j & 1, y = j >> 1;
      assert(HdTile_ResolveAtTilemapPos(&reg, kHdScene_OverworldLightWorld, vram,
                                       0, true, true, x, y, vram[y * 32 + x], &match));
      assert(match.flags == cases[i].flags);
    }
  }
  // No extra triangle on the plain sand at the foot of the sloped end.
  WriteOverworldBlock(&reg, vram, 0, 62, 204);
  WriteOverworldBlock(&reg, vram, 2, 62, 599);
  HdTileMatch corner;
  assert(HdTile_ResolveAtTilemapPos(&reg, kHdScene_OverworldLightWorld, vram,
                                   0, true, true, 0, 0, vram[0], &corner));
  assert(corner.flags == 0);
  free(vram);
  HdTile_RegistryFree(&reg);
}

static void TestVramAlignmentAndWraparound(void) {
  HdTileRegistry reg;
  HdTile_RegistryInit(&reg);
  assert(HdTile_RegistryLoadManifestFile(
      &reg, "app/src/main/assets/hd-pack/manifest.json", NULL, 0));

  uint16_t *vram = (uint16_t *)calloc(0x8000, sizeof(uint16_t));
  assert(vram != NULL);
  const uint16_t tm = 0x0000;

  // Overworld even-aligned ow_bush at (4, 6).
  WriteTilemap(vram, tm, true, true, 4, 6, 0x1980);
  WriteTilemap(vram, tm, true, true, 5, 6, 0x5980);
  WriteTilemap(vram, tm, true, true, 4, 7, 0x1990);
  WriteTilemap(vram, tm, true, true, 5, 7, 0x5990);

  HdTileMatch m;
  assert(HdTile_ResolveAtTilemapPos(&reg, kHdScene_OverworldLightWorld, vram, tm,
                                    true, true, 5, 7, 0x5990, &m));
  assert(strcmp(reg.entries[m.slot - 1].id, "ow_bush") == 0);
  assert(m.origin_x == 1 && m.origin_y == 1 && m.flags == 0);

  // Shifted odd-aligned ow_bush at (11, 10) must NOT match on Overworld!
  WriteTilemap(vram, tm, true, true, 11, 10, 0x1980);
  WriteTilemap(vram, tm, true, true, 12, 10, 0x5980);
  WriteTilemap(vram, tm, true, true, 11, 11, 0x1990);
  WriteTilemap(vram, tm, true, true, 12, 11, 0x5990);
  assert(!HdTile_ResolveAtTilemapPos(&reg, kHdScene_OverworldLightWorld, vram, tm,
                                     true, true, 11, 10, 0x1980, &m));

  // Indoor Link's House odd-aligned in_pot at (3, 5) MUST match with exact origin!
  WriteTilemap(vram, tm, true, true, 3, 5, 0x0d28);
  WriteTilemap(vram, tm, true, true, 4, 5, 0x4d28);
  WriteTilemap(vram, tm, true, true, 3, 6, 0x0d38);
  WriteTilemap(vram, tm, true, true, 4, 6, 0x4d38);
  assert(HdTile_ResolveAtTilemapPos(&reg, kHdScene_IndoorLinksHouse, vram, tm,
                                    true, true, 4, 6, 0x4d38, &m));
  assert(strcmp(reg.entries[m.slot - 1].id, "in_pot") == 0);
  assert(m.origin_x == 1 && m.origin_y == 1 && m.flags == 0);

  // 32x32 wraparound check for indoor pot pedestal at (31, 31) wrapping to (0, 0).
  memset(vram, 0, 0x8000 * sizeof(uint16_t));
  WriteTilemap(vram, tm, false, false, 31, 31, 0x0d0e);
  WriteTilemap(vram, tm, false, false, 0, 31, 0x4d0e);
  WriteTilemap(vram, tm, false, false, 31, 0, 0x0d1e);
  WriteTilemap(vram, tm, false, false, 0, 0, 0x4d1e);
  assert(HdTile_ResolveAtTilemapPos(&reg, kHdScene_IndoorLinksHouse, vram, tm,
                                    false, false, 0, 0, 0x4d1e, &m));
  assert(strcmp(reg.entries[m.slot - 1].id, "in_pot_pedestal") == 0);
  assert(m.origin_x == 1 && m.origin_y == 1);

  free(vram);
  HdTile_RegistryFree(&reg);
}

static void TestProvenanceAndAtlasUvMath(void) {
  assert(HdTile_PackProvenance(0, 7, 9, kHdTileFlag_HFlip) == 0u);

  uint32_t packed = HdTile_PackProvenance(305, 13, 6, kHdTileFlag_HFlip | kHdTileFlag_Bg1);
  uint16_t slot = 0;
  uint8_t lx = 0, ly = 0, flags = 0;
  HdTile_UnpackProvenance(packed, &slot, &lx, &ly, &flags);
  assert(slot == 305 && lx == 13 && ly == 6 &&
         flags == (kHdTileFlag_HFlip | kHdTileFlag_Bg1));

  // Atlas dims for 18 tiles with 64px tile + 1px gutter = 66px stride -> 5x4 grid = 330x264.
  int cols = 0, rows = 0, aw = 0, ah = 0;
  HdTile_ComputeAtlasDims(18, kHdTileSize, kHdTileAtlasGutter, 2048,
                          &cols, &rows, &aw, &ah);
  assert(cols == 5 && rows == 4 && aw == 330 && ah == 264);

  // UV math stays strictly within [gutter, gutter+64] inside cell (col=1, row=2 -> slot 11).
  float u = 0.0f, v = 0.0f;
  HdTile_ComputeAtlasUv(11, cols, aw, ah, 0.0f, 0.0f, 0, &u, &v);
  AssertNear(u, (66.0f + 1.0f) / 330.0f, 1e-6f, "uv min u");
  AssertNear(v, (132.0f + 1.0f) / 264.0f, 1e-6f, "uv min v");

  HdTile_ComputeAtlasUv(11, cols, aw, ah, 16.0f, 16.0f, 0, &u, &v);
  AssertNear(u, (66.0f + 65.0f) / 330.0f, 1e-6f, "uv max u");
  AssertNear(v, (132.0f + 65.0f) / 264.0f, 1e-6f, "uv max v");

  // H/V flip mirrors smoothly inside the same cell without bleeding into neighbor slots.
  HdTile_ComputeAtlasUv(11, cols, aw, ah, 4.0f, 12.0f,
                        kHdTileFlag_HFlip | kHdTileFlag_VFlip, &u, &v);
  AssertNear(u, (66.0f + 1.0f + 48.0f) / 330.0f, 1e-6f, "uv hvflip u");
  AssertNear(v, (132.0f + 1.0f + 16.0f) / 264.0f, 1e-6f, "uv hvflip v");
}

static void TestForceBlankDisablesRuntime(void) {
  HdTileFrameState fs;
  memset(&fs, 0, sizeof(fs));
  fs.main_mod = 9;
  fs.main_tile_theme = 0x20;
  fs.overworld_screen = 0x2c;
  fs.inidisp = 0x8f;  // force blank bit set
  fs.snes_w = 396;
  fs.snes_h = 224;
  HdTile_SyncFrame(&fs);
  assert(!HdTile_IsActive());

  fs.inidisp = 0x00;  // brightness 0
  HdTile_SyncFrame(&fs);
  assert(!HdTile_IsActive());
}

static void TestCompositeModeSelection(void) {
  // Multi-pass Diorama HD (3 passes: xbr -> lighting -> present) selects PostXbr.
  assert(HdTile_SelectCompositeMode(true, 3,
                                    "../xbr-lv2/shaders/xbr-lv2.glsl",
                                    "../diorama/lighting.glsl") ==
         kHdTileComposite_PostXbr);
  // Multi-pass Diorama (2 passes: xbr -> lighting) selects PostXbr.
  assert(HdTile_SelectCompositeMode(true, 2,
                                    "../xbr-lv2/shaders/xbr-lv2.glsl",
                                    "lighting.glsl") ==
         kHdTileComposite_PostXbr);
  // Non-Diorama shader or single-pass shader or sharp pixels falls back cleanly.
  assert(HdTile_SelectCompositeMode(false, 3,
                                    "../xbr-lv2/shaders/xbr-lv2.glsl",
                                    "../diorama/lighting.glsl") ==
         kHdTileComposite_FinalFramebuffer);
  assert(HdTile_SelectCompositeMode(true, 1,
                                    "../xbr-lv2/shaders/xbr-lv2.glsl",
                                    NULL) ==
         kHdTileComposite_FinalFramebuffer);
  assert(HdTile_SelectCompositeMode(true, 2,
                                    "sharp-bilinear.glsl",
                                    "lighting.glsl") ==
         kHdTileComposite_FinalFramebuffer);
  assert(HdTile_SelectCompositeMode(false, 0, NULL, NULL) ==
         kHdTileComposite_FinalFramebuffer);
}

static void TestMaterialAndTileMeanHelpers(void) {
  assert(HdTile_ClassifyMaterial("ow_grass") == kHdMat_Ground);
  assert(HdTile_ClassifyMaterial("ow_dirt_pebble") == kHdMat_Ground);
  assert(HdTile_ClassifyMaterial("ow_path_tl") == kHdMat_Ground);
  assert(HdTile_ClassifyMaterial("in_wood_floor") == kHdMat_Ground);
  assert(HdTile_ClassifyMaterial("ow_bush") == kHdMat_Foliage);
  assert(HdTile_ClassifyMaterial("ow_bush_cut") == kHdMat_Ground);
  assert(HdTile_ClassifyMaterial("ow_water") == kHdMat_Ground);
  assert(HdTile_ClassifyMaterial("in_pot") == kHdMat_Wall);
  assert(HdTile_ClassifyMaterial("in_pot_pedestal") == kHdMat_Ground);
  assert(HdTile_ClassifyMaterial("in_chest_closed") == kHdMat_Wall);
  assert(HdTile_ClassifyMaterial("in_chest_open") == kHdMat_Wall);
  assert(HdTile_ClassifyMaterial("in_torch_lit") == kHdMat_Wall);
  assert(HdTile_ClassifyMaterial("dungeon_switch_up") == kHdMat_Ground);
  assert(HdTile_ClassifyMaterial("dungeon_switch_down") == kHdMat_Ground);
  assert(HdTile_ClassifyMaterial("in_wall_top") == kHdMat_Wall);
  assert(HdTile_ClassifyMaterial("in_wall_bot") == kHdMat_Wall);
  assert(HdTile_ClassifyMaterial("mystery_prop") == kHdMat_Default);

  // Alpha-cutout pixels (a < 128) must be excluded from tile mean RGB.
  uint8_t px[4 * 4] = {
    100, 150,  50, 255,
    140, 190,  90, 255,
    255, 255, 255,   0,
      0,   0,   0,  64,
  };
  uint8_t mean[3] = {0};
  HdTile_ComputeTileMeanRgb(px, 2, 2, mean);
  assert(mean[0] == 120 && mean[1] == 170 && mean[2] == 70);

  // All-transparent fallback returns neutral mid-gray.
  uint8_t empty[4] = {255, 0, 0, 0};
  HdTile_ComputeTileMeanRgb(empty, 1, 1, mean);
  assert(mean[0] == 128 && mean[1] == 128 && mean[2] == 128);
}

static void TestLightingParamsAndLifecycle(void) {
  HdTileFrameState fs;
  memset(&fs, 0, sizeof(fs));
  fs.link_u = 0.42f;
  fs.link_v = 0.58f;
  fs.anim_frame = 10;

  HdTileLightingParams ow_post, ow_fb, ind, dng;
  HdTile_ComputeLightingParams(kHdScene_OverworldLightWorld, &fs, true, &ow_post);
  assert(ow_post.harmonize_strength == 0.0f);
  assert(ow_post.contact_shadow == 0.0f);
  assert(ow_post.material_relief > 0.0f);
  assert(ow_post.lamp_strength == 0.0f);
  assert(ow_post.ambient_warmth == 0.0f);
  assert(ow_post.post_xbr_mode == 1.0f);

  HdTile_ComputeLightingParams(kHdScene_OverworldLightWorld, &fs, false, &ow_fb);
  assert(ow_fb.post_xbr_mode == 0.0f);
  assert(ow_fb.ambient_warmth == 0.0f);
  assert(ow_fb.contact_shadow == 0.0f);

  HdTile_ComputeLightingParams(kHdScene_IndoorLinksHouse, &fs, true, &ind);
  assert(ind.lamp_strength >= 0.06f && ind.lamp_strength <= 0.18f);
  AssertNear(ind.lamp_u, 0.42f, 1e-5f, "indoor lamp_u");
  AssertNear(ind.lamp_v, 0.58f, 1e-5f, "indoor lamp_v");
  assert(ind.contact_shadow == 0.0f);

  // Other rooms show the game's own colours, lit torches or not.
  fs.dark_room = 1;
  fs.lit_torches = 2;
  HdTile_ComputeLightingParams(kHdScene_Dungeon, &fs, true, &dng);
  assert(dng.harmonize_strength == 0.0f && dng.contact_shadow == 0.0f && dng.material_relief == 0.0f);
  assert(dng.lamp_strength == 0.0f && dng.ambient_warmth == 0.0f);

  // Extreme Link coordinates clamp gracefully.
  fs.link_u = -3.0f;
  fs.link_v = 5.0f;
  HdTile_ComputeLightingParams(kHdScene_IndoorLinksHouse, &fs, true, &ind);
  AssertNear(ind.lamp_u, -0.25f, 1e-5f, "clamped lamp_u");
  AssertNear(ind.lamp_v, 1.25f, 1e-5f, "clamped lamp_v");

  // Reset composite lifecycle hook starts false and resets cleanly.
  HdTile_ResetFrameComposite();
  assert(!HdTile_DidCompositePostXbr());
}

static void TestEnableDisableToggleAndSync(void) {
  assert(HdTile_IsEnabled());
  HdTile_SetEnabled(false);
  assert(!HdTile_IsEnabled());
  assert(!HdTile_IsActive());

  HdTileFrameState fs;
  memset(&fs, 0, sizeof(fs));
  fs.main_mod = 9;
  fs.main_tile_theme = 0x20;
  fs.overworld_screen = 0x2c;
  fs.inidisp = 0x0f;
  fs.snes_w = 256;
  fs.snes_h = 224;
  HdTile_SyncFrame(&fs);
  assert(!HdTile_IsActive());

  HdTile_SetEnabled(true);
  assert(HdTile_IsEnabled());
}

static void TestAnimationsAndDynamicPropTransitions(void) {
  HdTileRegistry reg;
  HdTile_RegistryInit(&reg);
  assert(HdTile_RegistryLoadManifestFile(
      &reg, "app/src/main/assets/hd-pack/manifest.json", NULL, 0));

  // Verify animation metadata parsed from bundled manifest.
  HdTileAnimKind ak = kHdAnim_None;
  assert(HdTile_ParseAnimKind("none", &ak) && ak == kHdAnim_None);
  assert(HdTile_ParseAnimKind("water", &ak) && ak == kHdAnim_Water);
  assert(HdTile_ParseAnimKind("flower", &ak) && ak == kHdAnim_Flower);
  assert(HdTile_ParseAnimKind("torch", &ak) && ak == kHdAnim_Torch);
  assert(!HdTile_ParseAnimKind("invalid_anim", &ak));

  uint16_t s_water = HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, 717);
  assert(s_water > 0);
  assert(reg.entries[s_water - 1].anim_period == 16);
  assert(reg.entries[s_water - 1].frame_count == 4);
  // Water cycles its frames without the per-block glint, which would outline
  // the animated blocks between still ones.
  assert(reg.entries[s_water - 1].anim_kind == kHdAnim_None);
  uint16_t s_shallow = HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, 711);
  assert(s_shallow > 0);
  assert(reg.entries[s_shallow - 1].anim_kind == kHdAnim_None);
  assert(reg.entries[s_shallow - 1].frame_count == 4);

  // Frame index cycling in lockstep with anim_clock.
  assert(HdTile_SelectAnimFrameIndex(0, 4, 16) == 0);
  assert(HdTile_SelectAnimFrameIndex(15, 4, 16) == 0);
  assert(HdTile_SelectAnimFrameIndex(16, 4, 16) == 1);
  assert(HdTile_SelectAnimFrameIndex(32, 4, 16) == 2);
  assert(HdTile_SelectAnimFrameIndex(48, 4, 16) == 3);
  assert(HdTile_SelectAnimFrameIndex(64, 4, 16) == 0);
  assert(HdTile_SelectAnimFrameIndex(100, 1, 16) == 0);

  // Verify map16=377 right path border (unflipped 0x08ba variant).
  HdTileMatch m;
  assert(HdTile_LookupByMap8Block(&reg, kHdScene_OverworldLightWorld,
                                  0x08ba, 0x488e, 0x08ba, 0x488e, &m));
  assert(strcmp(reg.entries[m.slot - 1].id, "ow_m16_0377") == 0);

  // Simulate live VRAM dynamic prop transitions (zero stale cache!):
  uint16_t *vram = (uint16_t *)calloc(0x8000, sizeof(uint16_t));
  assert(vram != NULL);
  const uint16_t tm = 0x0000;

  // 1) Overworld bush -> cut bush immediately on VRAM update.
  WriteTilemap(vram, tm, true, true, 8, 8, 0x1980);
  WriteTilemap(vram, tm, true, true, 9, 8, 0x5980);
  WriteTilemap(vram, tm, true, true, 8, 9, 0x1990);
  WriteTilemap(vram, tm, true, true, 9, 9, 0x5990);
  assert(HdTile_ResolveAtTilemapPos(&reg, kHdScene_OverworldLightWorld, vram, tm,
                                    true, true, 8, 8, 0x1980, &m));
  assert(strcmp(reg.entries[m.slot - 1].id, "ow_bush") == 0);

  WriteTilemap(vram, tm, true, true, 8, 8, 0x198f);
  WriteTilemap(vram, tm, true, true, 9, 8, 0x598f);
  WriteTilemap(vram, tm, true, true, 8, 9, 0x199f);
  WriteTilemap(vram, tm, true, true, 9, 9, 0x599f);
  assert(HdTile_ResolveAtTilemapPos(&reg, kHdScene_OverworldLightWorld, vram, tm,
                                    true, true, 8, 8, 0x198f, &m));
  assert(strcmp(reg.entries[m.slot - 1].id, "ow_bush_cut") == 0);

  // 2) Link's House pot -> empty stone pedestal immediately on VRAM update.
  WriteTilemap(vram, tm, true, true, 5, 7, 0x0d28);
  WriteTilemap(vram, tm, true, true, 6, 7, 0x4d28);
  WriteTilemap(vram, tm, true, true, 5, 8, 0x0d38);
  WriteTilemap(vram, tm, true, true, 6, 8, 0x4d38);
  assert(HdTile_ResolveAtTilemapPos(&reg, kHdScene_IndoorLinksHouse, vram, tm,
                                    true, true, 5, 7, 0x0d28, &m));
  assert(strcmp(reg.entries[m.slot - 1].id, "in_pot") == 0);

  WriteTilemap(vram, tm, true, true, 5, 7, 0x0d0e);
  WriteTilemap(vram, tm, true, true, 6, 7, 0x4d0e);
  WriteTilemap(vram, tm, true, true, 5, 8, 0x0d1e);
  WriteTilemap(vram, tm, true, true, 6, 8, 0x4d1e);
  assert(HdTile_ResolveAtTilemapPos(&reg, kHdScene_IndoorLinksHouse, vram, tm,
                                    true, true, 5, 7, 0x0d0e, &m));
  assert(strcmp(reg.entries[m.slot - 1].id, "in_pot_pedestal") == 0);

  // 3) Link's House chest closed -> chest open immediately on VRAM update.
  WriteTilemap(vram, tm, true, true, 10, 6, 0x19e1);
  WriteTilemap(vram, tm, true, true, 11, 6, 0x59e1);
  WriteTilemap(vram, tm, true, true, 10, 7, 0x19f1);
  WriteTilemap(vram, tm, true, true, 11, 7, 0x59f1);
  assert(HdTile_ResolveAtTilemapPos(&reg, kHdScene_IndoorLinksHouse, vram, tm,
                                    true, true, 10, 6, 0x19e1, &m));
  assert(strcmp(reg.entries[m.slot - 1].id, "in_chest_closed") == 0);

  WriteTilemap(vram, tm, true, true, 10, 6, 0x19e2);
  WriteTilemap(vram, tm, true, true, 11, 6, 0x59e2);
  WriteTilemap(vram, tm, true, true, 10, 7, 0x19f2);
  WriteTilemap(vram, tm, true, true, 11, 7, 0x59f2);
  assert(HdTile_ResolveAtTilemapPos(&reg, kHdScene_IndoorLinksHouse, vram, tm,
                                    true, true, 10, 6, 0x19e2, &m));
  assert(strcmp(reg.entries[m.slot - 1].id, "in_chest_open") == 0);

  // Reject malformed anim_kind / anim_period / empty frames in C manifest parser.
  HdTileRegistry bad_reg;
  HdTile_RegistryInit(&bad_reg);
  char err[128];
  const char *bad_anim =
      "{\"schema_version\":1,\"scale\":4,\"tile_size\":64,\"subtile_size\":32,"
      "\"max_atlas_dimension\":2048,\"max_total_decoded_bytes\":16777216,"
      "\"terrain_tiles\":[{\"id\":\"x\",\"file\":\"tiles/a.png\","
      "\"scene_group\":\"overworld_lightworld\",\"map16_ids\":[1],"
      "\"map8_words\":[\"0x0001\",\"0x0002\",\"0x0003\",\"0x0004\"],"
      "\"repeatable\":false,\"alpha_cutout\":false,\"anim_kind\":\"bogus\"}]}";
  assert(!HdTile_RegistryLoadManifestString(&bad_reg, bad_anim, err, sizeof(err)));

  const char *empty_frames =
      "{\"schema_version\":1,\"scale\":4,\"tile_size\":64,\"subtile_size\":32,"
      "\"max_atlas_dimension\":2048,\"max_total_decoded_bytes\":16777216,"
      "\"terrain_tiles\":[{\"id\":\"x\",\"file\":\"tiles/a.png\","
      "\"scene_group\":\"overworld_lightworld\",\"map16_ids\":[1],"
      "\"map8_words\":[\"0x0001\",\"0x0002\",\"0x0003\",\"0x0004\"],"
      "\"repeatable\":false,\"alpha_cutout\":false,\"frames\":[]}]}";
  assert(!HdTile_RegistryLoadManifestString(&bad_reg, empty_frames, err, sizeof(err)));

  free(vram);
  HdTile_RegistryFree(&reg);
}

static void TestNightRainColorMathAndSubscreen(void) {
  // 1) Math operand packing round-trip (5-bit BGR555 -> 8-bit RGB + mode flags).
  uint32_t m_packed = HdTile_PackMath(0, 16, 31, true, true);
  uint8_t r8 = 0, g8 = 0, b8 = 0, mf = 0;
  HdTile_UnpackMath(m_packed, &r8, &g8, &b8, &mf);
  assert(r8 == 0 && g8 == 132 && b8 == 255 &&
         mf == (kHdMathFlag_Subtract | kHdMathFlag_Half));

  uint32_t main_prov = HdTile_PackProvenance(42, 7, 11, kHdTileFlag_HFlip);
  uint32_t sub_prov = HdTile_PackProvenance(88, 3, 5, kHdTileFlag_VFlip);
  uint32_t out_p = 0, out_m = 0;
  uint16_t slot = 0;
  uint8_t lx = 0, ly = 0, flags = 0;

  // 2) Daytime untouched: math_applies == false keeps main_prov without Math flag.
  assert(!HdTile_ResolveMathPixel(main_prov, sub_prov, 1, false, false,
                                  false, false, false, false, 0x1234, 0x5678,
                                  &out_p, &out_m));
  assert(out_p == main_prov && out_m == 0u);

  // 3) Clipped main without math clears provenance.
  assert(!HdTile_ResolveMathPixel(main_prov, sub_prov, 1, true, false,
                                  false, false, false, false, 0, 0,
                                  &out_p, &out_m));
  assert(out_p == 0u && out_m == 0u);

  // 4) Link's House 0x104 at night before lantern: subtract COLDATA (R=16, G=16, B=0).
  uint16_t coldata_104 = (uint16_t)(16 | (16 << 5) | (0 << 10));
  assert(HdTile_ResolveMathPixel(main_prov, 0u, 1, false, true,
                                 true, false, true, false, 0x2222, coldata_104,
                                 &out_p, &out_m));
  HdTile_UnpackProvenance(out_p, &slot, &lx, &ly, &flags);
  assert(slot == 42 && lx == 7 && ly == 11 &&
         flags == (kHdTileFlag_HFlip | kHdTileFlag_Math));
  HdTile_UnpackMath(out_m, &r8, &g8, &b8, &mf);
  assert(r8 == 132 && g8 == 132 && b8 == 0 && mf == kHdMathFlag_Subtract);

  // 5) Dark room inside lantern circle (subscreen mask color 0, no half): no-op, crisp HD tile.
  assert(!HdTile_ResolveMathPixel(main_prov | ((uint32_t)kHdTileFlag_Math << 24), 0u,
                                  1, false, true, true, true, true, false, 0x2222, 0x0000,
                                  &out_p, &out_m));
  HdTile_UnpackProvenance(out_p, &slot, &lx, &ly, &flags);
  assert(slot == 42 && flags == kHdTileFlag_HFlip && out_m == 0u);

  // 6) Dark room outside lantern circle (subtract 31,31,31 -> pitch black).
  assert(HdTile_ResolveMathPixel(main_prov, 0u, 1, false, true,
                                 true, false, true, false, 0x2222, 0x7fff,
                                 &out_p, &out_m));
  HdTile_UnpackMath(out_m, &r8, &g8, &b8, &mf);
  assert(r8 == 255 && g8 == 255 && b8 == 255 && mf == kHdMathFlag_Subtract);

  // 7) Overworld 0x2C normal rainstorm (CGADSUB=0x72, BG1 rain streak/haze on sub, half=true).
  uint16_t rain_streak = (uint16_t)(20 | (24 << 5) | (31 << 10));
  assert(HdTile_ResolveMathPixel(main_prov, 0u, 1, false, true,
                                 true, true, false, true, 0x1111, rain_streak,
                                 &out_p, &out_m));
  HdTile_UnpackProvenance(out_p, &slot, &lx, &ly, &flags);
  assert(slot == 42 && (flags & kHdTileFlag_Math) != 0);
  HdTile_UnpackMath(out_m, &r8, &g8, &b8, &mf);
  assert(r8 == ((20 << 3) | (20 >> 2)) &&
         g8 == ((24 << 3) | (24 >> 2)) &&
         b8 == 255 && mf == kHdMathFlag_Half);

  // 8) Overworld 0x2C between rain streaks (sub backdrop, fixed_color=0, half=false): no-op.
  assert(!HdTile_ResolveMathPixel(main_prov, 0u, 1, false, true,
                                  true, false, false, false, 0x1111, 0x0000,
                                  &out_p, &out_m));
  assert(out_p == main_prov && out_m == 0u);

  // 9) Overworld 0x2C lightning flash (CGADSUB=0x32, additive, half=false).
  assert(HdTile_ResolveMathPixel(main_prov, 0u, 1, false, true,
                                 true, true, false, false, 0x1111, rain_streak,
                                 &out_p, &out_m));
  HdTile_UnpackMath(out_m, &r8, &g8, &b8, &mf);
  assert(r8 == ((20 << 3) | (20 >> 2)) &&
         g8 == ((24 << 3) | (24 >> 2)) &&
         b8 == 255 && mf == 0);

  // 10) Subscreen promotion: backdrop (layer 5), clipped main, and BG1 overlay (layer 0).
  uint16_t backdrop = (uint16_t)(4 | (6 << 5) | (10 << 10));
  assert(HdTile_ResolveMathPixel(0u, sub_prov, 5, false, true,
                                 true, true, false, true, backdrop, 0x7fff,
                                 &out_p, &out_m));
  HdTile_UnpackProvenance(out_p, &slot, &lx, &ly, &flags);
  assert(slot == 88 && lx == 3 && ly == 5 &&
         flags == (kHdTileFlag_VFlip | kHdTileFlag_Math));
  HdTile_UnpackMath(out_m, &r8, &g8, &b8, &mf);
  assert(r8 == ((4 << 3) | (4 >> 2)) &&
         g8 == ((6 << 3) | (6 >> 2)) &&
         b8 == ((10 << 3) | (10 >> 2)) && mf == kHdMathFlag_Half);

  // Clipped main with additive subscreen un-halved -> zero-math direct HD subscreen tile.
  assert(!HdTile_ResolveMathPixel(0u, sub_prov, 1, true, true,
                                  true, true, false, false, backdrop, 0x1234,
                                  &out_p, &out_m));
  assert(out_p == sub_prov && out_m == 0u);

  // BG1 overlay (layer 0) blending additively over subscreen HD terrain.
  assert(HdTile_ResolveMathPixel(0u, sub_prov, 0, false, true,
                                 true, true, false, true, backdrop, 0x1234,
                                 &out_p, &out_m));
  HdTile_UnpackProvenance(out_p, &slot, &lx, &ly, &flags);
  assert(slot == 88 && (flags & kHdTileFlag_Math) != 0);

  // 11) Sprites (layer 4) and BG3 HUD/dialogue (layer 2) MUST NEVER be replaced by subscreen.
  assert(!HdTile_ResolveMathPixel(0u, sub_prov, 4, false, true,
                                  true, true, false, true, backdrop, 0x1234,
                                  &out_p, &out_m));
  assert(out_p == 0u && out_m == 0u);
  assert(!HdTile_ResolveMathPixel(0u, sub_prov, 2, false, true,
                                  true, true, false, true, backdrop, 0x1234,
                                  &out_p, &out_m));
  assert(out_p == 0u && out_m == 0u);

  // 12) Subtraction against subscreen HD tile (main - sub) stays stock SNES fallback.
  assert(!HdTile_ResolveMathPixel(0u, sub_prov, 5, false, true,
                                  true, true, true, false, backdrop, 0x1234,
                                  &out_p, &out_m));
  assert(out_p == 0u && out_m == 0u);

  // 13) Clipped main with no subscreen HD tile falls back to 0.
  assert(!HdTile_ResolveMathPixel(main_prov, 0u, 1, true, true,
                                  true, false, false, false, backdrop, 0x0000,
                                  &out_p, &out_m));
  assert(out_p == 0u && out_m == 0u);

  // 14) Chapter 1 scene classification checks (Uncle dialogue in 0x104, rainy 0x2C).
  HdTileFrameState fs;
  memset(&fs, 0, sizeof(fs));
  fs.main_mod = 14;
  fs.sub_mod = 2;
  fs.saved_mod = 7;
  fs.is_indoors = 1;
  fs.dungeon_room = 0x104;
  fs.inidisp = 0x0f;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_IndoorLinksHouse);

  memset(&fs, 0, sizeof(fs));
  fs.main_mod = 9;
  fs.is_indoors = 0;
  fs.overworld_screen = 0x2c;
  fs.main_tile_theme = 0x20;
  fs.inidisp = 0x0f;
  assert(HdTile_ClassifyScene(&fs) == kHdScene_OverworldLightWorld);
  HdTile_SyncFrame(&fs);
  assert(!HdTile_FrameHasMath());
  // Any tile of the light world: doorposts, trees, red trees, pillars, roofs.
  assert(HdTile_FillsBackdrop(0x08ef) && HdTile_FillsBackdrop(0x48ef));
  assert(HdTile_FillsBackdrop(0x7011) && HdTile_FillsBackdrop(0x599b));
  assert(HdTile_FillsBackdrop(0x383c) && HdTile_FillsBackdrop(0x3573));
  // The sky of Death Mountain stays visible.
  static const uint8_t sky[] = {0x03, 0x05, 0x07};
  for (int i = 0; i < 3; i++) {
    fs.overworld_screen = sky[i];
    HdTile_SyncFrame(&fs);
    assert(!HdTile_FillsBackdrop(0x08ef));
  }
  assert(HdTile_LayerHasTiles(kHdScene_OverworldDarkWorld, 1));
  assert(!HdTile_LayerHasTiles(kHdScene_OverworldDarkWorld, 0));
  assert(HdTile_LayerHasTiles(kHdScene_OverworldLightWorld, 0));
  // Dark world tiles paint their own ground, too.
  fs.overworld_screen = 0x58;
  HdTile_SyncFrame(&fs);
  assert(HdTile_FillsBackdrop(0x08ef));
  // Their tiles are transparent where the layer behind has to show.
  fs.overworld_screen = 0x5b;
  HdTile_SyncFrame(&fs);
  assert(HdTile_FillsBackdrop(0x08ef));
  fs.overworld_screen = 0x2c;
  fs.is_indoors = 1;
  fs.main_mod = 7;
  fs.dungeon_room = 0x104;
  HdTile_SyncFrame(&fs);
  assert(!HdTile_FillsBackdrop(0x08ef));
  assert(!HdTile_FillsBackdrop(0x50fb));
  assert(!HdTile_FillsBackdrop(0x154e));
}

static void TestGroundBalance(void) {
  uint8_t pixels[kHdTileSize * kHdTileSize * 4] = {
    152, 190, 90, 255, 195, 164, 105, 255, 50, 108, 166, 255, 17, 26, 34, 255
  };
  HdTile_BalanceGround(pixels, NULL, 52);
  assert(pixels[0] < 145 && pixels[4] > 203 && pixels[9] > 116);
  assert(pixels[12] == 17 && pixels[13] == 26 && pixels[14] == 34 && pixels[15] == 255);

  uint8_t bank[sizeof(pixels)] = {81, 57, 34, 255};
  const uint8_t column[][4] = {{138, 179, 85, 255}, {12, 24, 10, 255}, {138, 179, 85, 255}};
  for (int y = 0; y < 3; y++) memcpy(pixels + y * kHdTileSize * 4, column[y], 4);
  HdTile_BalanceGround(pixels, bank, 929);
  assert(memcmp(pixels, bank, 4) == 0);
  assert(memcmp(pixels + 2 * kHdTileSize * 4, column[2], 4) == 0);
}

static void TestGrassShadowContinuity(void) {
  uint8_t tile[kHdTileSize * kHdTileSize * 4] = {0};
  // The repeated wall used to be much lighter at the top than in the middle.
  int middle = 4 * (32 * kHdTileSize + 8);
  memcpy(tile + 8 * 4, (uint8_t[]){127, 169, 82, 255}, 4);
  memcpy(tile + middle, (uint8_t[]){104, 148, 73, 255}, 4);
  HdTile_BalanceGround(tile, NULL, 240);
  assert(abs(tile[8 * 4 + 1] - tile[middle + 1]) <= 3);
  assert(tile[middle + 1] < 155);

  // Right edge of the grass corner meets the diagonal cliff's left edge.
  int edge = 4 * (48 * kHdTileSize + kHdTileSize - 1);
  memcpy(tile + edge, (uint8_t[]){126, 166, 81, 255}, 4);
  HdTile_BalanceGround(tile, NULL, 361);
  int green = tile[edge + 1];
  int start = 4 * 48 * kHdTileSize;
  memcpy(tile + start, (uint8_t[]){93, 138, 71, 255}, 4);
  HdTile_BalanceGround(tile, NULL, 354);
  assert(abs(green - tile[start + 1]) <= 5);
}

static void TestCroppedShadows(void) {
  uint8_t pixels[kHdTileSize * kHdTileSize * 4] = {0};
  // Samples on either side of the crop lines in the bundled 64px tiles.
  memcpy(pixels, (uint8_t[]){103, 148, 74, 255}, 4);
  HdTile_BalanceGround(pixels, NULL, 159);
  assert(pixels[1] >= 175);

  // Grass under the root must meet the meadow without erasing path detail.
  memcpy(pixels, (uint8_t[]){84, 130, 69, 255}, 4);
  uint8_t *edge = pixels + 4 * (48 * kHdTileSize + 10);
  const uint8_t ink[] = {71, 51, 30, 255};
  memcpy(edge, ink, 4);
  HdTile_BalanceGround(pixels, NULL, 161);
  assert(pixels[1] >= 175 && memcmp(edge, ink, 4) == 0);

  uint8_t *sand = pixels + 4 * (39 * kHdTileSize + 15);
  memcpy(sand, (uint8_t[]){157, 135, 87, 255}, 4);
  HdTile_BalanceGround(pixels, NULL, 163);
  assert(sand[0] >= 205 && sand[1] >= 175);

  for (int i = 0; i < kHdTileSize * kHdTileSize; i++)
    memcpy(pixels + i * 4, (uint8_t[]){84, 130, 69, 255}, 4);
  const uint8_t wood[] = {71, 51, 30, 255};
  memcpy(pixels, wood, 4);
  HdTile_BalanceGround(pixels, NULL, 149);
  assert(memcmp(pixels, wood, 4) == 0);
  assert(pixels[5] < 145 && pixels[4 * 20 + 1] >= 175);
}

static void TestBankAndBridgeOrientation(void) {
  const int ids[] = {823, 1569, 1549, 596};
  for (size_t i = 0; i < sizeof(ids) / sizeof(ids[0]); i++) {
    uint8_t tile[kHdTileSize * kHdTileSize * 4] = {0};
    const uint8_t post[] = {71, 51, 30, 255};
    memcpy(tile, post, 4);
    HdTile_BalanceGround(tile, NULL, ids[i]);
    int x = ids[i] == 596 ? 0 : kHdTileSize - 1;
    assert(memcmp(tile + 4 * x, post, 4) == 0);
  }
}

static void TestGrassAndCanopy(void) {
  uint8_t tile[kHdTileSize * kHdTileSize * 4];
  for (size_t i = 0; i < sizeof(tile); i += 4)
    memcpy(tile + i, (uint8_t[]){69, 141, 72, 255}, 4);
  HdTile_BalanceGround(tile, NULL, 898);
  assert(tile[0] > 69 && tile[0] < 138);
  assert(!memcmp(tile + sizeof(tile) - 4, (uint8_t[]){138, 179, 85, 255}, 4));
  const uint8_t leaves[] = {126, 166, 75, 255};
  memcpy(tile, leaves, 4);
  HdTile_BalanceGround(tile, NULL, 17);
  assert(!memcmp(tile, leaves, 4));
}

static void TestTerrainEdges(void) {
  uint8_t tile[kHdTileSize * kHdTileSize * 4];
  const uint8_t meadow[] = {138, 179, 85, 255};
  const uint8_t dark[] = {87, 142, 65, 255};
  for (size_t i = 0; i < sizeof(tile); i += 4) memcpy(tile + i, dark, 4);
  HdTile_BalanceGround(tile, NULL, 900);
  assert(!memcmp(tile, meadow, 4));
  assert(tile[(kHdTileSize - 1) * 4] < meadow[0]);
  assert(!memcmp(tile + sizeof(tile) - 4, meadow, 4));

  // Matching grass profiles meet at the two diagonal cliff seams.
  const int pairs[][2] = {{256, 260}, {360, 359}, {450, 469}};
  for (int i = 0; i < 3; i++) {
    for (size_t j = 0; j < sizeof(tile); j += 4) memcpy(tile + j, meadow, 4);
    HdTile_BalanceGround(tile, NULL, pairs[i][0]);
    int x = i == 1 ? 8 : 55;
    int g = tile[((kHdTileSize - 1) * kHdTileSize + x) * 4 + 1];
    for (size_t j = 0; j < sizeof(tile); j += 4) memcpy(tile + j, dark, 4);
    HdTile_BalanceGround(tile, NULL, pairs[i][1]);
    assert(g < 165 && abs(g - tile[x * 4 + 1]) <= 6);
  }

  const int corners[] = {197, 263, 514, 518};
  for (size_t i = 0; i < sizeof(corners) / sizeof(corners[0]); i++) {
    memset(tile, 0, sizeof(tile));
    uint8_t *edge = tile + 4 * (10 * kHdTileSize + 50);
    memcpy(edge, (uint8_t[]){158, 132, 83, 255}, 4);
    memcpy(tile, (uint8_t[]){65, 43, 26, 255}, 4);
    HdTile_BalanceGround(tile, NULL, corners[i]);
    assert(edge[0] > 203 && edge[1] > 175);
    assert(tile[0] == 65 && tile[1] == 43 && tile[2] == 26);
  }
}

static void TestCrownSeam(void) {
  enum { pitch = kHdTileAtlasStride * 2 * 4 };
  uint8_t atlas[kHdTileAtlasStride * pitch];
  memset(atlas, 0, sizeof(atlas));
  uint8_t *top = atlas, *bottom = atlas + pitch / 2;
  for (int y = 0; y < kHdTileAtlasStride; y++) {
    memset(top + y * pitch, 180, pitch / 2);
    memset(bottom + y * pitch, 140, pitch / 2);
  }
  HdTile_JoinCrownRows(top, bottom, pitch / 4);
  for (int x = 0; x < pitch / 2; x += 4) {
    assert(top[64 * pitch + x] == 160 && bottom[pitch + x] == 160);
    assert(top[65 * pitch + x] == 160 && bottom[x] == 160);
    assert(top[55 * pitch + x] == 180 && bottom[10 * pitch + x] == 140);
    assert(top[64 * pitch + x + 3] == 180 && bottom[pitch + x + 3] == 140);
  }
}

static void TestCastleLayout(void) {
  uint8_t tile[kHdTileSize * kHdTileSize * 4];
  for (size_t i = 0; i < sizeof(tile); i += 4)
    memcpy(tile + i, (uint8_t[]){138, 179, 85, 255}, 4);
  uint8_t corner[sizeof(tile)];
  uint8_t straight[sizeof(tile)];
  memset(straight, 200, sizeof(straight));
  const int shadow_ids[] = {1156, 1157, 1140, 1166};
  for (size_t i = 0; i < sizeof(shadow_ids) / sizeof(shadow_ids[0]); i++) {
    memset(corner, 255, sizeof(corner));
    HdTile_BalanceGround(corner, straight, shadow_ids[i]);
    int offset = 4 * ((shadow_ids[i] == 1157 ? 63 : 0) * kHdTileSize + 6);
    assert(corner[offset] == 200 && corner[offset + 3] == 255);
    assert(corner[offset + 4 * 10] == 255);
  }
  // Separately painted rampart blocks must resolve to the same blue
  // on either side of the join, while the left edge stays shaded.
  for (size_t i = 0; i < sizeof(corner); i += 4)
    memcpy(corner + i, (uint8_t[]){39, 110, 128, 255}, 4);
  HdTile_BalanceGround(corner, NULL, 1135);
  assert(corner[1] < corner[63 * 4 + 1]);
  uint8_t edge = corner[63 * 4 + 1];
  HdTile_BalanceGround(corner, NULL, 1136);
  assert(abs(corner[1] - edge) <= 3);
  assert(corner[3] == 255);
  // The outer stroke must not turn across the top of the parapet.
  for (int side = 0; side < 2; side++) {
    int u = side ? 61 : 1;
    memset(corner, 255, sizeof(corner));
    HdTile_BalanceGround(corner, NULL, side ? 1183 : 1156);
    for (int y = 0; y < kHdTileSize; y++)
      assert(corner[4 * (y * kHdTileSize + u)] < 100);
    assert(corner[4 * (54 * kHdTileSize + 24)] == 255);
    memset(corner, 255, sizeof(corner));
    HdTile_BalanceGround(corner, NULL, side ? 1547 : 1140);
    for (int y = 0; y <= 34; y++)
      assert(corner[4 * (y * kHdTileSize + u)] < 100);
    assert(corner[4 * (35 * kHdTileSize + u)] == 255);
    memset(corner, 255, sizeof(corner));
    HdTile_BalanceGround(corner, NULL, side ? 1215 : 1157);
    assert(corner[4 * (53 * kHdTileSize + u)] == 255);
    for (int y = 54; y < kHdTileSize; y++)
      assert(corner[4 * (y * kHdTileSize + u)] < 100);
  }
  memcpy(corner, tile, sizeof(tile));
  HdTile_BalanceGround(corner, NULL, 1221);
  assert(corner[1] < corner[16 * 4 + 1] && corner[16 * 4 + 1] < corner[40 * 4 + 1]);
  assert(corner[16 * 4 + 1] == corner[16 * kHdTileSize * 4 + 1]);
  // The basin corners continue the straight wall and mitre into the coping.
  memset(corner, 200, sizeof(corner));
  memset(straight, 90, sizeof(straight));
  for (int side = 0; side < 2; side++) {
    memset(corner, 200, sizeof(corner));
    HdTile_BalanceGround(corner, straight, side ? 1210 : 1207);
    const int edge = side ? 0 : kHdTileSize - 1;
    const int cap = side ? 14 : kHdTileSize - 15;
    assert(corner[4 * (42 * kHdTileSize + edge)] == 96);
    assert(abs(corner[4 * (48 * kHdTileSize + edge)] - 208) <= 2);
    assert(corner[4 * (54 * kHdTileSize + edge)] == 55);
    assert(corner[4 * (50 * kHdTileSize + cap)] == 90);
    assert(corner[4 * (63 * kHdTileSize + edge)] == 90);
  }
  // Emblem paint sits on the plain rampart floor and keeps its ink.
  for (int i = 0; i < kHdTileSize * kHdTileSize; i++)
    memcpy(corner + 4 * i, i & 1 ? (uint8_t[]){47, 119, 146, 255} : (uint8_t[]){30, 40, 50, 255}, 4);
  HdTile_BalanceGround(corner, NULL, 1165);
  assert(corner[0] == 30 && corner[1] == 44 && corner[2] == 52);
  assert(corner[4] == 40 && corner[5] == 111 && corner[6] == 129);
  // Both inner outlines meet the block below two pixels further in.
  for (int side = 0; side < 2; side++) {
    const int from = side ? 6 : 57, to = side ? 8 : 55;
    memset(corner, 200, sizeof(corner));
    for (int y = 0; y < kHdTileSize; y++) memset(corner + 4 * (y * kHdTileSize + from), 40, 3);
    HdTile_BalanceGround(corner, NULL, side ? 1218 : 1166);
    assert(corner[4 * (20 * kHdTileSize + from)] < 80);
    assert(corner[4 * (63 * kHdTileSize + to)] < 80);
    assert(corner[4 * (63 * kHdTileSize + from)] > 150);
  }
  // Prebalanced rampart corners pass through unchanged.
  memset(corner, 150, sizeof(corner));
  memcpy(straight, corner, sizeof(corner));
  static const int prebalanced[] = {1115, 1137, 1232, 1535, 1540, 1546, 1552, 1565, 3518, 3523};
  for (size_t i = 0; i < sizeof(prebalanced) / sizeof(prebalanced[0]); i++) {
    HdTile_BalanceGround(corner, NULL, prebalanced[i]);
    assert(!memcmp(corner, straight, sizeof(corner)));
  }
  HdTile_BalanceGround(tile, NULL, 1548);
  assert(tile[1] < 100 && tile[4 * 32 + 1] == 179);
  assert(tile[4 * 32 * kHdTileSize + 1] == 179);
  // Cap and base sit in different rows of the diagonal post.
  memset(tile, 255, sizeof(tile));
  memcpy(tile, (uint8_t[]){71, 51, 30, 255}, 4);
  memcpy(tile + 4 * 32 * kHdTileSize, (uint8_t[]){60, 42, 20, 255}, 4);
  HdTile_BalanceGround(tile, NULL, 1566);
  assert(tile[0] == 138 && tile[4 * 32] == 71);
  assert(tile[4 * 32 * kHdTileSize] == 71 && tile[4 * (32 * kHdTileSize + 32)] == 60);
}

static void TestShallowWater(void) {
  uint8_t *tile = malloc(4 * kHdTileSize * kHdTileSize);
  assert(tile);
  // Surface and pebble ground meet on the same shallow tone ...
  static const struct { int id; uint8_t rgb[3]; } water[] = {
    {711, {77, 173, 213}}, {730, {85, 148, 194}}, {733, {89, 150, 194}},
    {700, {77, 173, 213}}, {706, {77, 173, 213}},
  };
  for (int i = 0; i < 5; i++) {
    for (int p = 0; p < kHdTileSize * kHdTileSize; p++)
      memcpy(tile + 4 * p, (uint8_t[]){water[i].rgb[0], water[i].rgb[1], water[i].rgb[2], 255}, 4);
    HdTile_BalanceGround(tile, NULL, water[i].id);
    assert(abs(tile[0] - 94) <= 3 && abs(tile[1] - 155) <= 3 && abs(tile[2] - 199) <= 3);
    assert(tile[3] == 255);
  }
  // ... while dark pebbles keep their contrast, and finished banks and depth
  // edges stay as drawn, like the boulders, the ruin and the river.
  static const int ids[] = {730, 710, 751, 723, 899, 2970, 2953, 3085, 3070,
                            695, 718, 767, 777, 787, 806, 807, 928, 725, 742, 749, 794, 1933, 3041,
                            265, 1359, 1873, 1764, 1834, 1916,
                            1346, 1934, 2486, 384, 916, 919, 195, 536, 569, 2494, 3039, 1311, 1696, 1835, 21764, 1927, 1338, 1363, 1297, 1098, 981, 1097, 1238, 1246, 1250, 877, 989, 2470,
                            233, 826, 868, 874, 883, 912, 1065, 1482, 1526, 2421, 2797,
                            1571, 1604, 1639, 199, 485, 599, 1921, 24874,
                            34, 338, 555, 632, 663, 943, 1077, 1459, 1580, 1849, 2406};
  for (int i = 0; i < 87; i++) {
    for (int p = 0; p < kHdTileSize * kHdTileSize; p++)
      memcpy(tile + 4 * p, (uint8_t[]){35, 80, 130, 255}, 4);
    HdTile_BalanceGround(tile, NULL, ids[i]);
    assert(tile[0] == 35 && tile[1] == 80 && tile[2] == 130);
  }
  // Open water: uneven tints end up on one tone, crests and the rim stay.
  static const int open[] = {717, 740, 726, 758, 710};
  for (int i = 0; i < 5; i++) {
    for (int p = 0; p < kHdTileSize * kHdTileSize; p++)
      memcpy(tile + 4 * p, (p % 2) ? (uint8_t[]){50, 112, 166, 255} : (uint8_t[]){160, 200, 225, 255}, 4);
    HdTile_BalanceGround(tile, NULL, open[i]);
    assert(tile[0] == 160 && tile[1] == 200 && tile[2] == 225);
    assert(abs(tile[4] - 56) <= 1 && abs(tile[5] - 123) <= 1 && abs(tile[6] - 172) <= 1);
  }
  // Post: dark water at the centre, plain water along the tile edge.
  for (int p = 0; p < kHdTileSize * kHdTileSize; p++)
    memcpy(tile + 4 * p, (uint8_t[]){40, 80, 150, 255}, 4);
  HdTile_BalanceGround(tile, NULL, 761);
  assert(tile[0] == 56 && tile[1] == 123 && tile[2] == 172);
  assert(tile[4 * (32 * kHdTileSize + 32) + 1] < 105);
  free(tile);
}

#define PACK "app/src/main/assets/hd-pack"

// Each group has to fit on its own, including animation frames and gutters.
static void TestGroupSplit(void) {
  HdTileRegistry all, regs[kHdTileGroupCount];
  HdTile_RegistryInit(&all);
  for (int g = 0; g < kHdTileGroupCount; g++) HdTile_RegistryInit(&regs[g]);
  assert(HdTile_RegistryLoadManifestFile(&all, PACK "/manifest.json", NULL, 0));
  assert(HdTile_LoadManifestGroups(regs, PACK "/manifest.json", NULL, 0));
  int seen = 0;
  for (int g = 0; g < kHdTileGroupCount; g++) {
    int cols, w, h;
    assert(regs[g].entry_count == all.group_count[g] && regs[g].entry_count > 0);
    assert(regs[g].entry_count == regs[g].group_count[g]);
    assert(HdTile_AtlasLayout(&regs[g], 4096, &cols, &w, &h));
    assert((size_t)w * (size_t)h * 4 <= regs[g].max_decoded_bytes);
    assert(!HdTile_AtlasLayout(&regs[g], w - 1, &cols, &w, &h));
    size_t budget = regs[g].max_decoded_bytes;
    regs[g].max_decoded_bytes = (size_t)w * (size_t)h * 4 - 1;
    assert(!HdTile_AtlasLayout(&regs[g], 4096, &cols, &w, &h));
    regs[g].max_decoded_bytes = budget;
    for (int i = 0; i < regs[g].entry_count; i++, seen++)
      assert(HdTile_GroupOfScene(regs[g].entries[i].scene_group) == (HdTileGroup)g);
  }
  assert(seen == all.entry_count);
  // The order within a group stays that of the manifest.
  int next[kHdTileGroupCount] = {0};
  for (int i = 0; i < all.entry_count; i++) {
    int g = HdTile_GroupOfScene(all.entries[i].scene_group);
    assert(strcmp(all.entries[i].id, regs[g].entries[next[g]++].id) == 0);
  }
  assert(HdTile_LookupByMap16(&regs[kHdTileGroup_Dark], kHdScene_OverworldDarkWorld, 52));
  assert(!HdTile_LookupByMap16(&regs[kHdTileGroup_Dark], kHdScene_OverworldLightWorld, 52));
  assert(!HdTile_LookupByMap16(&regs[kHdTileGroup_Light], kHdScene_OverworldDarkWorld, 52));
  HdTile_RegistryFree(&all);
  for (int g = 0; g < kHdTileGroupCount; g++) HdTile_RegistryFree(&regs[g]);

  // An empty group has no atlas.
  int cols, w, h;
  HdTile_RegistryInit(&all);
  assert(!HdTile_AtlasLayout(&all, 4096, &cols, &w, &h));
}

static HdTileGroup Wanted(int mod, int indoors, int screen, HdTileGroup current) {
  HdTileFrameState fs = {.main_mod = (uint8_t)mod, .is_indoors = (uint8_t)indoors,
                         .overworld_screen = (uint16_t)screen, .main_tile_theme = 0x20};
  return HdTile_WantedGroup(&fs, HdTile_ClassifyScene(&fs), current);
}

static void TestMountainColours(void) {
  uint16_t cgram[256] = {0};
  uint8_t rgba[128 * 4] = {0};
  cgram[2 * 16 + 3] = cgram[3 * 16 + 11] = 0x10ca;
  cgram[2 * 16 + 1] = cgram[7 * 16 + 1] = 0x0c63;
  HdTilePaletteEffect e = {.hi = {1, 1, 1}};
  HdTile_MatchMountainColours(0x04, &e, cgram, rgba);
  assert(rgba[(2 * 16 + 3) * 4] == 0);
  HdTile_MatchMountainColours(0x05, &e, cgram, rgba);
  assert(rgba[(2 * 16 + 3) * 4] == 117 && rgba[(3 * 16 + 11) * 4] == 97 && rgba[4] == 0);
  assert(rgba[(2 * 16 + 1) * 4] == 57 && rgba[(7 * 16 + 1) * 4] == 0);  // the stars stay black
}

static void TestPaletteEffect(void) {
  uint16_t cgram[256];
  HdTilePaletteEffect e;
  HdTileFrameState s = {.main_mod = 9, .sub_mod = 35, .fade_dir = 2, .fade_count = 10};
  for (int i = 0; i < 256; i++) cgram[i] = 0x7fff;
  HdTile_GetPaletteEffect(&s, cgram, &e);
  assert(e.active && e.add[1] > 0.32f && e.add[1] < 0.33f && e.lo[0] == 0 && e.hi[2] == 1);
  s.fade_dir = 0, s.fade_count = 31;
  HdTile_GetPaletteEffect(&s, cgram, &e);
  assert(e.active && e.lo[0] == 1 && e.add[0] == 0);
  s.fade_count = 62;
  HdTile_GetPaletteEffect(&s, cgram, &e);
  assert(!e.active && e.lo[0] == 0);
  // Counters left over from an earlier effect: the palette is still normal.
  s.fade_count = 31, cgram[0x23] = 0;
  HdTile_GetPaletteEffect(&s, cgram, &e);
  assert(!e.active);
  s.sub_mod = 0;
  HdTile_GetPaletteEffect(&s, cgram, &e);
  assert(!e.active);
  s.sub_mod = 46, s.fade_step = 5, s.fade_count = 0;
  HdTile_GetPaletteEffect(&s, cgram, &e);
  assert(e.active && e.hi[0] == 0 && e.lo[2] == 1);
}

static void TestWantedGroup(void) {
  const HdTileGroup L = kHdTileGroup_Light, D = kHdTileGroup_Dark, N = kHdTileGroup_None;
  for (int cur = N; cur <= D; cur++) {
    assert(Wanted(9, 0, 0x2c, cur) == L);
    assert(Wanted(9, 0, 0x58, cur) == D);
    assert(Wanted(9, 0, 0x5b, cur) == D);  // pyramid
    assert(Wanted(9, 0, 0x43, cur) == D);  // Death Mountain
    // The way out of a building, before the first picture.
    assert(Wanted(8, 0, 0x2c, cur) == L);
    assert(Wanted(16, 0, 0x6c, cur) == D);
    // Title, menus, special areas and rooms keep what is there.
    const HdTileGroup keep = cur == N ? L : (HdTileGroup)cur;
    assert(Wanted(0, 0, 0, cur) == keep);
    assert(Wanted(14, 0, 0x58, cur) == keep);
    assert(Wanted(9, 0, 0x80, cur) == keep);
    assert(Wanted(9, 0, 0x88, cur) == keep);
    assert(Wanted(26, 0, 0x5b, cur) == D);
    assert(Wanted(7, 1, 0x58, cur) == keep);
    assert(Wanted(7, 1, 0x2c, cur) == keep);
  }
}

static void TestSwitchSteps(void) {
  const HdTileGroup L = kHdTileGroup_Light, D = kHdTileGroup_Dark, N = kHdTileGroup_None;
  const HdTileDecodeState run = kHdDecode_Running, done = kHdDecode_Done;
  HdTileSwitch s;
  HdTile_SwitchInit(&s);
  s.slices[L] = 2;
  s.slices[D] = 1;
  assert(HdTile_SwitchStep(&s, N, run) == kHdSwitchDo_Nothing);
  assert(HdTile_SwitchStep(&s, L, run) == kHdSwitchDo_Start && s.target == L);
  assert(HdTile_SwitchStep(&s, L, run) == kHdSwitchDo_Nothing);
  assert(HdTile_SwitchStep(&s, L, done) == kHdSwitchDo_Release && s.resident == N);
  assert(HdTile_SwitchStep(&s, N, done) == kHdSwitchDo_Alloc);  // no wish: finish
  assert(HdTile_SwitchStep(&s, L, done) == kHdSwitchDo_Upload && s.slice == 0);
  assert(HdTile_SwitchStep(&s, L, done) == kHdSwitchDo_Upload && s.slice == 1);
  assert(s.resident == N);
  assert(HdTile_SwitchStep(&s, L, done) == kHdSwitchDo_Activate && s.resident == L);
  assert(HdTile_SwitchStep(&s, L, done) == kHdSwitchDo_Nothing);

  // Turning back while decoding keeps the old atlas.
  assert(HdTile_SwitchStep(&s, D, done) == kHdSwitchDo_Start && s.resident == L);
  assert(HdTile_SwitchStep(&s, L, run) == kHdSwitchDo_Abort && s.resident == L);
  // A new decoder has to wait for the old one.
  assert(HdTile_SwitchStep(&s, D, run) == kHdSwitchDo_Nothing);
  assert(HdTile_SwitchStep(&s, D, kHdDecode_Failed) == kHdSwitchDo_Discard);
  assert(s.failed == 0);
  assert(HdTile_SwitchStep(&s, D, run) == kHdSwitchDo_Start);
  // Turning back while uploading drops the partial atlas.
  assert(HdTile_SwitchStep(&s, D, done) == kHdSwitchDo_Release);
  assert(HdTile_SwitchStep(&s, D, done) == kHdSwitchDo_Alloc);
  assert(HdTile_SwitchStep(&s, D, done) == kHdSwitchDo_Upload);
  assert(HdTile_SwitchStep(&s, L, done) == kHdSwitchDo_Abort && s.resident == N);
  assert(HdTile_SwitchStep(&s, L, done) == kHdSwitchDo_Discard);
  assert(HdTile_SwitchStep(&s, L, done) == kHdSwitchDo_Start);

  // A group that failed is not tried again and does not disturb the other one.
  assert(HdTile_SwitchStep(&s, L, kHdDecode_Failed) == kHdSwitchDo_Discard);
  assert(s.failed == 1u << L);
  assert(HdTile_SwitchStep(&s, L, done) == kHdSwitchDo_Nothing);
  assert(HdTile_SwitchStep(&s, D, run) == kHdSwitchDo_Start);
  assert(HdTile_SwitchStep(&s, L, run) == kHdSwitchDo_Nothing && s.target == D);
  assert(HdTile_SwitchStep(&s, D, done) == kHdSwitchDo_Release);
  assert(HdTile_SwitchStep(&s, D, done) == kHdSwitchDo_Alloc);
  HdTile_SwitchFail(&s);
  assert(HdTile_SwitchStep(&s, D, done) == kHdSwitchDo_Discard);
  assert(HdTile_SwitchStep(&s, D, done) == kHdSwitchDo_Nothing && s.resident == N);
}

// The real loader with a stand-in for the GPU. Every PNG is filled with a
// colour made from its path.
static atomic_bool g_gate_closed, g_dark_broken;
static atomic_int g_images, g_slow_us;
static struct {
  uint8_t *rgba;
  int cols, w, h, entries, rows, allocs;
  bool out_of_memory;
} g_gpu;

static void SleepUs(int us) {
  struct timespec ts = {0, us * 1000L};
  nanosleep(&ts, NULL);
}

static uint32_t PathColour(const char *path) {
  uint32_t h = 2166136261u;
  for (; *path; path++) h = (h ^ (uint8_t)*path) * 16777619u;
  return h | 0xff000000u;
}

static uint8_t *FakeImage(const char *path, int *w, int *h) {
  while (atomic_load(&g_gate_closed)) SleepUs(50);
  if (atomic_load(&g_slow_us)) SleepUs(atomic_load(&g_slow_us));
  atomic_fetch_add(&g_images, 1);
  if (atomic_load(&g_dark_broken) && strstr(path, "darkworld")) return NULL;
  *w = *h = kHdTileSize;
  uint32_t *px = (uint32_t *)malloc(kHdTileSize * kHdTileSize * 4);
  for (int i = 0; i < kHdTileSize * kHdTileSize; i++) px[i] = PathColour(path);
  return (uint8_t *)px;
}

static void FakeRelease(void) {
  free(g_gpu.rgba);
  g_gpu.rgba = NULL;
}

static bool FakeAlloc(int cols, int w, int h, const uint8_t *meta, int entries) {
  assert(!g_gpu.rgba);  // never two atlases
  assert(meta && (size_t)w * (size_t)h * 4 <= 48u << 20);
  g_gpu.allocs++;
  if (g_gpu.out_of_memory) return false;
  g_gpu.rgba = (uint8_t *)malloc((size_t)w * (size_t)h * 4);
  g_gpu.cols = cols;
  g_gpu.w = w;
  g_gpu.h = h;
  g_gpu.entries = entries;
  g_gpu.rows = 0;
  return true;
}

static void FakeUpload(int w, int y, int rows, const uint8_t *rgba) {
  assert(g_gpu.rgba && w == g_gpu.w && y == g_gpu.rows && rows > 0 && y + rows <= g_gpu.h);
  assert((size_t)w * (size_t)rows * 4 <= 2u << 20);
  memcpy(g_gpu.rgba + (size_t)y * (size_t)w * 4, rgba, (size_t)w * (size_t)rows * 4);
  g_gpu.rows += rows;
}

static struct {
  int w, h, uploads, allocs;
  bool allocated, out_of_memory;
  uint8_t cells[kHdRoomCells][kHdShapeBytes];
} g_room_gpu;

static void FakeRoomsRelease(void) {
  g_room_gpu.allocated = false;
}

static bool FakeRoomsAlloc(int w, int h) {
  assert(!g_room_gpu.allocated);
  g_room_gpu.allocs++;
  g_room_gpu.allocated = !g_room_gpu.out_of_memory;
  g_room_gpu.w = w;
  g_room_gpu.h = h;
  g_room_gpu.uploads = 0;
  return g_room_gpu.allocated;
}

static void FakeRoomsUpload(int x, int y, const uint8_t *rgba) {
  assert(g_room_gpu.allocated && x + 32 <= g_room_gpu.w && y + 32 <= g_room_gpu.h);
  memcpy(g_room_gpu.cells[y / 32 * kHdShapeCols + x / 32], rgba, kHdShapeBytes);
  g_room_gpu.uploads++;
}

static const HdTileAtlasOps kFakeOps = {FakeRelease, FakeAlloc, FakeUpload,
                                        {FakeRoomsAlloc, FakeRoomsUpload, FakeRoomsRelease}};

static uint16_t *g_vram;

// One frame. Checks that a lookup only returns slots of the bound atlas.
static bool Frame(const HdTileRegistry *regs, int mod, int screen, int room) {
  HdTileFrameState fs = {.main_mod = (uint8_t)mod, .is_indoors = mod == 7, .inidisp = 15,
                         .overworld_screen = (uint16_t)screen, .main_tile_theme = 0x20,
                         .dungeon_room = (uint16_t)room, .snes_w = 256, .snes_h = 224};
  HdTile_SyncFrame(&fs);
  HdTileMatch m = {0};
  if (!HdTile_IsActive() ||
      !HdTile_LookupActiveCell(g_vram, 0, false, false, 0, 0, g_vram[0], &m)) return false;
  HdTileGroup group = HdTile_ResidentGroup();
  assert(group == HdTile_GroupOfScene(HdTile_ClassifyScene(&fs)));
  assert(g_gpu.rgba && g_gpu.rows == g_gpu.h && g_gpu.entries == regs[group].entry_count);
  assert(m.slot > 0 && m.slot <= g_gpu.entries);
  if (group == kHdTileGroup_Dark) {
    const HdTileEntry *e = &regs[group].entries[m.slot - 1];
    char path[kHdTileMaxPathLen + 64];
    snprintf(path, sizeof(path), PACK "/%s", e->frame_files[0]);
    int base = 0;
    for (int i = 0; i < m.slot - 1; i++) base += regs[group].entries[i].frame_count;
    uint32_t px;
    memcpy(&px, g_gpu.rgba + 4 * ((size_t)(base / g_gpu.cols * 66 + 33) * (size_t)g_gpu.w +
                                  (size_t)(base % g_gpu.cols * 66 + 33)), 4);
    assert(px == PathColour(path));
  }
  return true;
}

static void RunUntil(const HdTileRegistry *regs, int mod, int screen, int room, HdTileGroup group) {
  for (int i = 0; i < 60000 && HdTile_ResidentGroup() != group; i++) {
    Frame(regs, mod, screen, room);
    SleepUs(200);
  }
  assert(HdTile_ResidentGroup() == group);
}

static void PutBlock(const uint16_t words[4]) {
  g_vram[0] = words[0];
  g_vram[1] = words[1];
  g_vram[32] = words[2];
  g_vram[33] = words[3];
}

static void TestGroupLoading(void) {
  HdTileRegistry regs[kHdTileGroupCount];
  for (int g = 0; g < kHdTileGroupCount; g++) HdTile_RegistryInit(&regs[g]);
  assert(HdTile_LoadManifestGroups(regs, PACK "/manifest.json", NULL, 0));
  g_vram = (uint16_t *)calloc(0x8000, sizeof(uint16_t));
  const uint16_t grass[4] = {0x08aa, 0x08aa, 0x08aa, 0x08aa};
  HdTileMatch m;
  assert(HdTile_LookupByMap8Block(&regs[0], kHdScene_OverworldLightWorld, grass[0], grass[1], grass[2], grass[3], &m));
  assert(HdTile_LookupByMap8Block(&regs[1], kHdScene_OverworldDarkWorld, grass[0], grass[1], grass[2], grass[3], &m));
  PutBlock(grass);

  HdTile_SetMaxWait(0);
  // Loading a game in the dark world interrupts the light tiles of the title.
  atomic_store(&g_gate_closed, true);
  assert(HdTile_GroupsInit(PACK, 4096, FakeImage, &kFakeOps));
  assert(!Frame(regs, 0, 0, 0));
  assert(!Frame(regs, 9, 0x58, 0));
  atomic_store(&g_gate_closed, false);
  RunUntil(regs, 9, 0x58, 0, kHdTileGroup_Dark);
  assert(g_gpu.allocs == 1);
  assert(Frame(regs, 9, 0x58, 0));

  // Magic mirror back and forth: stock graphics, then the old atlas at once.
  atomic_store(&g_gate_closed, true);
  for (int i = 0; i < 5; i++) assert(!Frame(regs, 9, 0x18, 0));
  assert(HdTile_ResidentGroup() == kHdTileGroup_Dark);
  assert(Frame(regs, 9, 0x58, 0));
  assert(g_gpu.allocs == 1);
  atomic_store(&g_gate_closed, false);
  RunUntil(regs, 9, 0x18, 0, kHdTileGroup_Light);
  assert(Frame(regs, 9, 0x18, 0) && g_gpu.allocs == 2);

  // With a wait the first picture of the other world is complete.
  HdTile_SetMaxWait(60000);
  assert(Frame(regs, 9, 0x58, 0) && Frame(regs, 9, 0x18, 0));
  HdTile_SetMaxWait(0);

  // A cave of the dark world keeps the dark tiles for the way out.
  RunUntil(regs, 9, 0x58, 0, kHdTileGroup_Dark);
  int images = atomic_load(&g_images);
  for (int i = 0; i < 50; i++) assert(!Frame(regs, 7, 0x58, 0x11a));
  assert(HdTile_GetLinePixelForScreen(false, 0) == 0);
  assert(images == atomic_load(&g_images) && Frame(regs, 9, 0x58, 0));

  // Switched off: nothing is loaded.
  HdTile_SetEnabled(false);
  images = atomic_load(&g_images);
  for (int i = 0; i < 20; i++) assert(!Frame(regs, 9, 0x58, 0));
  assert(images == atomic_load(&g_images));
  HdTile_SetEnabled(true);

  // Random walk between the worlds with a decoder of varying speed.
  uint32_t rnd = 1;
  int drawn = 0;
  for (int i = 0; i < 400; i++) {
    rnd = rnd * 1103515245u + 12345u;
    uint32_t r = rnd >> 16;
    int frames = r & 0x400 ? 120 : (int)(r % 40);
    for (int k = 0; k < frames; k++) {
      switch ((r >> 6) & 3) {
        case 0: drawn += Frame(regs, 9, 0x18, 0); break;
        case 1: drawn += Frame(regs, 9, 0x58, 0); break;
        case 2: drawn += Frame(regs, 7, 0x58, 0x11a); break;
        case 3: drawn += Frame(regs, 14, 0x58, 0); break;
      }
      if (k % 4 == 0) SleepUs(100);
    }
    if (i % 97 == 96) assert(HdTile_GroupsInit(PACK, 4096, FakeImage, &kFakeOps));
  }
  assert(drawn > 0);

  // The renderer goes away while a tile is being decoded.
  atomic_store(&g_slow_us, 500);
  assert(HdTile_GroupsInit(PACK, 4096, FakeImage, &kFakeOps));
  for (int i = 0; i < 5; i++) Frame(regs, 9, 0x58, 0);
  images = atomic_load(&g_images);
  HdTile_GroupsDestroy();
  assert(atomic_load(&g_images) <= images + 2 && !g_gpu.rgba);
  assert(!Frame(regs, 9, 0x58, 0) && HdTile_ResidentGroup() == kHdTileGroup_None);
  atomic_store(&g_slow_us, 0);

  // A broken file only costs its own group, and is not read again and again.
  atomic_store(&g_dark_broken, true);
  assert(HdTile_GroupsInit(PACK, 4096, FakeImage, &kFakeOps));
  RunUntil(regs, 9, 0x18, 0, kHdTileGroup_Light);
  for (int i = 0; i < 200; i++) {
    assert(!Frame(regs, 9, 0x58, 0));
    SleepUs(200);
  }
  images = atomic_load(&g_images);
  for (int i = 0; i < 20; i++) assert(!Frame(regs, 9, 0x58, 0));
  assert(images == atomic_load(&g_images));
  assert(Frame(regs, 9, 0x18, 0));
  atomic_store(&g_dark_broken, false);

  // No memory on the GPU: stock graphics.
  assert(HdTile_GroupsInit(PACK, 4096, FakeImage, &kFakeOps));
  g_gpu.out_of_memory = true;
  g_gpu.allocs = 0;
  for (int i = 0; i < 60000 && !g_gpu.allocs; i++) {
    assert(!Frame(regs, 9, 0x18, 0));
    SleepUs(200);
  }
  for (int i = 0; i < 50; i++) assert(!Frame(regs, 9, 0x18, 0));
  assert(g_gpu.allocs == 1);
  g_gpu.out_of_memory = false;

  // A small GPU or a missing pack never starts.
  assert(!HdTile_GroupsInit(PACK, 1024, FakeImage, &kFakeOps));
  assert(!HdTile_GroupsInit("no-such-pack", 4096, FakeImage, &kFakeOps));
  assert(!Frame(regs, 9, 0x18, 0));
  HdTile_GroupsDestroy();
  for (int g = 0; g < kHdTileGroupCount; g++) HdTile_RegistryFree(&regs[g]);
  free(g_vram);
}

// ---------------------------------------------------------------------------
// Shape library of the rooms, with a small pack of its own.

static char g_room_root[64];

static void WriteFile(const char *name, const void *data, size_t size) {
  char path[256];
  snprintf(path, sizeof(path), "%s/%s", g_room_root, name);
  FILE *f = fopen(path, "wb");
  assert(f && fwrite(data, 1, size, f) == size);
  fclose(f);
}

static void WriteRoomManifest(long budget) {
  char text[1024];
  snprintf(text, sizeof(text),
           "{\"schema_version\":1,\"scale\":4,\"tile_size\":64,\"subtile_size\":32,"
           "\"max_atlas_dimension\":4096,\"max_total_decoded_bytes\":%ld,"
           "\"room_shapes\":{\"file\":\"s.bin\",\"note\":[1]},"
           "\"terrain_tiles\":[{\"id\":\"x\",\"file\":\"a.png\","
           "\"scene_group\":\"indoor_links_house\",\"map16_ids\":[],"
           "\"map8_words\":[\"0x0001\",\"0x0002\",\"0x0003\",\"0x0004\"],"
           "\"repeatable\":false,\"alpha_cutout\":false}]}", budget);
  WriteFile("manifest.json", text, strlen(text));
}

static uint8_t *RoomImage(const char *path, int *w, int *h) {
  assert(strstr(path, "a.png"));
  *w = *h = kHdTileSize;
  return (uint8_t *)calloc((size_t)*w * (size_t)*h, 4);
}

static void SyncRoom(int mod, int room) {
  HdTileFrameState fs = {.main_mod = (uint8_t)mod, .is_indoors = mod == 7, .inidisp = 15,
                         .main_tile_theme = 0x20, .overworld_screen = 0x2c,
                         .dungeon_room = (uint16_t)room, .snes_w = 256, .snes_h = 224};
  HdTile_SyncFrame(&fs);
}

static bool RoomsBecomeReady(void) {
  for (int i = 0; i < 500 && !HdTile_RoomShapesReady(); i++) {
    SyncRoom(7, 0x12);
    SleepUs(100);
  }
  return HdTile_RoomShapesReady();
}

static void TestRoomShapeKeys(void) {
  uint8_t px[64], back[64];
  for (int i = 0; i < 64; i++) px[i] = (uint8_t)((i * 7 + i / 9) & 15);
  uint16_t words[16];
  PackTile(px, words);
  HdShape_UnpackTile(words, back);
  assert(memcmp(px, back, 64) == 0);

  // All four mirrored versions share a key, and their flags lead back to one shape.
  uint8_t shape[4][64];
  uint64_t key[4];
  for (int f = 0; f < 4; f++) {
    uint8_t m[64], flags;
    const int fx = f & kHdTileFlag_HFlip ? 7 : 0, fy = f & kHdTileFlag_VFlip ? 7 : 0;
    for (int i = 0; i < 64; i++) m[i] = px[(i / 8 ^ fy) * 8 + (i % 8 ^ fx)];
    key[f] = HdRoom_ShapeKey(m, &flags);
    const int gx = flags & kHdTileFlag_HFlip ? 7 : 0, gy = flags & kHdTileFlag_VFlip ? 7 : 0;
    for (int i = 0; i < 64; i++) shape[f][i] = m[(i / 8 ^ gy) * 8 + (i % 8 ^ gx)];
    assert(key[f] == key[0] && memcmp(shape[f], shape[0], 64) == 0);
    assert(memcmp(shape[f], m, 64) <= 0);
  }
  // The same key as the pack tools: FNV-1a-64 of 64 zero bytes.
  memset(px, 0, sizeof(px));
  uint64_t zero = 0xcbf29ce484222325ull;
  for (int i = 0; i < 64; i++) zero *= 0x100000001b3ull;
  assert(HdRoom_ShapeKey(px, NULL) == zero);

  uint16_t cgram[kHdRoomPaletteColors] = {0x7fff, 0x001f, 16 << 5, 1 << 10};
  uint8_t rgba[kHdRoomPaletteColors * 4];
  HdRoom_PaletteRgba(cgram, rgba);
  static const uint8_t kExpected[16] = {255, 255, 255, 255, 255, 0, 0, 255, 0, 132, 0, 255, 0, 0, 8, 255};
  assert(memcmp(rgba, kExpected, 16) == 0);
}

static void TestRoomShapeOperand(void) {
  const uint32_t main_prov = HdTile_PackProvenance(7 | 3 << 12, 1, 2, kHdTileFlag_Shape | kHdTileFlag_HFlip);
  const uint32_t sub_prov = HdTile_PackProvenance(0xabc | 5 << 12, 6, 7,
                                                  kHdTileFlag_Shape | kHdTileFlag_VFlip | kHdTileFlag_Bg1);
  uint32_t prov, math;
  assert(HdTile_ResolveMathPixel(main_prov, sub_prov, 1, false, true, true, true, true, true,
                                 0x1111, 0x2222, &prov, &math));
  assert(prov == (main_prov | (uint32_t)kHdTileFlag_Math << 24));
  assert(math >> 24 == (kHdMathFlag_Shape | kHdMathFlag_Subtract | kHdMathFlag_Half));
  assert((math & 0xff) == 0xbc && (math >> 16 & 0xff) == (0xa | 5 << 4));
  assert((math >> 8 & 0xff) == (6 | 7 << 4 | 0x80));
  assert((HdTile_PackShapeOperand(HdTile_PackProvenance(1, 0, 0, kHdTileFlag_Shape | kHdTileFlag_HFlip),
                                  false, false) >> 8 & 0xff) == 8);
  // The ground under it comes along (entry 13 = 1 | 4 | 8, entry 2), and leaves position and flips alone.
  uint32_t under = HdTile_PackShapeOperand(
      HdTile_PackProvenance(1, 8 | 6, 7, kHdTileFlag_Shape | kHdTileFlag_Ground4 | kHdTileFlag_Ground8), false, true);
  assert(under >> 24 == (kHdMathFlag_Shape | kHdMathFlag_Half | 13 << kHdMathGroundShift));
  assert((under >> 8 & 0xff) == (6 | 7 << 4));
  under = HdTile_PackShapeOperand(HdTile_PackProvenance(1, 0, 8, kHdTileFlag_Shape), false, false);
  assert(under >> 24 == (kHdMathFlag_Shape | 2 << kHdMathGroundShift) && (under >> 8 & 0xff) == 0);
  // The fixed colour or a subscreen pixel without a shape stays a plain colour.
  assert(HdTile_ResolveMathPixel(main_prov, sub_prov, 1, false, true, false, false, false, false,
                                 0x1111, 0x2222, &prov, &math));
  assert(!(math >> 24 & kHdMathFlag_Shape));
  assert(HdTile_ResolveMathPixel(main_prov, HdTile_PackProvenance(9, 1, 1, 0), 1, false, true, true, true,
                                 false, false, 0x1111, 0x2222, &prov, &math));
  assert(!(math >> 24 & kHdMathFlag_Shape));
  // A shape shown through the subscreen alone.
  assert(!HdTile_ResolveMathPixel(0, sub_prov, 5, false, true, true, true, false, false, 0, 0x2222, &prov, &math));
  assert(prov == sub_prov && math == 0);
  // A black pixel of a shape: the outline may still cross it.
  assert(HdTile_ResolveMathPixel(main_prov, sub_prov, 1, false, true, true, true, true, false, 0x1111, 0, &prov, &math));
  assert(math == HdTile_PackShapeOperand(sub_prov, true, false));
  // The outline in an empty pixel counts, without a half and until something else is drawn there.
  const uint32_t over = sub_prov | (uint32_t)kHdTileFlag_Overhang << 24;
  assert(HdTile_ResolveMathPixel(main_prov, over, 1, false, true, true, false, false, false, 0x1111, 0, &prov, &math));
  assert(math == HdTile_PackShapeOperand(sub_prov, false, false));
  assert(HdTile_ResolveMathPixel(main_prov, over, 1, false, true, true, false, true, false, 0x1111, 0x7fff, &prov, &math));
  assert(math == HdTile_PackShapeOperand(sub_prov, true, false));
  assert(HdTile_ResolveMathPixel(main_prov, over, 1, false, true, true, true, false, false, 0x1111, 0x2222, &prov, &math));
  assert(!(math >> 24 & kHdMathFlag_Shape));
  assert(!HdTile_ResolveMathPixel(0, over, 5, false, true, true, false, false, false, 0, 0, &prov, &math));
  assert(prov == 0 && math == 0);
  HdTile_SetMathBackdrop(31 | 31 << 10);
  float backdrop[3];
  HdTile_GetMathBackdrop(backdrop);
  assert(backdrop[0] == 1.0f && backdrop[1] == 0.0f && backdrop[2] == 1.0f);
}

static void TestRoomShapesInRooms(void) {
  snprintf(g_room_root, sizeof(g_room_root), "/tmp/hd_rooms_%ld", (long)getpid());
  assert(mkdir(g_room_root, 0700) == 0);
  uint8_t a[64], b[64];
  for (int i = 0; i < 64; i++) {
    a[i] = (uint8_t)(i & 15);
    b[i] = (uint8_t)((i * i + i / 8) & 3);
  }
  uint8_t fa, fb;
  uint64_t ka = HdRoom_ShapeKey(a, &fa), kb = HdRoom_ShapeKey(b, &fb);
  assert(ka != kb);
  const uint64_t keys[2] = {ka < kb ? ka : kb, ka < kb ? kb : ka};
  const uint16_t refs[2] = {0, 1};
  static uint8_t shapes[2][kHdShapeBytes];
  uint8_t *const shape_a = shapes[ka < kb ? 0 : 1], *const shape_b = shapes[ka < kb ? 1 : 0];
  memset(shapes, 0, sizeof(shapes));
  shape_a[4] = 1;
  shape_b[4] = 2;
  shape_a[3] = 254;       // a floor
  shape_b[40 + 3] = 150;  // furniture with a shadow
  shape_b[512 * 4 + 3] = 254;  // and the foot of a row
  size_t file_size;
  uint8_t *file = BuildShapes(keys, refs, 2, (const uint8_t (*)[kHdShapeBytes])shapes, 2, &file_size);
  WriteFile("s.bin", file, file_size);
  const long budget = 66 * 66 * 4 + (kHdRoomCells + kHdSpriteCells) * (long)kHdShapeBytes;
  WriteRoomManifest(budget);

  const uint16_t adr = 0x2000;
  uint16_t *vram = (uint16_t *)calloc(0x8000, sizeof(uint16_t));
  uint16_t cgram[256] = {0};
  PackTile(a, vram + adr + 5 * 16);
  PackTile(b, vram + adr + 511 * 16);
  PackTile(b, vram + adr + 512 * 16);

  assert(HdTile_GroupsInit(g_room_root, 4096, RoomImage, &kFakeOps));
  assert(!HdTile_RoomShapesReady() && !HdTile_IsActive());
  // Switched off: nothing is loaded.
  HdTile_SetEnabled(false);
  assert(!RoomsBecomeReady() && !g_room_gpu.allocated);
  HdTile_SetEnabled(true);
  assert(RoomsBecomeReady());
  assert(g_room_gpu.w == 1024 && g_room_gpu.h == kHdRoomCells && g_room_gpu.uploads == 0);

  HdTileMatch m;
  SyncRoom(7, 0x12);
  assert(HdTile_IsActive());
  // Nothing before this frame's graphics are known.
  assert(!HdTile_LookupActiveCell(vram, 0, false, false, 0, 0, 5, &m));
  HdTile_SyncGraphics(vram, 0x7000, 0x7000, cgram);  // beyond the VRAM
  assert(!HdTile_LookupActiveCell(vram, 0, false, false, 0, 0, 5, &m));
  HdTile_SyncGraphics(vram, adr, 0x7000, cgram);
  assert(g_room_gpu.uploads == 2);
#define CELL_IS(shape) (memcmp(g_room_gpu.cells[(m.slot & 0xfff) - 1], shape, kHdShapeBytes) == 0)
  for (int flip = 0; flip < 4; flip++) {
    const uint16_t word = (uint16_t)(5 | 6 << 10 | 0x2000 | flip << 14);
    assert(HdTile_LookupActiveCellForLayer(vram, 0, false, false, 9, 9, word, true, (uint8_t)(flip & 1), &m));
    assert(CELL_IS(shape_a) && m.slot >> 12 == 6 && m.origin_x == 0 && m.origin_y == 0);
    assert(m.flags == (kHdTileFlag_Shape | (fa ^ flip)));
  }
  assert(HdTile_LookupActiveCell(vram, 0, false, false, 0, 0, 511, &m) && CELL_IS(shape_b));
  assert(!HdTile_LookupActiveCell(vram, 0, false, false, 0, 0, 512, &m));
  assert(!HdTile_LookupActiveCell(vram, 0, false, false, 0, 0, 4, &m));
  assert(!HdTile_FillsBackdrop(5));

  // Animation, doors, another tileset: the new content counts at once.
  PackTile(b, vram + adr + 5 * 16);
  SyncRoom(7, 0x12);
  HdTile_SyncGraphics(vram, adr, 0x7000, cgram);
  assert(HdTile_LookupActiveCell(vram, 0, false, false, 0, 0, 5, &m) && CELL_IS(shape_b));
  vram[adr + 5 * 16] ^= 1;
  SyncRoom(7, 0x12);
  HdTile_SyncGraphics(vram, adr, 0x7000, cgram);
  assert(!HdTile_LookupActiveCell(vram, 0, false, false, 0, 0, 5, &m));

  // Furniture (b) names the floor (a) that shows through it, on both screens.
  PackTile(a, vram + adr + 6 * 16);
  PackTile(b, vram + adr + 7 * 16);
  for (int i = 0; i < 32 * 32; i++) vram[i] = 9;
  vram[4 * 32 + 6] = 6 | 3 << 10 | 0x4000;
  SyncRoom(7, 0x12);
  HdTile_SyncGraphics(vram, adr, 0x7000, cgram);
  assert(HdTile_LookupActiveCellForLayer(vram, 0, false, false, 4, 4, 7, false, 1, &m));
  assert(m.origin_x == 1 && m.origin_y == 0 && !(m.flags & (kHdTileFlag_Ground4 | kHdTileFlag_Ground8)));
  uint16_t grounds[kHdRoomGrounds][2];
  assert(HdTile_Grounds(grounds) == 1 && grounds[0][0] >> 12 == 3 && grounds[0][1] == (fa ^ 1));
  assert(HdTile_LookupActiveCellForLayer(vram, 0, false, false, 5, 4, 7, false, 1, &m) && !m.origin_x);
  assert(HdTile_LookupActiveCellForLayer(vram, 0, false, false, 4, 4, 7, true, 1, &m) && m.origin_x == 1);
  assert(HdTile_LookupActiveCellForLayer(vram, 0, false, false, 4, 4, 6, false, 1, &m) && !m.origin_x);
  // No floor on its own map: the one on the other map.
  assert(HdTile_LookupActiveCellForLayer(vram, 0x1000, false, false, 4, 4, 7, false, 0, &m) && m.origin_x == 1);
  assert(HdTile_LookupActiveCellForLayer(vram, 0x1000, false, false, 5, 4, 7, false, 0, &m) && !m.origin_x);
  // One behind the other: between the top (10, 4) and the floor lies the foot from (10, 6).
  vram[4 * 32 + 10] = 7 | 1 << 10;
  vram[6 * 32 + 10] = 7 | 5 << 10 | 0x4000;
  SyncRoom(7, 0x12);
  HdTile_SyncGraphics(vram, adr, 0x7000, cgram);
  assert(HdTile_LookupActiveCellForLayer(vram, 0, false, false, 10, 4, 7 | 1 << 10, false, 1, &m));
  assert(m.origin_x == 0 && m.origin_y == 1 && m.slot >> 12 == 1);  // the second entry
  assert(HdTile_Grounds(grounds) == 2 && grounds[0][0] >> 12 == 3 && grounds[0][1] >> 8 == 0);
  assert(grounds[1][0] >> 12 == 5 && grounds[1][1] == ((fb ^ 1) | 1 << 8));
  assert(HdTile_LookupActiveCellForLayer(vram, 0, false, false, 10, 6, 7 | 5 << 10 | 0x4000, false, 1, &m));
  assert(m.origin_x == 1 && m.origin_y == 0 && HdTile_Grounds(grounds) == 2);  // the foot in front: only floor
  memset(vram, 0, 32 * 32 * sizeof(uint16_t));

  // Tiles made for Link's house win there, shapes fill the rest.
  vram[0] = 1; vram[1] = 2; vram[32] = 3; vram[33] = 4;
  PackTile(a, vram + adr + 16);
  SyncRoom(7, 0x104);
  HdTile_SyncGraphics(vram, adr, 0x7000, cgram);
  assert(HdTile_ResidentGroup() == kHdTileGroup_Light);
  assert(HdTile_LookupActiveCell(vram, 0, false, false, 0, 0, 1, &m) && !(m.flags & kHdTileFlag_Shape));
  assert(HdTile_LookupActiveCell(vram, 0, false, false, 9, 9, 1, &m) && (m.flags & kHdTileFlag_Shape));
  SyncRoom(7, 0x12);
  HdTile_SyncGraphics(vram, adr, 0x7000, cgram);
  assert(HdTile_LookupActiveCell(vram, 0, false, false, 0, 0, 1, &m) && (m.flags & kHdTileFlag_Shape));

  // The menus add their text layer with 2 bits per pixel and its own palettes.
  // Such a tile is found if its upper two planes are empty in the library, too.
  uint16_t planes[16];
  PackTile(b, planes);
  bool two_bits = true;
  for (int i = 8; i < 16; i++) two_bits = two_bits && !planes[i];
  assert(two_bits);
  memcpy(vram + 0x7000 + 9 * 8, planes, 16);
  memcpy(vram + 0x7000 + 0x119 * 8, planes, 16);  // the floor number, shown in the room itself
  memcpy(vram + 0x7000 + 0x150 * 8, planes, 16);  // the letters are behind the first 256 tiles
  PackTile(b, vram + adr + 0x305 * 16);           // the dungeon map uses these on the background
  for (int sub = 1; sub <= 3; sub++) {
    HdTileFrameState st = {.main_mod = 14, .sub_mod = (uint8_t)sub, .saved_mod = 7, .is_indoors = 1,
                           .dungeon_room = 0x12, .inidisp = 15, .snes_w = 256, .snes_h = 224};
    HdTile_SyncFrame(&st);
    HdTile_SyncGraphics(vram, adr, 0x7000, cgram);
    assert(HdTile_LookupTextCell(9, &m) == (sub == 1));  // the map needs the first ones itself
    assert(HdTile_LookupActiveCell(vram, 0, false, false, 0, 0, 0x305, &m) == (sub == 3));
    if (sub == 3) assert(CELL_IS(shape_b));
    assert(HdTile_LookupTextCell(0x150 | 5 << 10 | 0x4000, &m) == (sub != 2));  // 2 is the dialogue
    if (sub != 2) assert(CELL_IS(shape_b) && m.slot >> 12 == 13 && (m.flags & kHdTileFlag_Shape));
    assert(!HdTile_LookupTextCell(300, &m));
    assert(HdTile_LookupTextCell(0x119, &m) && CELL_IS(shape_b));
    assert(HdTile_LookupActiveCell(vram, 0, false, false, 0, 0, 1, &m));
  }
  SyncRoom(7, 0x12);
  HdTile_SyncGraphics(vram, adr, 0x7000, cgram);
  assert(HdTile_LookupTextCell(0xa119, &m) && CELL_IS(shape_b));
  assert(!HdTile_LookupTextCell(9, &m) && !HdTile_LookupTextCell(0x150, &m));
  // A room that loads behind a dark screen has all its cells before it shows up.
  PackTile(b, vram + adr + 77 * 16);
  HdTileFrameState dark = {.main_mod = 6, .is_indoors = 1, .inidisp = 0x80, .snes_w = 256, .snes_h = 224};
  HdTile_SyncFrame(&dark);
  HdTile_SyncGraphics(vram, adr, 0x7000, cgram);
  assert(!HdTile_IsActive() && !HdTile_LookupActiveCell(vram, 0, false, false, 0, 0, 77, &m));

  // Outdoors only on the two Death Mountains, there on every layer.
  static const uint8_t kScreens[] = {0x00, 0x03, 0x05, 0x07, 0x04, 0x40, 0x43, 0x45, 0x47, 0x5b};
  for (int i = 0; i < 10; i++) {
    HdTileFrameState st = {0};
    st.main_mod = 9;
    st.main_tile_theme = kScreens[i] & 0x40 ? 0x21 : 0x20;
    st.overworld_screen = kScreens[i];
    st.inidisp = 0x0f;
    st.snes_w = 256;
    st.snes_h = 224;
    HdTile_SyncFrame(&st);
    HdTile_SyncGraphics(vram, adr, 0x7000, cgram);
    const int low = kScreens[i] & 0x3f;
    const bool mountain = low == 3 || low == 5 || low == 7;
    for (uint8_t layer = 0; layer < 2; layer++)
      assert(HdTile_LookupActiveCellForLayer(vram, 0, false, false, 9, 9, 1, true, layer, &m) == mountain);
    if (!mountain) continue;
    assert(m.flags & kHdTileFlag_Shape);
    // The gap of a shape keeps the sky of the subscreen.
    const uint32_t shape = HdTile_PackProvenance(m.slot, 1, 2, m.flags);
    HdTile_BeginLine(0);
    HdTile_SetLinePixelForScreen(false, 8, shape);
    HdTile_SetLinePixelForScreen(true, 8, shape ^ 1u << 8);
    HdTile_ApplyLineMathPixel(8, 5, false, true, true, true, false, false, 0, 0x1234);
    assert(HdTile_GetLinePixelForScreen(false, 8) == (shape ^ 1u << 8));
  }

  // Only while switched on.
  HdTile_SetEnabled(false);
  SyncRoom(7, 0x12);
  HdTile_SyncGraphics(vram, adr, 0x7000, cgram);
  assert(!HdTile_IsActive());
  HdTile_SetEnabled(true);
  HdTile_GroupsDestroy();
  assert(!g_room_gpu.allocated && !HdTile_RoomShapesReady());

  // Broken libraries leave the rooms to the stock graphics and Link's house as it was.
  for (int broken = 0; broken < 5; broken++) {
    g_room_gpu.out_of_memory = broken == 1;
    // One 66x66 tile fits, the tile and the cells do not.
    WriteRoomManifest(broken == 2 ? budget - 1 : budget);
    if (broken == 0) WriteFile("s.bin", "MPSL", 4);
    if (broken == 3) WriteFile("s.bin", file, file_size - 1);
    g_room_gpu.allocs = 0;
    assert(HdTile_GroupsInit(g_room_root, 4096, RoomImage, &kFakeOps));
    assert(RoomsBecomeReady() == (broken == 4));
    assert(g_room_gpu.allocs <= 1 && g_room_gpu.allocated == (broken == 4));
    WriteFile("s.bin", file, file_size);
    SyncRoom(7, 0x104);
    HdTile_SyncGraphics(vram, adr, 0x7000, cgram);
    assert(HdTile_LookupActiveCell(vram, 0, false, false, 0, 0, 1, &m) && !(m.flags & kHdTileFlag_Shape));
    SyncRoom(7, 0x12);
    assert(HdTile_IsActive() == (broken == 4));
  }
  HdTile_GroupsDestroy();

  HdTileRegistry reg;
  HdTile_RegistryInit(&reg);
  static const char *const kBadShapes[] = {"1", "{}", "{\"file\":\"\"}", "{\"file\":\"../a\"}", "{\"file\":1}"};
  for (int i = 0; i < 10; i++) {
    char text[512];
    snprintf(text, sizeof(text),
             "{\"schema_version\":1,\"scale\":4,\"tile_size\":64,\"subtile_size\":32,"
             "\"max_atlas_dimension\":2048,\"max_total_decoded_bytes\":1000,\"%s_shapes\":%s}", i < 5 ? "room" : "sprite", kBadShapes[i % 5]);
    assert(!HdTile_RegistryLoadManifestString(&reg, text, NULL, 0));
  }
  free(vram);
  free(file);
  static const char *const kFiles[] = {"manifest.json", "s.bin"};
  for (int i = 0; i < 2; i++) {
    char path[256];
    snprintf(path, sizeof(path), "%s/%s", g_room_root, kFiles[i]);
    remove(path);
  }
  rmdir(g_room_root);
}

// A room of characters: '#' wall, '.' floor, '-' and '|' edges of the floor, 'o' furniture.
static bool TextWord(void *ctx, int tx, int ty, uint16_t *out_word) {
  const char *const *rows = (const char *const *)ctx;
  if (tx < 0 || ty < 0 || tx >= 12 || ty >= 8) return false;
  *out_word = (uint16_t)(rows[ty][tx] | tx << 8 | ty << 12);
  return true;
}

static int TextKind(void *ctx, uint16_t word) {
  (void)ctx;
  switch (word & 0xff) {
    case '.': return kHdShapeGround_Floor;
    case '-': return kHdShapeGround_AlongX;
    case '|': return kHdShapeGround_AlongY;
    case '=': return kHdShapeGround_Border;
    case ':': return kHdShapeGround_Carpet;
    case '~': return kHdShapeGround_Last;
    case 'o': return kHdShapeGround_SeeThrough;
    case 'G': return kHdShapeGround_SeeThrough | kHdShapeGround_Border;
    case 'S': return kHdShapeGround_SeeThrough | kHdShapeGround_Stands;
    case 'B': return kHdShapeGround_Row;
    case 'I': return kHdShapeGround_Column;
    default: return kHdShapeGround_None;
  }
}

// A column of characters: 'D' top, 'M' body and 'F' foot of a barrel, 'm' body with priority,
// 'd', 'n' and 'f' the mirrored half.
static bool ColumnWord(void *ctx, int tx, int ty, uint16_t *out_word) {
  const char *column = (const char *)ctx;
  if (tx != 0 || ty < 0 || ty >= (int)strlen(column)) return false;
  static const char kMirrored[] = "dDnMfF";
  const char *mirrored = strchr("dnf", column[ty]) ? strchr(kMirrored, column[ty]) : NULL;
  *out_word = column[ty] == 'm' ? 'M' | 0x2000 : mirrored ? mirrored[1] | 0x4000 : (uint8_t)column[ty];
  return true;
}

static int ColumnKind(void *ctx, uint16_t word) {
  (void)ctx;
  switch (word & 0xff) {
    case '.': return kHdShapeGround_Floor;
    case 'F': return kHdShapeGround_SeeThrough | kHdShapeGround_Foot;
    default: return kHdShapeGround_SeeThrough;
  }
}

static void TestThingsInARow(void) {
  static const struct { const char *column, *want; } kCases[] = {
    // want: 'x' where the foot of the one behind shows, 'h' mirrored
    {".DMF.", "....."}, {".DMDMF.", "...x..."}, {".DMDMDMF.", "...x.x..."},
    {"DMDMF", "..x.."},            // at the edges of the room
    {".DmDMF.", "...x..."},        // priority does not matter
    {".DMFDMF.", "........"},      // a gap between them
    {".DMFDMDMF.", "......x..."},
    {".DMDM.", "......"},          // not loaded yet, or no foot at all
    {"DMDM", "...."},
    {"MDMF", ".x.."},              // the top of the one behind lies outside
    {".DMdnf.", "...x..."}, {".dnDMF.", "...h..."},  // half a barrel to the side
    {".DMdnDMF.", "...x.h..."}, {".dndnf.", "...h..."},
    {".oDMF.", "......"}, {"........", "........"},
  };
  for (size_t i = 0; i < sizeof(kCases) / sizeof(kCases[0]); i++)
    for (int y = 0; kCases[i].column[y]; y++) {
      uint16_t w = 0;
      const bool found = HdRoom_FindBehind(ColumnWord, ColumnKind, (void *)kCases[i].column, 0, y, &w);
      const char want = kCases[i].want[y];
      assert(found == (want != '.') && w == (found ? 'F' | (want == 'h' ? 0x4000 : 0) : 0));
    }
}

static void TestGroundUnderFurniture(void) {
  float tone[3] = {0};
  HdTile_StepTone(tone, false, (const uint8_t[3]){100, 80, 60});
  assert(tone[0] == 100 && tone[2] == 60);
  HdTile_StepTone(tone, true, (const uint8_t[3]){140, 80, 20});
  assert(tone[0] == 110 && tone[1] == 80 && tone[2] == 50);

  static const char *const kRoom[8] = {"############", "#+--oo----+#", "#|..oo....|#", "#o........|#",
                                       "#o..ooooo.|#", "#|..ooooo.|#", "#+-o=-----+#", "############"};
  uint16_t w;
#define GROUND(x, y) (HdRoom_FindGround(TextWord, TextKind, (void *)kRoom, x, y, false, &w))
#define AT(x, y) (w == (uint16_t)(kRoom[y][x] | (x) << 8 | (y) << 12))
  assert(GROUND(4, 1) && AT(3, 1));  // the edge goes on behind the furniture
  assert(GROUND(5, 1) && AT(6, 1));
  assert(GROUND(1, 3) && AT(1, 2));
  assert(GROUND(1, 4) && AT(1, 5));
  assert(GROUND(3, 6) && AT(2, 6));
  // In the room: the floor two tiles on, never the edge behind it.
  assert(GROUND(4, 2) && (w & 0xff) == '.' && !((w >> 8 & 15) & 1) && !(w >> 12 & 1));
  assert(GROUND(5, 2) && (w & 0xff) == '.' && (w >> 8 & 1) && !(w >> 12 & 1));
  assert(GROUND(6, 5) && (w & 0xff) == '.' && !(w >> 8 & 1) && (w >> 12 & 1));
  static const char *const kBare[8] = {"############", "############", "############", "############",
                                       "####o#######", "############", "############", "############"};
  assert(!HdRoom_FindGround(TextWord, TextKind, (void *)kBare, 4, 4, false, &w));
  // A carpet: furniture stands on it, its fringes lie on the floor.
  static const char *const kPool[8] = {"            ", "            ", "    :       ", "            ",
                                       "    o       ", "            ", "    .       ", "            "};
  assert(HdRoom_FindGround(TextWord, TextKind, (void *)kPool, 4, 4, false, &w) && (w & 0xff) == '.');
  // Moving ground only where there is no other, however near it is.
  static const char *const kBelt[8] = {"            ", "            ", "            ", "            ",
                                       "    oo~~    ", "            ", "    ~       ", "            "};
  assert(HdRoom_FindGround(TextWord, TextKind, (void *)kBelt, 4, 4, false, &w) && w == (uint16_t)('~' | 4 << 8 | 6 << 12));
  static const char *const kBank[8] = {"            ", "            ", "            ", "            ",
                                       "    oo~~    ", "            ", "    ~     . ", "            "};
  assert(HdRoom_FindGround(TextWord, TextKind, (void *)kBank, 4, 4, false, &w) && (w & 0xff) == '.');
  // A curb between: the ground on this side of it, whichever it is.
  static const char *const kStage[8] = {"############", "############", "############", "############",
                                        "..#oo:::####", "############", "############", "############"};
  assert(HdRoom_FindGround(TextWord, TextKind, (void *)kStage, 3, 4, false, &w) && w == (uint16_t)(':' | 5 << 8 | 4 << 12));
  assert(HdRoom_FindGround(TextWord, TextKind, (void *)kStage, 4, 4, false, &w) && w == (uint16_t)(':' | 6 << 8 | 4 << 12));
  // Barrels between shelves behind a carpet stand on the floor, all their rows.
  static const char *const kBarrels[8] = {"############", "###oo#######", "###oo#######", "###GG#######",
                                          "###::#######", "###::#######", "###GG#######", "###.########"};
  assert(HdRoom_FindGround(TextWord, TextKind, (void *)kBarrels, 3, 1, false, &w) && w == (uint16_t)('.' | 3 << 8 | 7 << 12));
  // Shut in at the top only: the same ground as the lower half.
  static const char *const kTorch[8] = {"############", "############", "####oo######", "####oo::::##",
                                        "####oo::::##", "############", "....##......", "............"};
  assert(HdRoom_FindGround(TextWord, TextKind, (void *)kTorch, 4, 2, false, &w) && w == (uint16_t)(':' | 6 << 8 | 4 << 12));
  // At the wall, shut in: the floor in front, not the nearest one.
  static const char *const kShut[8] = {"############", "####o#.#####", "############", "############",
                                       "############", "####.#######", "############", "############"};
  assert(HdRoom_FindGround(TextWord, TextKind, (void *)kShut, 4, 1, false, &w) && w == (uint16_t)('.' | 4 << 8 | 5 << 12));
  static const char *const kRug[8] = {"############", "#+=======-+#", "#|=:::::=.|#", "#|=:::::=.|#",
                                      "#|=::o::=.|#", "#|=:::::=.|#", "#|=======.|#", "############"};
  assert(HdRoom_FindGround(TextWord, TextKind, (void *)kRug, 5, 4, false, &w) && (w & 0xff) == ':');
  assert(HdRoom_FindGround(TextWord, TextKind, (void *)kRug, 7, 4, true, &w) && w == (uint16_t)('.' | 9 << 8 | 4 << 12));
  assert(HdRoom_FindGround(TextWord, TextKind, (void *)kRug, 5, 1, true, &w) && w == (uint16_t)('-' | 9 << 8 | 1 << 12));
  // A statue in front of a wall: the bricks go on behind its head, the floor behind its feet.
  static const char *const kGuard[8] = {"############", "BBBSSBBSSBB#", "...SS..SS...", "...SS..SS...",
                                        "I...........", "SS..........", "SS..........", "I..........."};
  #define BEHIND(x, y, c, cx, cy) \
    (HdRoom_FindGround(TextWord, TextKind, (void *)kGuard, x, y, false, &w) && \
     w == (uint16_t)((c) | (cx) << 8 | (cy) << 12))
  assert(BEHIND(3, 1, 'B', 5, 1) && BEHIND(4, 1, 'B', 6, 1) && BEHIND(8, 1, 'B', 10, 1));
  assert(BEHIND(0, 5, 'I', 0, 7) && BEHIND(0, 6, 'I', 0, 7));
  assert(HdRoom_FindGround(TextWord, TextKind, (void *)kGuard, 3, 2, false, &w) && (w & 0xff) == '.');
  // Only for what stands there: a slanted wall ends beside the curb.
  static const char *const kSlant[8] = {"############", "BBBo........", "............", "............",
                                        "............", "............", "............", "............"};
  assert(HdRoom_FindGround(TextWord, TextKind, (void *)kSlant, 3, 1, false, &w) && (w & 0xff) == '.');
  #undef BEHIND
#undef GROUND
#undef AT

  static uint8_t rgba[kHdShapeBytes];
  memset(rgba, 255, sizeof(rgba));
  assert(HdShape_Ground(rgba) == kHdShapeGround_None);
  for (int i = 0; i < 6; i++) {
    rgba[i * 4 + 3] = 254;
    assert(HdShape_Ground(rgba) == kHdShapeGround_Floor + i);
  }
  rgba[512 * 4 + 3] = 254;
  assert(HdShape_Ground(rgba) == (kHdShapeGround_Last | kHdShapeGround_Foot));
  rgba[512 * 4 + 3] = 255;
  rgba[513 * 4 + 3] = 254;
  assert(HdShape_Ground(rgba) == (kHdShapeGround_Last | kHdShapeGround_Row));
  rgba[513 * 4 + 3] = 255, rgba[514 * 4 + 3] = 254;
  assert(HdShape_Ground(rgba) == (kHdShapeGround_Last | kHdShapeGround_Column));
  rgba[514 * 4 + 3] = 255, rgba[800 * 4 + 3] = 253;
  assert(HdShape_Ground(rgba) == (kHdShapeGround_Last | kHdShapeGround_SeeThrough | kHdShapeGround_Stands));
  rgba[800 * 4 + 3] = 255;
  rgba[900 * 4 + 3] = 129;
  assert(HdShape_Ground(rgba) == (kHdShapeGround_Last | kHdShapeGround_SeeThrough));
}

static void TestPackLimits(void) {
  // An atlas or metadata row beyond the GPU limit keeps the stock graphics.
  assert(HdTile_FitsTextureLimit(2640, 2574, 1482, 4096));
  assert(HdTile_FitsTextureLimit(4096, 4096, 4096, 4096));
  assert(!HdTile_FitsTextureLimit(2640, 1980, 1482, 2048));
  assert(!HdTile_FitsTextureLimit(1980, 2640, 1482, 2048));
  assert(!HdTile_FitsTextureLimit(1980, 1980, 2049, 2048));
  assert(!HdTile_FitsTextureLimit(66, 66, 1, 0));

  HdTileRegistry reg;
  HdTile_RegistryInit(&reg);
  HdTileEntry e = {.scene_group = kHdScene_OverworldLightWorld, .map16_count = 1};
  snprintf(e.file, sizeof(e.file), "tiles/a.png");
  for (int i = 0; i <= kHdTileMaxEntries; i++) {
    snprintf(e.id, sizeof(e.id), "t%d", i);
    e.map16_ids[0] = (uint16_t)i;
    for (int q = 0; q < 4; q++) e.map8_words[q] = (uint16_t)i;
    assert(HdTile_RegistryAddTile(&reg, &e) == (i < kHdTileMaxEntries));
  }
  assert(reg.entry_count == 3072);
  // The other group has a limit of its own.
  e.scene_group = kHdScene_OverworldDarkWorld;
  for (int i = 0; i <= kHdTileMaxEntries; i++) {
    snprintf(e.id, sizeof(e.id), "d%d", i);
    e.map16_ids[0] = (uint16_t)i;
    assert(HdTile_RegistryAddTile(&reg, &e) == (i < kHdTileMaxEntries));
  }
  assert(reg.entry_count == 6144 && reg.group_count[kHdTileGroup_Dark] == 3072);
  assert(HdTile_LookupByMap16(&reg, kHdScene_OverworldDarkWorld, 3071) == 6144);
  for (int i = 0; i < kHdTileMaxEntries; i += 511)
    assert(HdTile_LookupByMap16(&reg, kHdScene_OverworldLightWorld, i) == i + 1);
  uint16_t slot = 0;
  uint8_t lx = 0, ly = 0, flags = 0;
  HdTile_UnpackProvenance(HdTile_PackProvenance(kHdTileMaxEntries, 3, 4, 0), &slot, &lx, &ly, &flags);
  assert(slot == kHdTileMaxEntries);
  HdTile_RegistryFree(&reg);
}

int main(void) {
  TestThingsInARow();
  TestGroundUnderFurniture();
  TestPackLimits();
  TestGroupSplit();
  TestWantedGroup();
  TestMountainColours();
  TestPaletteEffect();
  TestSwitchSteps();
  TestGroupLoading();
  TestRoomShapeKeys();
  TestRoomShapeOperand();
  TestRoomShapesInRooms();
  TestCastleLayout();
  TestTerrainEdges();
  TestCrownSeam();
  TestGrassAndCanopy();
  TestBankAndBridgeOrientation();
  TestGrassShadowContinuity();
  TestTurretFlanks();
  TestParapetEnds();
  TestAreaAtTile();
  TestDesertVariants();
  TestDarkVariants();
  TestWallEdges();
  TestShallowWater();
  TestCliffContinuations();
  TestCroppedShadows();
  TestGroundBalance();
  TestLoadBundledManifestAndLookups();
  TestAutoFlipVariantsAndPrecedence();
  TestManifestValidationRejections();
  TestSceneClassification();
  TestVramAlignmentAndWraparound();
  TestProvenanceAndAtlasUvMath();
  TestForceBlankDisablesRuntime();
  TestCompositeModeSelection();
  TestMaterialAndTileMeanHelpers();
  TestLightingParamsAndLifecycle();
  TestEnableDisableToggleAndSync();
  TestAnimationsAndDynamicPropTransitions();
  TestNightRainColorMathAndSubscreen();
  printf("hd_tile_layer_test: ALL PASSED\n");
  return 0;
}
