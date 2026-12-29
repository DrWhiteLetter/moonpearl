#ifndef MOONPEARL_HD_DIALOGUE_FONT_H
#define MOONPEARL_HD_DIALOGUE_FONT_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Atlas layout constants for hd-hud/dialogue_font_hd.png (1024x1024 RGBA).
enum {
  kHdDialogueAtlasCols = 16,
  kHdDialogueAtlasRows = 8,
  kHdDialogueAtlasCellW = 64,
  kHdDialogueAtlasCellH = 128,
  kHdDialogueAtlasMaxCell = 117,
  kHdDialogueMaxLines = 3,
  kHdDialogueMaxGlyphsPerLine = 64,
};

typedef struct HdDialogueRectF {
  float x0, y0, x1, y1;
} HdDialogueRectF;

// Pure mapping & projection helpers (unit-testable on host and Android).
int HdDialogue_MapGlyphCell(int glyph_index, bool is_eu);
void HdDialogue_ColorForPalette(int pal_idx, float out_rgba[4]);
HdDialogueRectF HdDialogue_ProjectSnesRectToNdc(float bg3_x0, float bg3_y0,
                                                float bg3_x1, float bg3_y1,
                                                int snes_w, int snes_h);
void HdDialogue_ComputeScissorRect(float bg3_x0, float bg3_y0,
                                   float bg3_x1, float bg3_y1,
                                   int snes_w, int snes_h,
                                   int vp_x, int vp_y, int vp_w, int vp_h,
                                   int drawable_w, int drawable_h,
                                   int out_xywh[4]);

// Lifecycle hooks called from zelda3 messaging.c / zelda_rtl.c / ppu.c.
void HdDialogue_OnInit(uint16_t topleft, uint16_t tilemap_cur, bool is_eu);
void HdDialogue_OnPosition(uint16_t topleft);
void HdDialogue_OnColor(uint16_t tilemap_cur);
void HdDialogue_OnBorder(int visible_rows);
void HdDialogue_OnGlyph(int line_idx, int x_px, int width_px, int glyph_idx);
void HdDialogue_OnScrollStep(int scroll_subpixel);
void HdDialogue_OnChooseItem(void);
void HdDialogue_OnFinish(void);
void HdDialogue_OnStateJump(void);
void HdDialogue_SyncFrame(uint8_t main_mod, uint8_t sub_mod,
                          uint8_t msg_mod, uint8_t inidisp, int bg3_vofs,
                          int snes_w, int snes_h);

// Returns true when HD dialogue is active & ready so PPU can suppress the
// low-res BG3 dialogue box pixels before Diorama blur/bloom runs.
bool HdDialogue_ShouldSuppressSnesBox(int *out_x0, int *out_y0,
                                      int *out_x1, int *out_y1);

// Area of the whole box with its shadow, in normalized device coordinates (y0 is the top).
HdDialogueRectF HdDialogue_Bounds(void);

// OpenGL ES renderer hooks called from opengl.c.
void HdDialogue_GlInit(bool opengl_es);
void HdDialogue_GlDestroy(void);
// Font picture with its smaller copies, 0 without HD text. Leave its filter as it is.
unsigned HdDialogue_FontTexture(void);
void HdDialogue_GlRender(int drawable_w, int drawable_h,
                         int vp_x, int vp_y, int vp_w, int vp_h);

#ifdef __cplusplus
}
#endif

#endif  // MOONPEARL_HD_DIALOGUE_FONT_H
