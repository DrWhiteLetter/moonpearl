// Plays the real engine with random input and checks what the wide picture (patch 0037)
// must not break. Needs the assets and the reference saves, see scripts/test_engine.sh.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "src/types.h"
#include "src/variables.h"
#include "src/zelda_rtl.h"
#include "src/features.h"
#include "src/overworld.h"
#include "snes/ppu.h"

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

int main(int argc, char **argv) {
  static const struct { const char *name; void (*run)(void); } kTests[] = {
    {"drawing-rate", TestDrawingRate}, {"tilemap", TestTilemap},
    {"load-while-changing", TestLoadWhileChanging}, {"dungeon-map", TestDungeonMap},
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
