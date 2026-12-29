// What the engine needs from the rest of the program, without sound and window.
#include <stdio.h>
#include <stdlib.h>

#include "src/types.h"
#include "src/assets.h"
#include "src/util.h"
#include "src/variables.h"
#include "src/zelda_rtl.h"

const uint8 *g_asset_ptrs[kNumberOfAssets];
uint32 g_asset_sizes[kNumberOfAssets];

void NORETURN Die(const char *error) {
  fprintf(stderr, "%s\n", error);
  exit(2);
}

MemBlk FindInAssetArray(int asset, int idx) {
  return FindIndexInMemblk((MemBlk){g_asset_ptrs[asset], g_asset_sizes[asset]}, idx);
}

void TestLoadAssets(const char *filename) {
  size_t length = 0;
  uint8 *data = ReadWholeFile(filename, &length);
  if (!data)
    Die("The asset file is missing");
  uint32 offset = 88 + kNumberOfAssets * 4 + *(uint32 *)(data + 84);
  for (int i = 0; i < kNumberOfAssets; i++) {
    uint32 size = *(uint32 *)(data + 88 + i * 4);
    offset = (offset + 3) & ~3;
    g_asset_sizes[i] = size;
    g_asset_ptrs[i] = data + offset;
    offset += size;
  }
}

void LoadSongBank(const uint8 *p) {}
void ZeldaApuLock() {}
void ZeldaApuUnlock() {}
void ZeldaPushApuState() {}
void ZeldaPlayMsuAudioTrack(uint8 track) {}
void ZeldaRestoreMusicAfterLoad_Locked(bool is_reset) {}
void ZeldaSaveMusicStateToRam_Locked() {}
bool ZeldaIsMusicPlaying() { return true; }
bool ZeldaIsPlayingMusicTrack(uint8 track) { return track == music_unk1; }
bool ZeldaIsPlayingMusicTrackWithBug(uint8 track) { return track == last_music_control; }
uint8 ZeldaGetEntranceMusicTrack(int i) { return kEntranceData_musicTrack[i]; }
uint8_t zelda_apu_read(uint32_t adr) { return 0; }
uint8_t zelda_read_apui00() { return 0; }
void zelda_apu_write(uint32_t adr, uint8_t val) {}
int snes_read() { return 0; }
int snes_readBBus() { return 0; }
void snes_write() {}
void snes_writeBBus() {}
