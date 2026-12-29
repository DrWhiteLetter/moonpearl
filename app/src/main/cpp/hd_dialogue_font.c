// Native OpenGL ES HD Dialogue Font & Frame renderer for Moon Pearl.
//
// Renders ALTTP dialogue boxes and variable-width dialogue text (including German
// umlauts Ä, Ö, Ü, ä, ö, ü, ß, EU accents, numbers, punctuation, and RPG icons)
// at full native OpenGL ES output resolution AFTER the Diorama blur/bloom pass,
// keeping dialogue text and frames 100% protected from miniature blur and bloom.

#include "hd_dialogue_font.h"
#include "moonpearl_viewport.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef HD_DIALOGUE_NO_GL
#include "hd_menu.h"
#include "third_party/gl_core/gl_core_3_1.h"
#include "third_party/stb/stb_image.h"
#ifdef __ANDROID__
#include <android/log.h>
#define HD_LOGI(...) __android_log_print(ANDROID_LOG_INFO, "moonpearl", __VA_ARGS__)
#define HD_LOGW(...) __android_log_print(ANDROID_LOG_WARN, "moonpearl", __VA_ARGS__)
#else
#define HD_LOGI(...) fprintf(stderr, __VA_ARGS__)
#define HD_LOGW(...) fprintf(stderr, __VA_ARGS__)
#endif
#endif

typedef struct HdGlyphInstance {
  int16_t x_px;
  uint8_t width_px;
  uint8_t cell_idx;
  uint8_t pal_idx;
} HdGlyphInstance;

typedef struct HdDialogueLine {
  HdGlyphInstance glyphs[kHdDialogueMaxGlyphsPerLine];
  int count;
} HdDialogueLine;

typedef struct HdDialogueState {
  bool active;
  bool is_eu;
  bool has_border;
  bool has_item_icon;
  bool has_unmapped_glyph;
  int border_rows;
  int box_tile_x;
  int box_tile_y;
  int current_pal;
  int scroll_y;
  float brightness;
  bool force_blank;
  int bg3_vofs;     // the box moves up by this
  bool box_hidden;  // the PPU left the original box out of this frame
  int snes_w;
  int snes_h;
  HdDialogueLine lines[kHdDialogueMaxLines];
} HdDialogueState;

static HdDialogueState g_state = {
  .brightness = 1.0f,
  .snes_w = 256,
  .snes_h = 224,
};

#ifndef HD_DIALOGUE_NO_GL
typedef struct HdDialogueGl {
  bool ready;
  bool opengl_es;
  GLuint font_tex;
  GLuint frame_prog;
  GLuint text_prog;
  GLuint frame_vao;
  GLuint frame_vbo;
  GLuint text_vao;
  GLuint text_vbo;
  // Frame uniforms
  GLint u_frame_box_px;
  GLint u_frame_radius;
  GLint u_frame_border;
  GLint u_frame_brightness;
  // Text uniforms
  GLint u_text_font;
  GLint u_text_shadow_offset;
  GLint u_text_brightness;
} HdDialogueGl;

static HdDialogueGl g_gl;
#endif

// ---------------------------------------------------------------------------
// Pure mapping & projection helpers (unit-testable)
// ---------------------------------------------------------------------------

int HdDialogue_MapGlyphCell(int glyph_index, bool is_eu) {
  if (glyph_index < 0)
    return -1;
  if (is_eu) {
    // kTextAlphabet_DE has 112 glyphs (0..111) mapped 1:1 to atlas cells 0..111.
    return glyph_index < 112 ? glyph_index : -1;
  }
  // kTextAlphabet_US has 95 glyphs (0..94).
  if (glyph_index >= 95)
    return -1;
  switch (glyph_index) {
    case 77: return 112;  // US [Up]
    case 78: return 113;  // US [Down]
    case 79: return 114;  // US [Left]
    case 80: return 115;  // US [Right]
    case 90: return 116;  // US '<' (DE uses 90 for 'ö')
    default: return glyph_index;
  }
}

void HdDialogue_ColorForPalette(int pal_idx, float out_rgba[4]) {
  static const float kPaletteColors[8][4] = {
    {0.99f, 0.98f, 0.94f, 1.0f},  // 0: crisp warm ivory-white
    {1.00f, 0.86f, 0.36f, 1.0f},  // 1: warm gold / yellow
    {0.50f, 0.94f, 0.56f, 1.0f},  // 2: emerald green
    {1.00f, 0.48f, 0.44f, 1.0f},  // 3: coral red
    {0.52f, 0.86f, 1.00f, 1.0f},  // 4: sky cyan
    {0.98f, 0.78f, 0.96f, 1.0f},  // 5: soft lavender
    {0.99f, 0.98f, 0.94f, 1.0f},  // 6: default dialogue white (text_tilemap_cur = 0x3980)
    {1.00f, 0.92f, 0.62f, 1.0f},  // 7: soft gold highlight
  };
  int idx = pal_idx & 7;
  out_rgba[0] = kPaletteColors[idx][0];
  out_rgba[1] = kPaletteColors[idx][1];
  out_rgba[2] = kPaletteColors[idx][2];
  out_rgba[3] = kPaletteColors[idx][3];
}

HdDialogueRectF HdDialogue_ProjectSnesRectToNdc(float bg3_x0, float bg3_y0,
                                                float bg3_x1, float bg3_y1,
                                                int snes_w, int snes_h) {
  if (snes_w <= 0) snes_w = 256;
  if (snes_h <= 0) snes_h = 224;
  float x_origin = (float)(snes_w - 256) * 0.5f;
  float sx0 = x_origin + bg3_x0;
  float sx1 = x_origin + bg3_x1;
  HdDialogueRectF r;
  r.x0 = (sx0 / (float)snes_w) * 2.0f - 1.0f;
  r.x1 = (sx1 / (float)snes_w) * 2.0f - 1.0f;
  // OpenGL NDC has +1 at top, -1 at bottom; SNES y=0 is top.
  r.y0 = 1.0f - (bg3_y0 / (float)snes_h) * 2.0f;  // top
  r.y1 = 1.0f - (bg3_y1 / (float)snes_h) * 2.0f;  // bottom
  return r;
}

void HdDialogue_ComputeScissorRect(float bg3_x0, float bg3_y0,
                                   float bg3_x1, float bg3_y1,
                                   int snes_w, int snes_h,
                                   int vp_x, int vp_y, int vp_w, int vp_h,
                                   int drawable_w, int drawable_h,
                                   int out_xywh[4]) {
  if (snes_w <= 0) snes_w = 256;
  if (snes_h <= 0) snes_h = 224;
  float x_origin = (float)(snes_w - 256) * 0.5f;
  float u0 = (x_origin + bg3_x0) / (float)snes_w;
  float u1 = (x_origin + bg3_x1) / (float)snes_w;
  float v_top = 1.0f - (bg3_y0 / (float)snes_h);
  float v_bot = 1.0f - (bg3_y1 / (float)snes_h);

  int x0 = vp_x + (int)floorf(u0 * (float)vp_w);
  int x1 = vp_x + (int)ceilf(u1 * (float)vp_w);
  int y0 = vp_y + (int)floorf(v_bot * (float)vp_h);
  int y1 = vp_y + (int)ceilf(v_top * (float)vp_h);

  if (x0 < 0) x0 = 0;
  if (y0 < 0) y0 = 0;
  if (x1 > drawable_w) x1 = drawable_w;
  if (y1 > drawable_h) y1 = drawable_h;
  if (x1 < x0) x1 = x0;
  if (y1 < y0) y1 = y0;

  out_xywh[0] = x0;
  out_xywh[1] = y0;
  out_xywh[2] = x1 - x0;
  out_xywh[3] = y1 - y0;
}

// ---------------------------------------------------------------------------
// Dialogue state tracking hooks
// ---------------------------------------------------------------------------

static void UpdateBoxOriginFromVram(uint16_t topleft) {
  uint16_t offs = (uint16_t)((topleft - 0x6000) & 0x3ff);
  g_state.box_tile_x = offs & 31;
  g_state.box_tile_y = (offs >> 5) & 31;
}

void HdDialogue_OnInit(uint16_t topleft, uint16_t tilemap_cur, bool is_eu) {
  memset(g_state.lines, 0, sizeof(g_state.lines));
  g_state.active = true;
  g_state.is_eu = is_eu;
  g_state.has_border = false;
  g_state.has_item_icon = false;
  g_state.has_unmapped_glyph = false;
  g_state.border_rows = 0;
  g_state.scroll_y = 0;
  g_state.current_pal = (tilemap_cur >> 10) & 7;
  UpdateBoxOriginFromVram(topleft);
}

void HdDialogue_OnPosition(uint16_t topleft) {
  UpdateBoxOriginFromVram(topleft);
}

void HdDialogue_OnColor(uint16_t tilemap_cur) {
  g_state.current_pal = (tilemap_cur >> 10) & 7;
}

void HdDialogue_OnBorder(int visible_rows) {
  if (!g_state.active)
    return;
  g_state.has_border = true;
  if (visible_rows < 1) visible_rows = 1;
  if (visible_rows > 8) visible_rows = 8;
  g_state.border_rows = visible_rows;
}

void HdDialogue_OnGlyph(int line_idx, int x_px, int width_px, int glyph_idx) {
  if (!g_state.active)
    return;
  if (line_idx < 0 || line_idx >= kHdDialogueMaxLines)
    return;
  // Some messages write over a line without clearing it, with spaces at its end.
  // Moving the pointer of a choice writes nothing but the pointers again.
  HdDialogueLine *line = &g_state.lines[line_idx];
  int kept = 0;
  for (int i = 0; i < line->count; i++) {
    const HdGlyphInstance *old = &line->glyphs[i];
    if (old->x_px + old->width_px <= x_px || old->x_px >= x_px + width_px) line->glyphs[kept++] = *old;
  }
  line->count = kept;
  int cell = HdDialogue_MapGlyphCell(glyph_idx, g_state.is_eu);
  if (cell < 0) {
    g_state.has_unmapped_glyph = true;
    return;
  }
  // Space (89) still advances layout on SNES; skip emitting empty quad.
  if (glyph_idx == 89)
    return;
  if (line->count >= kHdDialogueMaxGlyphsPerLine)
    return;
  HdGlyphInstance *inst = &line->glyphs[line->count++];
  inst->x_px = (int16_t)x_px;
  inst->width_px = (uint8_t)(width_px > 0 ? width_px : 4);
  inst->cell_idx = (uint8_t)cell;
  inst->pal_idx = (uint8_t)(g_state.current_pal & 7);
}

void HdDialogue_OnScrollStep(int scroll_subpixel) {
  if (!g_state.active)
    return;
  int step = scroll_subpixel & 0xf;
  if (step == 0) {
    // Completed 16-pixel scroll: shift lines up by 1 row.
    g_state.lines[0] = g_state.lines[1];
    g_state.lines[1] = g_state.lines[2];
    g_state.lines[2].count = 0;
    g_state.scroll_y = 0;
  } else {
    g_state.scroll_y = step;
  }
}

void HdDialogue_OnChooseItem(void) {
  g_state.has_item_icon = true;
}

void HdDialogue_OnFinish(void) {
  g_state.active = false;
  memset(g_state.lines, 0, sizeof(g_state.lines));
  g_state.scroll_y = 0;
}

void HdDialogue_OnStateJump(void) {
  HdDialogue_OnFinish();
}

void HdDialogue_SyncFrame(uint8_t main_mod, uint8_t sub_mod,
                          uint8_t msg_mod, uint8_t inidisp, int bg3_vofs,
                          int snes_w, int snes_h) {
  g_state.bg3_vofs = bg3_vofs;
  g_state.box_hidden = false;
  g_state.snes_w = snes_w > 0 ? snes_w : 256;
  g_state.snes_h = snes_h > 0 ? snes_h : 224;
  g_state.force_blank = (inidisp & 0x80) != 0;
  g_state.brightness = (float)(inidisp & 0x0f) / 15.0f;

  // Game Over post-death save options keep text visible while main_module==18, sub_module==9.
  bool game_over_options = (main_mod == 18 && sub_mod == 9);
  // The title, the file selection (0-4) and the ending (26) have no text box, but msg_mod may stay set.
  if ((msg_mod == 0 && !game_over_options) || main_mod <= 4 || main_mod == 26) {
    if (g_state.active)
      HdDialogue_OnFinish();
  }
}

static bool IsHdDialogueDrawable(void) {
#ifndef HD_DIALOGUE_NO_GL
  if (!g_gl.ready)
    return false;
#endif
  if (!g_state.active || g_state.has_item_icon || g_state.has_unmapped_glyph)
    return false;
  if (g_state.force_blank || g_state.brightness <= 0.001f)
    return false;
  if (!g_state.has_border) {
    // Borderless text: only draw/suppress if we actually have at least one glyph.
    int total = g_state.lines[0].count + g_state.lines[1].count + g_state.lines[2].count;
    if (total == 0)
      return false;
  }
  return true;
}

bool HdDialogue_ShouldSuppressSnesBox(int *out_x0, int *out_y0,
                                      int *out_x1, int *out_y1) {
  if (!IsHdDialogueDrawable())
    return false;
  g_state.box_hidden = true;
  if (g_state.has_border) {
    *out_x0 = g_state.box_tile_x * 8;
    *out_y0 = g_state.box_tile_y * 8 - g_state.bg3_vofs;
    *out_x1 = (g_state.box_tile_x + 24) * 8;
    *out_y1 = (g_state.box_tile_y + 8) * 8 - g_state.bg3_vofs;
  } else {
    *out_x0 = (g_state.box_tile_x + 1) * 8;
    *out_y0 = (g_state.box_tile_y + 1) * 8 - g_state.bg3_vofs;
    *out_x1 = (g_state.box_tile_x + 22) * 8;
    *out_y1 = (g_state.box_tile_y + 7) * 8 - g_state.bg3_vofs;
  }
  return true;
}

// Frame of the box in pixels of the game, and the shadow around it.
static const float kFramePad = 4.0f;

static void FrameRect(float out[4]) {
  out[0] = (float)(g_state.box_tile_x * 8) - 1.5f;
  out[1] = (float)(g_state.box_tile_y * 8 - g_state.bg3_vofs) - 2.0f;
  out[2] = (float)((g_state.box_tile_x + 24) * 8) + 1.5f;
  out[3] = (float)((g_state.box_tile_y + g_state.border_rows) * 8 - g_state.bg3_vofs) + 0.5f;
}

HdDialogueRectF HdDialogue_Bounds(void) {
  float r[4];
  FrameRect(r);
  if (!g_state.has_border)  // text without a box
    return HdDialogue_ProjectSnesRectToNdc((float)(g_state.box_tile_x + 1) * 8.0f,
                                           (float)((g_state.box_tile_y + 1) * 8 - g_state.bg3_vofs),
                                           (float)(g_state.box_tile_x + 23) * 8.0f,
                                           (float)((g_state.box_tile_y + 7) * 8 - g_state.bg3_vofs),
                                           g_state.snes_w, g_state.snes_h);
  // The full height also while the box opens, so that it does not move meanwhile.
  r[3] = (float)((g_state.box_tile_y + 8) * 8 - g_state.bg3_vofs) + 0.5f;
  return HdDialogue_ProjectSnesRectToNdc(r[0] - kFramePad, r[1] - kFramePad, r[2] + kFramePad, r[3] + kFramePad,
                                         g_state.snes_w, g_state.snes_h);
}

// ---------------------------------------------------------------------------
// OpenGL ES 3.0 renderer
// ---------------------------------------------------------------------------

#ifndef HD_DIALOGUE_NO_GL

static GLuint CompileShader(GLenum type, const char *src) {
  GLuint s = glCreateShader(type);
  glShaderSource(s, 1, &src, NULL);
  glCompileShader(s);
  GLint ok = 0;
  glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
  if (!ok) {
    char log[512];
    glGetShaderInfoLog(s, sizeof(log), NULL, log);
    HD_LOGW("HD dialogue shader compile error: %s", log);
    glDeleteShader(s);
    return 0;
  }
  return s;
}

static GLuint LinkProgram(const char *vs_src, const char *fs_src) {
  GLuint vs = CompileShader(GL_VERTEX_SHADER, vs_src);
  GLuint fs = CompileShader(GL_FRAGMENT_SHADER, fs_src);
  if (!vs || !fs) {
    if (vs) glDeleteShader(vs);
    if (fs) glDeleteShader(fs);
    return 0;
  }
  GLuint prog = glCreateProgram();
  glAttachShader(prog, vs);
  glAttachShader(prog, fs);
  glLinkProgram(prog);
  glDeleteShader(vs);
  glDeleteShader(fs);
  GLint ok = 0;
  glGetProgramiv(prog, GL_LINK_STATUS, &ok);
  if (!ok) {
    char log[512];
    glGetProgramInfoLog(prog, sizeof(log), NULL, log);
    HD_LOGW("HD dialogue program link error: %s", log);
    glDeleteProgram(prog);
    return 0;
  }
  return prog;
}

static const char kFrameVsEs[] =
    "#version 300 es\n"
    "layout(location = 0) in vec2 aPos;\n"
    "layout(location = 1) in vec2 aLocal;\n"
    "out vec2 vLocal;\n"
    "void main() {\n"
    "  gl_Position = vec4(aPos, 0.0, 1.0);\n"
    "  vLocal = aLocal;\n"
    "}\n";

static const char kFrameFsEs[] =
    "#version 300 es\n"
    "precision highp float;\n"
    "in vec2 vLocal;\n"
    "uniform vec2 uBoxPx;\n"
    "uniform float uRadius;\n"
    "uniform float uBorder;\n"
    "uniform float uBrightness;\n"
    "out vec4 FragColor;\n"
    "float sdRoundBox(vec2 p, vec2 b, float r) {\n"
    "  vec2 q = abs(p) - b + vec2(r);\n"
    "  return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - r;\n"
    "}\n"
    "void main() {\n"
    "  vec2 halfSize = uBoxPx * 0.5;\n"
    "  vec2 p = (vLocal - 0.5) * uBoxPx;\n"
    "  float d = sdRoundBox(p, halfSize, uRadius);\n"
    "  float dShadow = sdRoundBox(p - vec2(0.0, uBorder * 1.1), halfSize, uRadius);\n"
    "  // Soft drop shadow outside the box\n"
    "  float shadowAlpha = (1.0 - smoothstep(-uBorder * 0.5, uBorder * 2.2, dShadow)) * 0.52;\n"
    "  // Crisp outer edge\n"
    "  float aa = 1.0;\n"
    "  float boxMask = 1.0 - smoothstep(-aa, aa, d);\n"
    "  // Outer warm ivory/gold border + subtle inner hairline\n"
    "  float outerBorder = 1.0 - smoothstep(-uBorder - aa, -uBorder + aa, d);\n"
    "  float innerLine = (1.0 - smoothstep(-uBorder * 1.9 - aa, -uBorder * 1.9 + aa, d)) -\n"
    "                    (1.0 - smoothstep(-uBorder * 2.35 - aa, -uBorder * 2.35 + aa, d));\n"
    "  vec3 bgTop = vec3(0.045, 0.062, 0.115);\n"
    "  vec3 bgBot = vec3(0.075, 0.095, 0.165);\n"
    "  vec3 bgCol = mix(bgTop, bgBot, clamp(vLocal.y, 0.0, 1.0));\n"
    "  vec3 borderTop = vec3(0.98, 0.94, 0.80);\n"
    "  vec3 borderBot = vec3(0.84, 0.72, 0.44);\n"
    "  vec3 borderCol = mix(borderTop, borderBot, clamp(vLocal.y, 0.0, 1.0));\n"
    "  vec3 innerCol = vec3(0.55, 0.48, 0.34);\n"
    "  float borderMix = clamp(1.0 - outerBorder, 0.0, 1.0);\n"
    "  vec3 panelCol = mix(bgCol, borderCol, borderMix);\n"
    "  panelCol = mix(panelCol, innerCol, clamp(innerLine, 0.0, 1.0) * 0.45 * outerBorder);\n"
    "  float panelAlpha = mix(0.91, 0.99, borderMix);\n"
    "  vec4 panel = vec4(panelCol * uBrightness, panelAlpha * boxMask);\n"
    "  vec4 shadow = vec4(0.0, 0.0, 0.0, shadowAlpha * (1.0 - boxMask) * uBrightness);\n"
    "  FragColor = vec4(panel.rgb, panel.a) + shadow;\n"
    "}\n";

static const char kTextVsEs[] =
    "#version 300 es\n"
    "layout(location = 0) in vec2 aPos;\n"
    "layout(location = 1) in vec2 aUv;\n"
    "layout(location = 2) in vec4 aColor;\n"
    "out vec2 vUv;\n"
    "out vec4 vColor;\n"
    "void main() {\n"
    "  gl_Position = vec4(aPos, 0.0, 1.0);\n"
    "  vUv = aUv;\n"
    "  vColor = aColor;\n"
    "}\n";

static const char kTextFsEs[] =
    "#version 300 es\n"
    "precision highp float;\n"
    "in vec2 vUv;\n"
    "in vec4 vColor;\n"
    "uniform sampler2D uFont;\n"
    "uniform vec2 uShadowOffset;\n"
    "uniform float uBrightness;\n"
    "out vec4 FragColor;\n"
    "void main() {\n"
    "  float fg = texture(uFont, vUv).a;\n"
    "  float sh = texture(uFont, vUv - uShadowOffset).a * 0.88;\n"
    "  vec3 shadowCol = vec3(0.03, 0.03, 0.06);\n"
    "  float outA = fg + sh * (1.0 - fg);\n"
    "  if (outA < 0.004) discard;\n"
    "  vec3 outRgb = (vColor.rgb * fg + shadowCol * sh * (1.0 - fg)) / outA;\n"
    "  FragColor = vec4(outRgb * uBrightness, outA * vColor.a);\n"
    "}\n";

void HdDialogue_GlInit(bool opengl_es) {
  HdDialogue_GlDestroy();
  g_gl.opengl_es = opengl_es;
  if (!opengl_es)
    return;

  int w = 0, h = 0, ch = 0;
  unsigned char *pixels = stbi_load("hd-hud/dialogue_font_hd.png", &w, &h, &ch, 4);
  if (!pixels || w != kHdDialogueAtlasCols * kHdDialogueAtlasCellW ||
      h != kHdDialogueAtlasRows * kHdDialogueAtlasCellH) {
    HD_LOGW("HD dialogue font atlas unavailable or invalid (%dx%d); using stock SNES dialogue", w, h);
    if (pixels) stbi_image_free(pixels);
    return;
  }

  glGenTextures(1, &g_gl.font_tex);
  glBindTexture(GL_TEXTURE_2D, g_gl.font_tex);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
  glGenerateMipmap(GL_TEXTURE_2D);  // for the small letters of the item menu
  HdMenu_MeasureFont(pixels, w, h);
  stbi_image_free(pixels);

  g_gl.frame_prog = LinkProgram(kFrameVsEs, kFrameFsEs);
  g_gl.text_prog = LinkProgram(kTextVsEs, kTextFsEs);
  if (!g_gl.frame_prog || !g_gl.text_prog) {
    HdDialogue_GlDestroy();
    return;
  }

  g_gl.u_frame_box_px = glGetUniformLocation(g_gl.frame_prog, "uBoxPx");
  g_gl.u_frame_radius = glGetUniformLocation(g_gl.frame_prog, "uRadius");
  g_gl.u_frame_border = glGetUniformLocation(g_gl.frame_prog, "uBorder");
  g_gl.u_frame_brightness = glGetUniformLocation(g_gl.frame_prog, "uBrightness");

  g_gl.u_text_font = glGetUniformLocation(g_gl.text_prog, "uFont");
  g_gl.u_text_shadow_offset = glGetUniformLocation(g_gl.text_prog, "uShadowOffset");
  g_gl.u_text_brightness = glGetUniformLocation(g_gl.text_prog, "uBrightness");

  glGenVertexArrays(1, &g_gl.frame_vao);
  glGenBuffers(1, &g_gl.frame_vbo);
  glBindVertexArray(g_gl.frame_vao);
  glBindBuffer(GL_ARRAY_BUFFER, g_gl.frame_vbo);
  glBufferData(GL_ARRAY_BUFFER, 4 * 4 * sizeof(float), NULL, GL_DYNAMIC_DRAW);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)(2 * sizeof(float)));
  glEnableVertexAttribArray(1);

  glGenVertexArrays(1, &g_gl.text_vao);
  glGenBuffers(1, &g_gl.text_vbo);
  glBindVertexArray(g_gl.text_vao);
  glBindBuffer(GL_ARRAY_BUFFER, g_gl.text_vbo);
  // Up to 3 lines * 64 glyphs * 6 verts * 8 floats (pos2 + uv2 + color4)
  size_t max_verts = kHdDialogueMaxLines * kHdDialogueMaxGlyphsPerLine * 6;
  glBufferData(GL_ARRAY_BUFFER, max_verts * 8 * sizeof(float), NULL, GL_DYNAMIC_DRAW);
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(2 * sizeof(float)));
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(4 * sizeof(float)));
  glEnableVertexAttribArray(2);

  glBindVertexArray(0);
  g_gl.ready = true;
  HD_LOGI("HD dialogue font renderer ready (%dx%d atlas)", w, h);
}

unsigned HdDialogue_FontTexture(void) { return g_gl.ready ? g_gl.font_tex : 0; }

void HdDialogue_GlDestroy(void) {
  if (g_gl.font_tex) glDeleteTextures(1, &g_gl.font_tex);
  if (g_gl.frame_prog) glDeleteProgram(g_gl.frame_prog);
  if (g_gl.text_prog) glDeleteProgram(g_gl.text_prog);
  if (g_gl.frame_vao) glDeleteVertexArrays(1, &g_gl.frame_vao);
  if (g_gl.frame_vbo) glDeleteBuffers(1, &g_gl.frame_vbo);
  if (g_gl.text_vao) glDeleteVertexArrays(1, &g_gl.text_vao);
  if (g_gl.text_vbo) glDeleteBuffers(1, &g_gl.text_vbo);
  memset(&g_gl, 0, sizeof(g_gl));
}

static void EmitGlyphQuad(float *dst, const HdDialogueRectF *ndc,
                          float u0, float v0, float u1, float v1,
                          const float rgba[4]) {
  // Triangle 1: TL, BL, TR; Triangle 2: TR, BL, BR
  const float verts[6][8] = {
    {ndc->x0, ndc->y0, u0, v0, rgba[0], rgba[1], rgba[2], rgba[3]},
    {ndc->x0, ndc->y1, u0, v1, rgba[0], rgba[1], rgba[2], rgba[3]},
    {ndc->x1, ndc->y0, u1, v0, rgba[0], rgba[1], rgba[2], rgba[3]},
    {ndc->x1, ndc->y0, u1, v0, rgba[0], rgba[1], rgba[2], rgba[3]},
    {ndc->x0, ndc->y1, u0, v1, rgba[0], rgba[1], rgba[2], rgba[3]},
    {ndc->x1, ndc->y1, u1, v1, rgba[0], rgba[1], rgba[2], rgba[3]},
  };
  memcpy(dst, verts, sizeof(verts));
}

void HdDialogue_GlRender(int drawable_w, int drawable_h,
                         int vp_x, int vp_y, int vp_w, int vp_h) {
  // Never on top of the original text: the PPU has to leave it out first.
  if (!IsHdDialogueDrawable() || !g_state.box_hidden || vp_w <= 0 || vp_h <= 0)
    return;

  // The box stays on the screen when the picture is cropped.
  const HdDialogueRectF bounds = HdDialogue_Bounds();
  const MoonPearlViewport view = MoonPearlKeepVisible((MoonPearlViewport){vp_x, vp_y, vp_w, vp_h}, drawable_w, drawable_h,
                                                      bounds.x0, bounds.y0, bounds.x1, bounds.y1);
  vp_x = view.x;
  vp_y = view.y;
  vp_w = view.width;
  vp_h = view.height;

  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glViewport(vp_x, vp_y, vp_w, vp_h);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glDisable(GL_DEPTH_TEST);

  const int snes_w = g_state.snes_w;
  const int snes_h = g_state.snes_h;
  const float px_scale_y = (float)vp_h / (float)snes_h;
  const float px_scale_x = (float)vp_w / (float)snes_w;

  // 1. Draw crisp resolution-independent RPG dialogue frame if bordered.
  if (g_state.has_border && g_state.border_rows > 0) {
    float frame[4];
    FrameRect(frame);
    const float bx0 = frame[0], by0 = frame[1], bx1 = frame[2], by1 = frame[3];

    // Expand quad slightly for outer drop shadow.
    const float pad = kFramePad;
    HdDialogueRectF q = HdDialogue_ProjectSnesRectToNdc(
        bx0 - pad, by0 - pad, bx1 + pad, by1 + pad, snes_w, snes_h);
    float box_w_snes = bx1 - bx0;
    float box_h_snes = by1 - by0;
    float u_lo = -pad / box_w_snes;
    float u_hi = 1.0f + pad / box_w_snes;
    float v_lo = -pad / box_h_snes;
    float v_hi = 1.0f + pad / box_h_snes;

    float frame_verts[16] = {
      q.x0, q.y0, u_lo, v_lo,
      q.x0, q.y1, u_lo, v_hi,
      q.x1, q.y0, u_hi, v_lo,
      q.x1, q.y1, u_hi, v_hi,
    };

    glUseProgram(g_gl.frame_prog);
    glUniform2f(g_gl.u_frame_box_px, box_w_snes * px_scale_x, box_h_snes * px_scale_y);
    glUniform1f(g_gl.u_frame_radius, 3.6f * px_scale_y);
    glUniform1f(g_gl.u_frame_border, fmaxf(2.0f, 1.15f * px_scale_y));
    glUniform1f(g_gl.u_frame_brightness, g_state.brightness);

    glBindVertexArray(g_gl.frame_vao);
    glBindBuffer(GL_ARRAY_BUFFER, g_gl.frame_vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(frame_verts), frame_verts);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
  }

  // 2. Batch and draw all visible dialogue glyphs clipped to the inner text area.
  static float s_text_verts[kHdDialogueMaxLines * kHdDialogueMaxGlyphsPerLine * 6 * 8];
  int quad_count = 0;

  const float text_x0 = (float)((g_state.box_tile_x + 1) * 8) + 2.0f;
  const float text_y0 = (float)((g_state.box_tile_y + 1) * 8 - g_state.bg3_vofs) - 1.0f;
  const float text_x1 = (float)((g_state.box_tile_x + 23) * 8);
  const float text_y1 = (float)((g_state.box_tile_y + 7) * 8 - g_state.bg3_vofs) - 1.0f;

  const float atlas_w = (float)(kHdDialogueAtlasCols * kHdDialogueAtlasCellW);
  const float atlas_h = (float)(kHdDialogueAtlasRows * kHdDialogueAtlasCellH);
  const float half_u = 0.5f / atlas_w;
  const float half_v = 0.5f / atlas_h;

  for (int line = 0; line < kHdDialogueMaxLines; line++) {
    const HdDialogueLine *dl = &g_state.lines[line];
    float ly = text_y0 + (float)(line * 16 - g_state.scroll_y);
    for (int i = 0; i < dl->count; i++) {
      const HdGlyphInstance *g = &dl->glyphs[i];
      // Center uniform 8x16 SNES-equivalent glyph quad over its VWF advance slot
      // so narrow letters ('i','l','.') and wide letters ('W','Ä','Ö') share
      // identical crisp typographic stroke weight with zero horizontal stretching.
      float cx = text_x0 + (float)g->x_px + (float)g->width_px * 0.5f;
      float gx0 = cx - 4.0f;
      float gx1 = cx + 4.0f;
      float gy0 = ly;
      float gy1 = ly + 16.0f;

      HdDialogueRectF ndc = HdDialogue_ProjectSnesRectToNdc(
          gx0, gy0, gx1, gy1, snes_w, snes_h);

      int col = g->cell_idx % kHdDialogueAtlasCols;
      int row = g->cell_idx / kHdDialogueAtlasCols;
      float u0 = ((float)(col * kHdDialogueAtlasCellW)) / atlas_w + half_u;
      float u1 = ((float)((col + 1) * kHdDialogueAtlasCellW)) / atlas_w - half_u;
      float v0 = ((float)(row * kHdDialogueAtlasCellH)) / atlas_h + half_v;
      float v1 = ((float)((row + 1) * kHdDialogueAtlasCellH)) / atlas_h - half_v;

      float rgba[4];
      HdDialogue_ColorForPalette(g->pal_idx, rgba);
      EmitGlyphQuad(&s_text_verts[quad_count * 6 * 8], &ndc, u0, v0, u1, v1, rgba);
      quad_count++;
    }
  }

  if (quad_count > 0) {
    int sc[4];
    HdDialogue_ComputeScissorRect(text_x0 - 4.0f, text_y0 - 2.0f,
                                  text_x1 + 4.0f, text_y1 + 2.0f,
                                  snes_w, snes_h,
                                  vp_x, vp_y, vp_w, vp_h,
                                  drawable_w, drawable_h, sc);
    if (sc[2] > 0 && sc[3] > 0) {
      glEnable(GL_SCISSOR_TEST);
      glScissor(sc[0], sc[1], sc[2], sc[3]);

      glUseProgram(g_gl.text_prog);
      glActiveTexture(GL_TEXTURE0);
      glBindTexture(GL_TEXTURE_2D, g_gl.font_tex);
      glUniform1i(g_gl.u_text_font, 0);
      // Subtle 1.5-texel drop shadow in atlas UV space.
      glUniform2f(g_gl.u_text_shadow_offset, 2.2f / atlas_w, 3.0f / atlas_h);
      glUniform1f(g_gl.u_text_brightness, g_state.brightness);

      glBindVertexArray(g_gl.text_vao);
      glBindBuffer(GL_ARRAY_BUFFER, g_gl.text_vbo);
      glBufferSubData(GL_ARRAY_BUFFER, 0,
                      (GLsizeiptr)(quad_count * 6 * 8 * sizeof(float)),
                      s_text_verts);
      glDrawArrays(GL_TRIANGLES, 0, quad_count * 6);
      glDisable(GL_SCISSOR_TEST);
    }
  }

  glBindVertexArray(0);
  glDisable(GL_BLEND);
}

#endif  // HD_DIALOGUE_NO_GL
