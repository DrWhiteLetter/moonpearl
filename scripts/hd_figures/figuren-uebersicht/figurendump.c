// Laesst jede Figur in jedem Raum und Gebiet einzeln laufen (Blick nach unten) und schreibt ihre Kacheln heraus.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "src/types.h"
#include "src/variables.h"
#include "src/zelda_rtl.h"
#include "src/assets.h"
#include "src/dungeon.h"
#include "src/load_gfx.h"
#include "src/config.h"
#include "src/util.h"
#include "src/overworld.h"
#include "src/sprite.h"
#include "src/player_oam.h"
#include "src/nmi.h"
#include "src/hud.h"
#include "src/misc.h"
#include "src/sprite_main.h"
static int DY=72, WAS=0; static const char *NUR=0; // NUR="8f,91": nur diese Sorten, jede Blickrichtung
static int nur(int t){ char b[8]; if(!NUR) return 1; sprintf(b,"%02x",t); return strstr(NUR,b)!=0; }
const uint8 *g_asset_ptrs[kNumberOfAssets]; uint32 g_asset_sizes[kNumberOfAssets];
void NORETURN Die(const char *e){_exit(2);}
void ZeldaApuLock(void){} void ZeldaApuUnlock(void){}
MemBlk FindInAssetArray(int a,int i){return FindIndexInMemblk((MemBlk){g_asset_ptrs[a],g_asset_sizes[a]},i);}
static FILE *z;
static void leer(void){ for(int i=0;i<128;i++) oam_buf[i].y=0xf0; memset(bytewise_extended_oam,0,128); }
static void ort(int x,int y){ BG2HOFS_copy2=BG2HOFS_copy=x-120; BG2VOFS_copy2=BG2VOFS_copy=y-110; BG1HOFS_copy2=BG2HOFS_copy2; BG1VOFS_copy2=BG2VOFS_copy2; link_x_coord=x; link_y_coord=y+DY; }
static void grund(void){ LoadDefaultGraphics(); link_health_current=link_health_capacity=0x50; link_direction_facing=2; link_item_moon_pearl=1; BGMODE_copy=9; link_is_on_lower_level=0; }
static void aus(int typ,int art,int wo,int bild,int k){
  int n=0; for(int i=0;i<128;i++) if(oam_buf[i].y<0xf0) n++; if(!n) return;
  int kopf[8]={0x46494755,typ,art,wo,bild,k>=0?sprite_D[k]:0,n,k>=0?sprite_state[k]:0}; fwrite(kopf,4,8,z);
  const uint16 *p=main_palette_buffer; int s=0; for(int i=128;i<256;i++) s|=p[i]; if(!s) p=aux_palette_buffer; fwrite(p+128,2,128,z);
  for(int i=0;i<128;i++){ OamEnt *o=&oam_buf[i]; if(o->y>=0xf0) continue; int e=bytewise_extended_oam[i];
    int d[4]={o->x-((e&1)?256:0),o->y,o->flags,(e&2)?1:0}; fwrite(d,4,4,z);
    int c=o->charnum|(o->flags&1)<<8; static const int A[4]={0,1,16,17};
    for(int j=0;j<4;j++) fwrite(&g_zenv.vram[0x4000+((c+A[j])&0x1ff)*16],2,16,z); } }
static void nmi(void){ NMI_PrepareSprites(); nmi_subroutine_index=0; nmi_load_bg_from_vram=0; nmi_update_tilemap_dst=0; nmi_copy_packets_flag=0; NMI_DoUpdates(); }
static void lauf(int k,int art,int wo){ int t=sprite_type[k]; uint32 H[64]; int nh=0, MAX=NUR?60:14; if(!nur(t)) return;
  if(getenv("LAUT")) fprintf(stderr,"%02x wo %x x %x y %x\n",t,wo,Sprite_GetX(k),Sprite_GetY(k));
  for(int f=0;f<=(NUR?2500:700)&&nh<MAX;f++){ if(!sprite_state[k]||sprite_type[k]!=t){ if(getenv("LAUT")) fprintf(stderr," Ende f %d st %d typ %x\n",f,sprite_state[k],sprite_type[k]); return; }
    ort(Sprite_GetX(k),Sprite_GetY(k)); main_module_index=player_is_indoors?7:9; submodule_index=0; frame_counter++; link_health_current=0x50; byte_7E04C5=2; nmi_disable_core_updates=0;
    if(t==0xb6&&f==3){ sprite_subtype2[k]=2; sprite_ai_state[k]=3; follower_indicator=10; LoadFollowerGraphics(); follower_indicator=0; }
    if(t==0xb6&&f>=3){ sprite_delay_main[k]=99; sprite_D[k]=1; }
    if(t==0x55&&f>3&&!sprite_ai_state[k]){ sprite_ai_state[k]=1; sprite_delay_main[k]=127; }
    if(t==0xc0&&f==5){ sprite_ai_state[k]=1; sprite_delay_main[k]=2; }
    if(t!=0xc8&&f>1&&f%64==2){ sprite_D[k]=1; sprite_head_dir[k]=1; }
    leer(); Oam_ResetRegionBases(); sprite_hit_timer[k]=0; cur_object_index=k; Sprite_ExecuteSingle(k); nmi();
    if(f<2||f%7||(!NUR&&sprite_D[k]!=1)) continue;
    uint32 h=7; for(int i=0;i<128;i++) if(oam_buf[i].y<0xf0) h=h*31+(oam_buf[i].charnum|oam_buf[i].flags<<8|(oam_buf[i].x&7)<<16); int neu=1; for(int i=0;i<nh;i++) if(H[i]==h) neu=0;
    if(neu){ H[nh++]=h; aus(t,art,wo,f,k); fflush(z); } } }
static int kind(void){ fflush(z); int p=fork(); if(!p){ alarm(4); return 1; } int st; waitpid(p,&st,0); if(st&&getenv("LAUT")) fprintf(stderr,"kind %d Signal %d\n",st>>8,st&127); return 0; }
static void ende(void){ fflush(z); _exit(0); }
int main(int c,char**v){
  FILE*f=fopen(v[1],"rb"); fseek(f,0,2); long n=ftell(f); rewind(f); uint8*d=malloc(n); fread(d,1,n,f); fclose(f);
  uint32 o=88+kNumberOfAssets*4+*(uint32*)(d+84);
  for(int i=0;i<kNumberOfAssets;i++){uint32 s=*(uint32*)(d+88+i*4);o=(o+3)&~3;g_asset_sizes[i]=s;g_asset_ptrs[i]=d+o;o+=s;}
  ZeldaInitialize(); z=fopen(v[2],"ab"); DY=atoi(v[3]); WAS=atoi(v[4]); NUR=getenv("NUR");
  if(WAS==0) { // Link: gruen, blau, rot, Hase
  for(int a=0;a<4;a++) if(kind()){ grund(); player_is_indoors=0; main_module_index=9; link_armor=a%3; link_sword_type=a+1; link_shield_type=a<3?a+1:0; overworld_screen_index=0x1e; Sprite_LoadGraphicsProperties(); sprite_graphics_index=overworld_sprite_gfx[0x1e]; InitializeTilesets(); OverworldLoadScreensPaletteSet(); Overworld_LoadPalettes(kOverworldBgPalettes[0x1e],overworld_sprite_palettes[0x1e]); Palette_Load_LinkArmorAndGloves(); Overworld_LoadPalettesInner();
      if(a==3){ link_is_bunny=link_is_bunny_mirror=1; link_player_handler_state=23; LoadGearPalettes_bunny(); }
      ort(0xc00,0x600); link_y_coord=0x600; leer(); Oam_ResetRegionBases(); LinkOam_Main(); nmi(); aus(1000+a,2,a,0,-1); ende(); } }
  if(WAS<2) for(int r=WAS;r<320;r+=2) for(int fs=0;fs<16;fs++){ if(kind()){
      grund(); sram_progress_indicator=(r==0x104||r==0x55)?0:2; player_is_indoors=1; main_module_index=6; dungeon_room_index=dungeon_room_index2=r; Dungeon_LoadHeader(); dungeon_room_index2=r;
      misc_sprites_graphics_index=10; InitializeTilesets(); palette_sp6r_indoors=10; Dungeon_LoadPalettes();
      dung_savegame_state_bits=r==0xac?0x2000:0; Sprite_ResetAll(); Dungeon_ResetSprites(); LinkOam_Main(); nmi();
      if(sprite_state[fs]) lauf(fs,0,r); ende(); } }
  if(WAS==2) for(int st=0;st<4;st++) for(int s=0;s<0x80;s++){ if(st==1) continue;
    // eine Figur je Sorte und Gebiet
    grund(); static uint8 G[0x1000]; 
    sram_progress_indicator=st; overworld_area_index=s; memset(sprite_where_in_overworld,0,0x1000); player_is_indoors=0; Overworld_LoadSprites(); memcpy(G,sprite_where_in_overworld,0x1000); uint8 da[256]={0};
    for(int b=0;b<0x1000;b++) if(G[b]&&G[b]<0xf4&&!da[G[b]]){ da[G[b]]=1; if(kind()){
      memset(g_ram,0,0x20000); grund(); sram_progress_indicator=st; player_is_indoors=0; main_module_index=8; overworld_screen_index=overworld_area_index=s; savegame_is_darkworld=s&0x40;
      misc_sprites_graphics_index=s&0x40?11:1; Sprite_LoadGraphicsProperties(); sprite_graphics_index=overworld_sprite_gfx[s&127]; main_tile_theme_index=s&0x40?0x21:0x20; InitializeTilesets(); OverworldLoadScreensPaletteSet(); Overworld_LoadPalettes(kOverworldBgPalettes[s],overworld_sprite_palettes[s&127]); Overworld_LoadPalettesInner();
      Sprite_ResetAll(); Overworld_LoadSprites(); LinkOam_Main(); nmi();
      Overworld_LoadProximaSpriteIfAlive(b); for(int k=0;k<16;k++) if(sprite_state[k]){ lauf(k,1,s|st<<8); break; } ende(); } } }
  if(WAS==3){
    // Sondergebiete: jeden Kachelsatz versuchen, den die Tabelle der Ausgaenge kennt
    static const int T[]={0x52,0x55,0x56,0x2b,0x62}; static const int G[]={1,0,0};
    for(int i=0;i<5;i++) for(int m=0;m<3;m++) if(kind()){ grund(); sram_progress_indicator=2; player_is_indoors=0; main_module_index=9; Sprite_LoadGraphicsProperties(); misc_sprites_graphics_index=1; main_tile_theme_index=0x20; overworld_screen_index=0x80;
      static const int V[]={0,0x2d,0x0f}; int vor=V[m%3]; sprite_graphics_index=overworld_sprite_gfx[vor]; InitializeTilesets(); OverworldLoadScreensPaletteSet(); dungeon_room_index=0x180+m%3; Overworld_EnterSpecialArea(); InitializeTilesets(); Overworld_LoadPalettesInner(); LinkOam_Main(); Sprite_ResetAll(); sprcoll_x_size=sprcoll_y_size=0xffff; int k=T[i]==0x2b?0:3; sprite_state[k]=8; sprite_type[k]=T[i]; Sprite_SetX(k,0x300); Sprite_SetY(k,0x300); lauf(k,3,0x180+m); ende(); }
    // im Spiel erst durch andere Figuren erzeugt: Raum mit passender Grafik
    static const int E[][2]={{0x90,0x57},{0x90,0x56},{0x90,0x8d},{0x85,0x3b},{0x85,0x4b},{0x85,0xb},{0x94,0x26},{0x94,0x28},{0x94,0x38},{0x94,0x54},{0x9c,0x40},{0x9c,0xb0},{0x9c,0xd0},{0xab,0x5a},{0xab,6},{0x5a,0x100},{0xd6,0},{0xce,0xac},{0xbe,0x90},{0xbd,0x90}};
    for(int i=0;i<20;i++) if(kind()){ int r=E[i][1];
      grund(); sram_progress_indicator=2; player_is_indoors=1; main_module_index=6; dungeon_room_index=dungeon_room_index2=r; Dungeon_LoadHeader(); misc_sprites_graphics_index=10; InitializeTilesets(); palette_sp6r_indoors=10; Dungeon_LoadPalettes(); dung_savegame_state_bits=r==0xac?0x2000:0;
      Sprite_ResetAll(); sprcoll_x_size=sprcoll_y_size=0xffff; LinkOam_Main(); int k=3; Sprite_SetX(k,(r&15)*512+0x80); Sprite_SetY(k,(r>>4)*512+0x100); 
      if(E[i][0]==0xab){ ort(Sprite_GetX(k),Sprite_GetY(k)); CrystalCutscene_SpawnMaiden(k); for(k=15;k>=0;k--) if(sprite_state[k]&&sprite_type[k]==0xab) break; if(k<0) _exit(3); sprite_ai_state[k]=3; intro_did_run_step=1; sprite_D[k]=1; }
      else { sprite_state[k]=8; sprite_type[k]=E[i][0]; }
      lauf(k,3,r); ende(); }
  }
  if(WAS==4) for(int r=0;r<4;r++) for(int a=0;a<9;a++) if(kind()){ grund(); player_is_indoors=0; main_module_index=9; link_sword_type=2; link_shield_type=1; link_direction_facing=r*2; link_animation_steps=a; overworld_screen_index=0x1e; Sprite_LoadGraphicsProperties(); sprite_graphics_index=overworld_sprite_gfx[0x1e]; misc_sprites_graphics_index=1; InitializeTilesets(); OverworldLoadScreensPaletteSet(); Overworld_LoadPalettes(kOverworldBgPalettes[0x1e],overworld_sprite_palettes[0x1e]); Palette_Load_LinkArmorAndGloves(); Overworld_LoadPalettesInner();
      ort(0xc00,0x600); link_y_coord=0x600; leer(); Oam_ResetRegionBases(); LinkOam_Main(); nmi(); aus(0x3f0+r,2,a,a,-1); ende(); }
  fclose(z); return 0; }
int opus_decode(){return 0;} void*opus_decoder_create(){return 0;} int opus_decoder_ctl(){return 0;} void opus_decoder_destroy(){}
Config g_config;
