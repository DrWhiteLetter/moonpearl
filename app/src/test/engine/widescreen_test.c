// Plays the real engine with random input and checks what the wide picture (patch 0037)
// must not break. Needs the assets and the reference saves, see scripts/test_engine.sh.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "src/types.h"
#include "src/variables.h"
#include "src/zelda_rtl.h"
#include "src/features.h"
#include "src/messaging.h"
#include "src/overworld.h"
#include "snes/ppu.h"
#include "hd_dungeon_map.h"

void TestLoadAssets(const char *filename);
void SaveLoadSlot(int cmd, int which);
void PatchCommand(char cmd);
void ZeldaSaveSnapshot(SaveLoadFunc *func, void *ctx);
void ZeldaLoadSnapshot(SaveLoadFunc *func, void *ctx);
extern uint32 g_wanted_zelda_features;

enum { kExtra = 96, kWidth = 256 + kExtra * 2, kFirstSave = 257 };

static uint32 g_picture[240 * 4][kWidth * 4];
static int g_failures, g_dir, g_dir_left;

static void Check(bool ok, const char *what, int save, int frame) {
  if (ok)
    return;
  fprintf(stderr, "FAIL %s (save %d, frame %d, area %x, room %x)\n", what, save, frame,
          overworld_screen_index, dungeon_room_index);
  g_failures++;
}

static void Draw(void) {
  ZeldaDrawPpuFrame((uint8 *)g_picture, sizeof(g_picture[0]),
                    kPpuRenderFlags_NewRenderer | kPpuRenderFlags_NoSpriteLimits);
}

static void Load(int save, int seed) {
  SaveLoadSlot(2, save);  // kSaveLoad_Load
  PatchCommand('l');      // stop its replay
  srand(seed);
  g_dir = g_dir_left = 0;
}

static void Walk(bool sideways) {
  static const int kDirs[4] = {16, 32, 64, 128};
  if (g_dir_left-- <= 0) {
    g_dir = sideways && rand() % 4 ? kDirs[2 + rand() % 2] : kDirs[rand() % 4];
    g_dir_left = 40 + rand() % 200;
  }
  cheatWalkThroughWalls = true;
  link_health_current = link_health_capacity = 0xa0;
  ZeldaRunFrame(g_dir);
}

static uint64_t Hash(const void *data, size_t size) {
  uint64_t h = 1469598103934665603ull;
  for (size_t i = 0; i < size / 8; i++)
    h = (h ^ ((const uint64_t *)data)[i]) * 1099511628211ull;
  return h;
}

// Fast forward draws fewer frames. The game has to go on exactly the same.
static void TestDrawingRate(void) {
  for (int save = kFirstSave; save < kFirstSave + 12; save += 2) {
    uint64_t hash[2];
    for (int k = 0; k < 2; k++) {
      Load(save, save);
      for (int f = 0; f < 2500; f++) {
        Walk(true);
        if (k == 0 || f % 8 == 0)
          Draw();
      }
      hash[k] = Hash(g_ram, 0x20000);
    }
    Check(hash[0] == hash[1], "the drawing rate changes the game", save, 2500);
  }
}

// A small area is never loaded again while Link is in it: its tilemap has to be right.
static void TestTilemap(void) {
  int changes = 0;
  for (int save = kFirstSave + 1; save < kFirstSave + 11; save++) {
    Load(save, 7 + save);
    int before = 0, side = 0;
    for (int f = 0; f < 5000 && main_module_index == 9; f++) {
      Walk(true);
      Draw();
      if (submodule_index == 1)
        side = overworld_screen_transition;
      // Walking through walls can leave the camera outside of the area.
      bool inside = BG2HOFS_copy2 >= ow_scroll_vars0.xstart && BG2HOFS_copy2 <= ow_scroll_vars0.xend &&
                    BG2VOFS_copy2 >= ow_scroll_vars0.ystart && BG2VOFS_copy2 <= ow_scroll_vars0.yend;
      if (submodule_index == 0 && before == 8 && side >= 2 && inside && !overworld_area_is_big &&
          !(overworld_screen_index & 0x80)) {
        const uint16 *map8 = GetMap16toMap8Table();
        int bad = 0;
        for (int y = 0; y < 64; y++)
          for (int x = 0; x < 64; x++) {
            int sc = g_zenv.ppu->bgLayer[1].tilemapAdr + (y & 32 ? 0x800 : 0) + (x & 32 ? 0x400 : 0) + ((y & 31) << 5) + (x & 31);
            bad += g_zenv.ppu->vram[sc & 0x7fff] != map8[dung_bg2[(y >> 1) * 64 + (x >> 1)] * 4 + (y & 1) * 2 + (x & 1)];
          }
        Check(bad <= 8, "tiles of the last area are left", save, f);
        changes++;
      }
      before = submodule_index;
    }
  }
  Check(changes >= 5, "too few changes of the area to judge", 0, changes);
}

static void SaveBytes(void *ctx, void *data, size_t size) {
  memcpy(*(uint8 **)ctx, data, size);
  *(uint8 **)ctx += size;
}

static void LoadBytes(void *ctx, void *data, size_t size) {
  memcpy(data, *(uint8 **)ctx, size);
  *(uint8 **)ctx += size;
}

// Loading a state in the middle of a change must not show tiles of where Link was before.
static void TestLoadWhileChanging(void) {
  static uint8 snapshot[400000];
  static uint32 expected[240 * 4][kWidth * 4];
  int loaded = 0;
  for (int save = kFirstSave + 1; save < kFirstSave + 11; save++) {
    Load(save, save);
    int moving = 0;
    for (int f = 0; f < 5000 && main_module_index == 9; f++) {
      Walk(true);
      Draw();
      bool real = abs((int)BG2HOFS_copy2 - (overworld_screen_index & 7) * 512) < 1100;
      moving = real && submodule_index == 6 && overworld_screen_transition >= 2 ? moving + 1 : 0;
      if (moving != 14)
        continue;
      uint8 *p = snapshot;
      ZeldaSaveSnapshot(SaveBytes, &p);
      ZeldaRunFrame(0);
      Draw();
      memcpy(expected, g_picture, sizeof(expected));
      SaveLoadSlot(2, save == kFirstSave + 9 ? kFirstSave + 3 : kFirstSave + 9);
      PatchCommand('l');
      for (int i = 0; i < 200; i++) {
        ZeldaRunFrame(0);
        Draw();
      }
      p = snapshot;
      ZeldaLoadSnapshot(LoadBytes, &p);
      ZeldaRunFrame(0);
      Draw();
      int bad = 0;
      for (int y = 0; y < 224; y++)
        for (int x = 0; x < kWidth; x++)
          bad += expected[y][x] != g_picture[y][x];
      // A column of tiles at the edge may be missing until the change is over.
      Check(bad <= 16 * 224, "a loaded state shows another area", save, f);
      loaded++;
      break;
    }
  }
  Check(loaded >= 3, "too few states to judge", 0, loaded);
}

// The map of a dungeon is never shifted, even where the room is.
static void TestDungeonMap(void) {
  int maps = 0, shifted_rooms = 0;
  for (int entrance = 0; entrance < 0x85; entrance++) {
    Load(kFirstSave + 11, 1);
    which_entrance = entrance;
    main_module_index = 6;
    submodule_index = subsubmodule_index = 0;
    INIDISP_copy = 0x80;
    for (int i = 0; i < 200; i++) {
      ZeldaRunFrame(0);
      Draw();
    }
    if (main_module_index != 7 || submodule_index || (uint8)cur_palace_index_x2 == 0xff)
      continue;
    bool shifted = ZeldaViewShift() != 0;
    for (int i = 0; i < 120; i++) {
      ZeldaRunFrame(i < 3 ? 0x200 : 0);
      Draw();
    }
    if (main_module_index != 14 || submodule_index != 3)
      continue;
    maps++;
    shifted_rooms += shifted;
    Check(g_zenv.ppu->viewShift == 0 && g_zenv.ppu->extraLeftCur == 0 && g_zenv.ppu->extraRightCur == 0,
          "the map of the dungeon is shifted", entrance, 0);
  }
  Check(maps >= 5 && shifted_rooms >= 1, "too few maps to judge", 0, maps);
}

// The fields for the map in HD against the tiles that the game itself has put on the
// screen, for every palace, with and without the item "map" and with rooms seen at random.
static int OriginalField(int x, int y) {
  const Ppu *p = g_zenv.ppu;
  int v = kHdMapField_None;
  uint16 t = p->vram[p->bgLayer[1].tilemapAdr + (y >> 3) * 32 + (x >> 3)];
  int tx = t & 0x4000 ? 7 - (x & 7) : x & 7, ty = t & 0x8000 ? 7 - (y & 7) : y & 7;
  const uint16 *q = &p->vram[p->bgLayer[1].tileAdr + (t & 0x3ff) * 16 + ty];
  int b = 7 - tx, c = (q[0] >> b & 1) | (q[0] >> (8 + b) & 1) << 1 | (q[8] >> b & 1) << 2 | (q[8] >> (8 + b) & 1) << 3;
  int color = p->cgram[(t >> 10 & 7) * 16 + c];
  if (c == 0 || c == 7)
    return v;
  // The colours of the original: blue, dark blue, yellow, red.
  switch (color) {
    case 7 | 15 << 5 | 28 << 10: return kHdMapField_Room;
    case 0 | 7 << 5 | 13 << 10: return kHdMapField_Unseen;
    case 31 | 26 << 5 | 14 << 10: return kHdMapField_Way;
    case 31 | 15 << 5 | 11 << 10: return kHdMapField_Treasure;
  }
  return 100 + c;
}

static void TestMapFields(void) {
  static HdDungeonMap m;
  int palaces = 0, seen[16] = {0}, kinds[5] = {0}, links = 0, bosses = 0;
  for (int entrance = 0; entrance < 0x85; entrance++) {
    for (int round = 0; round < 2; round++) {
      Load(kFirstSave + 11, 1);
      which_entrance = entrance;
      main_module_index = 6;
      submodule_index = subsubmodule_index = 0;
      INIDISP_copy = 0x80;
      for (int i = 0; i < 160 && !(main_module_index == 7 && !submodule_index && i > 20); i++) {
        ZeldaRunFrame(0);
        Draw();
      }
      int dung = (uint8)cur_palace_index_x2 >> 1;
      if (main_module_index != 7 || submodule_index || dung >= kHdMapPalaces || seen[dung] >= 4)
        break;
      seen[dung]++;
      palaces += seen[dung] == 1;
      link_dungeon_map = link_compass = round ? 0xffff : 0;
      for (int i = 0; i < 0x100; i++)
        save_dung_info[i] = (save_dung_info[i] & ~0x80f) | ((i * 2654435761u >> 13) + entrance * 7 & 15);
      for (int i = 0; i < 120; i++) {
        ZeldaRunFrame(i < 3 ? 0x200 : 0);
        Draw();
      }
      Check(main_module_index == 14 && submodule_index == 3 && overworld_map_state == 3, "the map did not open", entrance, dung);
      DungeonMap_FillHd(&m);
      Check(m.palace == dung && m.floors > 0 && m.link_floor < m.floors && m.has_map == round, "head of the map", entrance, dung);
      links += m.link_shown;
      bosses += m.boss_shown;
      for (int part = 0; part < 2; part++) {
        int floor = (int8)dungmap_cur_floor - part + m.basements, wrong = 0;
        if (floor < 0 || floor >= m.floors)
          continue;
        for (int y = 0; y < kHdMapSize; y++)
          for (int x = 0; x < kHdMapSize; x++) {
            int v = m.fields[floor][y][x];
            wrong += v != OriginalField(144 + x, 32 + part * 96 + y);
            kinds[v]++;
          }
        Check(wrong == 0, "the plan differs from the original", entrance, wrong);
      }
      if (m.link_shown)
        Check(fabsf(m.link_x + 144 - (dungmap_var3 + 0.5f)) <= 1.5f && m.link_x >= 0 && m.link_x <= 80 && m.link_y >= 0 && m.link_y <= 80,
              "Link stands elsewhere", entrance, dung);
    }
  }
  Check(palaces == kHdMapPalaces, "palaces are missing", 0, palaces);
  Check(kinds[1] && kinds[2] && kinds[3] && kinds[4] && links && bosses >= 8, "not everything occurred", links, bosses);
  fprintf(stderr, "      %d palaces, Link on %d maps, boss on %d\n", palaces, links, bosses);
}

int main(int argc, char **argv) {
  static const struct { const char *name; void (*run)(void); } kTests[] = {
    {"drawing-rate", TestDrawingRate}, {"tilemap", TestTilemap},
    {"load-while-changing", TestLoadWhileChanging}, {"dungeon-map", TestDungeonMap},
    {"map-fields", TestMapFields},
  };
  if (argc < 3)
    return 2;
  freopen("/dev/null", "w", stdout);  // the engine reports each load
  TestLoadAssets(argv[1]);
  ZeldaInitialize();
  g_zenv.ppu->extraLeftRight = kExtra;
  g_wanted_zelda_features = kFeatures0_ExtendScreen64 | kFeatures0_WidescreenVisualFixes;
  for (size_t i = 0; i < sizeof(kTests) / sizeof(kTests[0]); i++)
    if (!strcmp(argv[2], kTests[i].name)) {
      kTests[i].run();
      fprintf(stderr, "%s  %s\n", g_failures ? "FAIL" : "ok  ", argv[2]);
      return g_failures != 0;
    }
  return 2;
}
