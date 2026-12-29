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
#include "hd_world_map.h"
#include "src/assets.h"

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

// The ground of the world map against the areas as the game shows them to Link, and its
// markers against those of the original.
static void TestWorldGround(void) {
  static HdWorldGround g[2];
  static uint8 ram[0x20000], vram[0x10000];
  int areas = 0;
  Load(kFirstSave + 11, 1);
  memcpy(ram, g_ram, sizeof(ram));
  memcpy(vram, g_zenv.vram, sizeof(vram));
  for (int dark = 0; dark < 2; dark++)
    WorldMap_FillHdGround(dark, &g[dark]);
  Check(!memcmp(ram, g_ram, sizeof(ram)) && !memcmp(vram, g_zenv.vram, sizeof(vram)), "the game was changed", 0, 0);
  // Link walks around in the reference saves; each picture gives the tiles around him.
  int wrong = 0, seen[128] = {0};
  long compared = 0;
  for (int save = 0; save < 45; save++) {
    Load(kFirstSave + save, save + 1);
    for (int round = 0; round < 12; round++) {
      for (int i = 0; i < 40; i++) {
        Walk(false);
        Draw();
      }
      if (main_module_index != 9 || submodule_index || overworld_screen_index >= 0x80)
        continue;
      int dark = (overworld_screen_index & 0x40) != 0, a = overworld_screen_index & 0x3f;
      // A cut bush or an opened door changes a few tiles; the saved events differ from the
      // save the ground was made with, so it is made anew for this one.
      if (!seen[overworld_screen_index]) {
        WorldMap_FillHdGround(dark, &g[dark]);
      }
      const uint16 *map8 = GetMap16toMap8Table();
      int size = kOverworldMapIsSmall[a] ? 32 : 64, bad = 0;
      // Walking through walls he gets a little beyond the edge, at the top of the world to its foot.
      int in_x = (link_x_coord + 8 - (a & 7) * 512 + 1024 & 4095) - 1024, in_y = (link_y_coord + 12 - (a >> 3) * 512 + 1024 & 4095) - 1024;
      Check(in_x >= -96 && in_x <= size * 16 + 96 && in_y >= -96 && in_y <= size * 16 + 96,
            "Link's place does not fit the grid of the areas", save, in_x);
      for (int y = 0; y < size; y++)
        for (int x = 0; x < size; x++)
          for (int q = 0; q < 4; q++)
            bad += map8[dung_bg2[y * 64 + x] * 4 + q] != g[dark].words[(a >> 3) * 64 + y * 2 + (q >> 1)][(a & 7) * 64 + x * 2 + (q & 1)];
      if (!seen[overworld_screen_index]) {
        areas++;
        compared += size * size * 4;
        wrong += bad;
        Check(bad < size * size * 4 / 50, "the ground differs from the area Link walks in", save, bad);
      }
      seen[overworld_screen_index] = 1;
    }
  }
  Check(areas >= 10, "too few areas to judge", 0, areas);
  fprintf(stderr, "      %d areas walked, %ld tiles compared, %d changed by Link\n", areas, compared, wrong);
}

static void TestWorldMarkers(void) {
  int goals = 0, snapped = 0, far = 0, stages = 0;
  for (int stage = 0; stage < 9; stage++) {
    for (int have = 0; have < 128; have += 1) {
      Load(kFirstSave + 11, 1);
      main_module_index = 14, submodule_index = 7, overworld_map_state = 5;
      is_in_dark_world = stage >= 6;
      overworld_screen_index = stage >= 6 ? 0x5b : 0x1b;
      save_ow_event_info[0x5b] &= ~0x20;
      savegame_map_icons_indicator = stage;
      link_has_crystals = have, link_which_pendants = have & 7;
      link_x_coord_spexit = 0x800, link_y_coord_spexit = 0x800;
      HdWorldMap w;
      WorldMap_FillHd(&w);
      Check(w.link_x == 0x808 && w.link_y == 0x80c && w.dark == (stage >= 6), "Link stands elsewhere", stage, have);
      // The whole world shows all signs of the original at once.
      overworld_map_flags = 0;
      M7Y_copy = 456, BG1HOFS_copy2 = 128, BG1VOFS_copy2 = 200;
      joypad1H_last = filtered_joypad_H = filtered_joypad_L = 0;
      // Crystals change between their number and their picture, the others are gone half the
      // time: `seen` is what one of both moments shows.
      uint8 digit[15];
      OamEnt seen[15];
      for (int phase = 0; phase < 2; phase++) {
        frame_counter = phase * 0x10;
        for (int i = 0; i < 128; i++)
          oam_buf[i].y = 0xf0;
        WorldMap_HandleSprites();
        for (int i = 8; i < 15; i++) {
          if (!phase)
            digit[i] = oam_buf[i].charnum;
          if (!phase || oam_buf[i].y != 0xf0)
            seen[i] = oam_buf[i];
        }
      }
      int shown = 0;
      for (int i = 8; i < 15; i++)
        shown += seen[i].y != 0xf0;
      Check(shown == w.num_goals, "other goals than the original", stage, shown * 100 + w.num_goals);
      // The same signs in the same colours as the original has put on the screen.
      static const uint8 kSign[6][2] = {{0x60, 0x38}, {0x60, 0x34}, {0x60, 0x32}, {0x62, 0}, {0x66, 0}, {0x64, 0}};
      for (int kind = kHdGoal_Courage; kind <= kHdGoal_Crystal; kind++) {
        const uint8 *sign = kSign[kind - kHdGoal_Courage];
        int there = 0, here = 0;
        for (int i = 8; i < 15; i++)
          there += seen[i].y != 0xf0 && seen[i].charnum == sign[0] && (!sign[1] || (seen[i].flags & 0x3e) == (sign[1] & 0x3e));
        for (int i = 0; i < w.num_goals; i++)
          here += w.goals[i].kind == kind;
        Check(there == here, "other signs than the original", stage * 10 + kind, there * 10 + here);
      }
      static const uint8 kDigit[8] = {0, 0x7f, 0x79, 0x6c, 0x6d, 0x6e, 0x6f, 0x7c};
      for (int i = 8; i < 15; i++) {
        if (seen[i].y == 0xf0 || seen[i].charnum != 0x64)
          continue;
        int found = 0;
        for (int n = 0; n < w.num_goals; n++)
          found += w.goals[n].kind == kHdGoal_Crystal && kDigit[w.goals[n].number] == digit[i];
        Check(found == 1, "a crystal has another number than the original", stage * 100 + i, digit[i]);
      }
      for (int i = 0; i < w.num_goals && have == 0; i++) {
        const HdWorldGoal *t = &w.goals[i];
        int dx = t->x - t->old_x, dy = t->y - t->old_y, d = (int)sqrtf(dx * dx + dy * dy);
        goals++;
        snapped += d > 0;
        far = d > far ? d : far;
        Check(d < 200 && (d > 0 || t->kind == kHdGoal_Sword), "a goal is not at an entrance", stage, d);
      }
      if (stage != 3 && stage != 7)
        break;
    }
    stages++;
  }
  HdWorldMap w;
  submodule_index = 10;
  WorldMap_FillHd(&w);
  static const uint16 kOriginal[8][2] = {{0x680, 0x35b}, {0xccf, 0x598}, {0x210, 0x7c0}, {0x8b8, 0xb20}, {0xf30, 0xb50}, {0x70, 0xfb0}, {0x770, 0xf30}, {0xef0, 0xf80}};
  for (int i = 0; i < 8; i++)
    Check(abs(w.bird_x[i] - kOriginal[i][0]) < 64 && abs(w.bird_y[i] - kOriginal[i][1]) < 64, "the bird lands elsewhere", i, w.bird_x[i]);
  fprintf(stderr, "      %d goals, %d moved to their entrance, by up to %d pixels\n", goals, snapped, far);
}

// "Game over" and the fairy of its menu have a fixed place on the screen, wherever Link dies.
static void TestGameOver(void) {
  int shifts[3] = {0};
  for (int save = kFirstSave; save < kFirstSave + 12; save++) {
    for (int k = 0; k < 3; k++) {
      Load(save, 31 * save + k);
      for (int f = 0; f < 3000 && (f < 300 || abs(ZeldaViewShift()) < 40 || submodule_index); f++) {
        Walk(true);
        Draw();
      }
      if (main_module_index != 9 && main_module_index != 7 || submodule_index)
        continue;
      cheatWalkThroughWalls = false;
      for (int i = 0; i < 4; i++)
        link_bottle_info[i] = 0;
      link_health_current = 0;
      main_module_index = 18, submodule_index = 1;
      int f = 0;
      for (; f < 1500 && submodule_index != 9; f++) {
        ZeldaRunFrame(0);
        Draw();
      }
      Check(submodule_index == 9, "the game over menu does not come", save, f);
      if (submodule_index != 9)
        continue;
      for (int i = 0; i < 3; i++) {
        ZeldaRunFrame(0);
        Draw();
      }
      int shift = g_zenv.ppu->viewShift;
      shifts[shift < 0 ? 0 : shift ? 2 : 1]++;
      // OAM as the picture shows it: the fairy, then the letters from right to left.
      static const uint8 kLetters[8] = {0x58, 0x60, 0x68, 0x70, 0x88, 0x90, 0x98, 0xa0};
      #define SCREEN_X(i) (((g_zenv.ppu->oam[(i) * 2] & 0xff) + \
                           (g_zenv.ppu->oam[0x100 + ((i) >> 3)] >> ((i) & 7) * 2 & 1) * 256 - shift) & 0x1ff)
      Check(SCREEN_X(0x14) == 0x34, "the fairy is not in front of the text", save, f);
      for (int i = 0; i < 8; i++)
        Check(SCREEN_X(i * 2) == kLetters[7 - i] && SCREEN_X(i * 2 + 1) == kLetters[7 - i],
              "game over is not in the middle", save, i);
      #undef SCREEN_X
    }
  }
  fprintf(stderr, "      game over %d times left, %d in the middle, %d right\n", shifts[2], shifts[1], shifts[0]);
  Check(shifts[0] >= 2 && shifts[2] >= 2, "too few places at an edge to judge", 0, 0);
}

int main(int argc, char **argv) {
  static const struct { const char *name; void (*run)(void); } kTests[] = {
    {"drawing-rate", TestDrawingRate}, {"tilemap", TestTilemap},
    {"load-while-changing", TestLoadWhileChanging}, {"dungeon-map", TestDungeonMap},
    {"map-fields", TestMapFields}, {"world-ground", TestWorldGround}, {"world-markers", TestWorldMarkers},
    {"game-over", TestGameOver},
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
