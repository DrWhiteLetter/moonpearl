// The map of a dungeon in HD. HdMap_Build lays out panels, names and markers without
// OpenGL (tested on the host); the plan of a floor is a small picture of fields whose
// edges the shader draws sharp and rounded at every size.

#include "hd_dungeon_map.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "hd_menu_kit.h"

static HdDungeonMap g_map;
static bool g_map_known;

void HdMap_Sync(const HdDungeonMap *m) {
  g_map = *m;
  g_map_known = true;
}

// ---------------------------------------------------------------------------
// Names (the German ones are those of the game's own dialogue and signs)
// ---------------------------------------------------------------------------

const char *HdMap_PalaceName(int palace, bool german) {
  static const char *const kNames[kHdMapPalaces][2] = {
    {"Geheimgang", "Secret Passage"},
    {"Burg Hyrule", "Hyrule Castle"},
    {"Ost-Palast", "Eastern Palace"},
    {"W\xc3\xbcstenpalast", "Desert Palace"},
    {"Burgturm", "Castle Tower"},
    {"Sumpfpalast", "Swamp Palace"},
    {"Palast der Dunkelheit", "Palace of Darkness"},
    {"Sumpf des B\xc3\xb6sen", "Misery Mire"},
    {"Skelett-Wald", "Skull Woods"},
    {"Eispalast", "Ice Palace"},
    {"Heras Turm", "Tower of Hera"},
    {"Dorf der Verbannten", "Thieves' Town"},
    {"Schildkr\xc3\xb6tenfelsen", "Turtle Rock"},
    {"Ganons Turm", "Ganon's Tower"},
  };
  return palace >= 0 && palace < kHdMapPalaces ? kNames[palace][german ? 0 : 1] : "";
}

void HdMap_FloorName(int storey, bool german, char out[16]) {
  // The numbers are those the game shows on the wall: 1F is the ground floor.
  const int n = storey >= 0 ? storey + 1 : -storey;
  if (german) snprintf(out, 16, "%d. %s", n % 100, storey >= 0 ? "Stock" : "Keller");
  else snprintf(out, 16, storey >= 0 ? "%dF" : "B%d", n % 100);
}

// ---------------------------------------------------------------------------
// State
// ---------------------------------------------------------------------------

bool HdMap_IsActive(const HdHudFrameState *f) {
  return f->main_mod == 14 && f->sub_mod == 3 && f->ow_map_state <= 8;
}

void HdMap_Fade(const HdHudFrameState *f, float *backdrop, float *panels) {
  const float light = f->inidisp & 0x80 ? 0.0f : fminf((float)(f->inidisp & 15) / 14.0f, 1.0f);
  *backdrop = 1.0f;
  *panels = 0.0f;
  switch (f->ow_map_state) {
    case 0: *backdrop = 1.0f - light; break;           // the scene goes dark
    case 1: case 6: case 7: break;                     // the game loads
    case 2: case 5: *panels = light; break;
    case 3: case 4: *panels = 1.0f; break;
    case 8: *backdrop = 1.0f - light; break;           // the scene returns
    default: *backdrop = 0.0f; break;
  }
}

void HdMap_MoveView(const HdDungeonMap *m, HdMapView *v) {
  const int top = m->floors > 0 ? m->floors - 1 : 0;
  if (!v->open) {
    v->open = true;
    v->floor = m->link_floor;
    v->at = (float)v->floor;
    v->repeat = 0;
  } else {
    const int way = (m->up ? 1 : 0) - (m->down ? 1 : 0);
    const bool fresh = m->up != v->up || m->down != v->down;
    if (way && (fresh || v->repeat == 0)) {
      v->floor += way;
      v->repeat = fresh ? 22 : 9;
    } else if (v->repeat) {
      v->repeat--;
    }
  }
  v->up = m->up;
  v->down = m->down;
  if (v->floor > top) v->floor = top;
  if (v->floor < 0) v->floor = 0;
  v->at += ((float)v->floor - v->at) * 0.26f;
  if (fabsf((float)v->floor - v->at) < 0.01f) v->at = (float)v->floor;
}

// ---------------------------------------------------------------------------
// Layout
// ---------------------------------------------------------------------------

static const float kX0 = 4.0f, kX1 = 252.0f, kSplit0 = 84.0f, kSplit1 = 88.0f;
static const float kHeadY0 = 4.0f, kHeadY1 = 25.0f, kBodyY0 = 29.0f;
static const float kFloorPitch = 17.6f, kFloorHeight = 15.4f;

HdMapPlan HdMap_PlanArea(void) {
  const float size = 153.0f, cx = (kSplit1 + kX1) * 0.5f, cy = (kBodyY0 + (float)kHdMenuBottom) * 0.5f;
  return (HdMapPlan){cx - size * 0.5f, cy - size * 0.5f, cx + size * 0.5f, cy + size * 0.5f};
}

// Link's place: a green light with a white rim.
static void LinkDot(HdMenuList *l, float x, float y, float r, float pulse, float a) {
  static const float kGreen[4] = {0.20f, 0.80f, 0.32f, 1.0f}, kRim[4] = {0.96f, 1.0f, 0.94f, 1.0f};
  static const float kLight[4] = {0.45f, 1.0f, 0.55f, 1.0f};
  if (pulse > 0.0f) HdKit_Shape(l, x - r, y - r, x + r, y + r, r, 0.0f, kLight, kLight, a)->glow = 3.0f + 3.0f * pulse;
  HdKit_Shape(l, x - r, y - r, x + r, y + r, r, r * 0.30f, kGreen, kRim, a);
}

static void Legend(HdMenuList *l, bool german, float y, float a) {
  static const struct { const char *de, *en; } kWords[4] = {
    {"Link", "Link"}, {"Boss", "Boss"}, {"Gro\xc3\x9f" "e Truhe", "Big Chest"}, {"Treppe, T\xc3\xbcr", "Stairs, Door"},
  };
  static const float kWay[4] = {1.0f, 0.84f, 0.42f, 1.0f};
  const float x = kX0 + kPad + 6.0f;
  for (int i = 0; i < 4; i++, y += 12.4f) {
    if (i == 0) LinkDot(l, x, y, 3.0f, 0.0f, a);
    if (i == 1) HdKit_Icon(l, x, y, 11.0f, HdKit_Status(29), kWhite, a);
    if (i == 2) HdKit_Icon(l, x, y, 11.0f, HdKit_Status(51), kWhite, a);
    if (i == 3) HdKit_Shape(l, x - 3.2f, y - 1.6f, x + 3.2f, y + 1.6f, 0.8f, 0.0f, kWay, kNone, a);
    HdKit_Text(l, german ? kWords[i].de : kWords[i].en, x + 9.0f, y, 10.5f, kLeft, kSoft, a);
  }
}

static bool FindTreasure(const HdDungeonMap *m, int floor, float *cx, float *cy) {
  int n = 0, sx = 0, sy = 0;
  for (int y = 0; y < kHdMapSize; y++)
    for (int x = 0; x < kHdMapSize; x++)
      if (m->fields[floor][y][x] == kHdMapField_Treasure) n++, sx += x, sy += y;
  if (n == 0) return false;
  *cx = (float)sx / (float)n + 0.5f;
  *cy = (float)sy / (float)n + 0.5f;
  return true;
}

static bool FloorIsKnown(const HdDungeonMap *m, int floor) {
  for (int y = 0; y < kHdMapSize; y++)
    for (int x = 0; x < kHdMapSize; x++)
      if (m->fields[floor][y][x]) return true;
  return false;
}

// Strength and shift of a floor while the view glides past it.
static float FloorShare(const HdMapView *v, int floor, float *dy) {
  const float d = v->at - (float)floor, share = 1.0f - fabsf(d);
  *dy = d * 14.0f;
  return share > 0.0f ? share * share * (3.0f - 2.0f * share) : 0.0f;
}

void HdMap_Build(const HdHudFrameState *f, const HdDungeonMap *m, const HdMapView *v,
                 HdMenuList *below, HdMenuList *above) {
  static const float kChosen[4] = {0.45f, 0.72f, 1.00f, 1.0f};
  below->num_shapes = below->num_icons = below->num_glyphs = 0;
  above->num_shapes = above->num_icons = above->num_glyphs = 0;
  below->overflow = above->overflow = false;
  float backdrop, a;
  HdMap_Fade(f, &backdrop, &a);
  const float pulse = 0.5f + 0.5f * cosf((float)(f->tick % 60) * 6.2831853f / 60.0f);
  const bool german = m->german != 0;
  HdMenuList *l = below;
  if (a <= 0.0f || m->floors == 0 || m->floors > kHdMapMaxFloors) return;

  // Name of the dungeon and what Link has found in it.
  HdKit_Panel(l, kX0, kHeadY0, kX1, kHeadY1, a);
  const char *name = HdMap_PalaceName(m->palace, german);
  const float head_cy = (kHeadY0 + kHeadY1) * 0.5f;
  HdKit_Text(l, name, kX0 + kPad, head_cy, 15.5f, kLeft, kGold, a);
  if (m->level) {
    char level[16];
    snprintf(level, sizeof(level), "Level %d", m->level % 10);
    HdKit_Text(l, level, kX0 + kPad + HdMenu_TextWidth(name, 15.5f) + 8.0f, head_cy + 0.6f, 11.5f, kLeft, kSoft, a);
  }
  const bool found[3] = {m->has_map, m->has_compass, m->has_big_key};
  for (int i = 0; i < 3; i++) {
    const float x = kX1 - kPad - 8.0f - (float)(2 - i) * 19.0f;
    if (found[i]) HdKit_Icon(l, x, head_cy, 16.5f, HdKit_Status(48 + i), kWhite, a);
    else HdKit_Outline(l, x, head_cy, 16.5f, HdKit_Status(48 + i), a);
  }

  // The floors, the highest on top.
  HdKit_Panel(l, kX0, kBodyY0, kSplit0, (float)kHdMenuBottom, a);
  HdKit_Text(l, german ? "Stockwerke" : "Floors", kX0 + kPad, kBodyY0 + 8.5f, 12.5f, kLeft, kGold, a);
  const float x = kX0 + kPad, w = kSplit0 - kX0 - 2.0f * kPad, top = kBodyY0 + 16.0f;
  for (int i = 0; i < m->floors; i++) {
    const int floor = m->floors - 1 - i;
    const float y = top + (float)i * kFloorPitch, cy = y + kFloorHeight * 0.5f;
    const bool chosen = floor == v->floor;
    char label[16];
    HdKit_Slot(l, x, y, w, kFloorHeight, true, a);
    if (chosen) HdKit_Selection(l, x, y, w, kFloorHeight, kChosen, pulse, a);
    HdMap_FloorName(floor - m->basements, german, label);
    HdKit_Text(l, label, x + 5.0f, cy, 11.5f, kLeft, chosen ? kInk : kSoft, a);
    const bool link = m->link_shown && floor == m->link_floor;
    if (link) LinkDot(l, x + w - 6.8f, cy, 3.0f, 0.0f, a);
    if (m->boss_shown && floor == m->boss_floor) HdKit_Icon(l, x + w - (link ? 17.0f : 6.8f), cy, 11.0f, HdKit_Status(29), kWhite, a);
  }
  if (m->floors <= 4) Legend(l, german, (float)kHdMenuBottom - 45.0f, a);

  HdKit_Panel(l, kSplit1, kBodyY0, kX1, (float)kHdMenuBottom, a);
  const HdMapPlan p = HdMap_PlanArea();
  const float unit = (p.x1 - p.x0) / (float)kHdMapSize;
  for (int floor = 0; floor < m->floors; floor++) {
    float dy, tx, ty;
    const float share = FloorShare(v, floor, &dy) * a;
    if (share <= 0.0f) continue;
    if (!FloorIsKnown(m, floor))
      HdKit_Text(above, german ? "Noch unbekannt" : "Still unknown", (p.x0 + p.x1) * 0.5f,
                 p.y0 + 12.0f + dy * 0.5f, 12.5f, kCenter, kSoft, share);
    if (FindTreasure(m, floor, &tx, &ty))
      HdKit_Icon(above, p.x0 + tx * unit, p.y0 + ty * unit + dy, 11.5f, HdKit_Status(51), kWhite, share);
    if (m->boss_shown && floor == m->boss_floor)
      HdKit_Icon(above, p.x0 + m->boss_x * unit, p.y0 + m->boss_y * unit + dy, 13.5f + 1.5f * pulse,
                 HdKit_Status(29), kWhite, share);
    if (m->link_shown && floor == m->link_floor)
      LinkDot(above, p.x0 + m->link_x * unit, p.y0 + m->link_y * unit + dy, 3.6f, pulse, share);
  }
}

// ---------------------------------------------------------------------------
// OpenGL ES 3.0
// ---------------------------------------------------------------------------

#ifndef HD_HUD_NO_GL

#include "third_party/gl_core/gl_core_3_1.h"

// A free edge around the fields, so that rooms at the border get their outline.
enum { kEdge = 2, kTexSize = kHdMapSize + 2 * kEdge };

static struct {
  bool ready, picture, was_active;
  GLuint prog, vao, vbo, tex;
  GLint u_tex, u_floor, u_alpha;
  uint8_t shown[kHdMapMaxFloors][kHdMapSize][kHdMapSize];
  bool filled;
  HdMapView view;
  uint32_t tick;
} g_gl;

static const char kPlanVs[] =
    "#version 300 es\n"
    "layout(location = 0) in vec4 aPos;\n"  // position, place on the plan in fields
    "out vec2 vField;\n"
    "void main() { gl_Position = vec4(aPos.xy, 0.0, 1.0); vField = aPos.zw; }\n";

// The channels hold: any room, seen room, stairs. Reading between two fields gives a
// ramp across the edge; four readings make it wider and round the corners.
static const char kPlanFs[] =
    "#version 300 es\n"
    "precision highp float;\n"
    "precision highp sampler2DArray;\n"
    "in vec2 vField;\n"
    "uniform sampler2DArray uTex;\n"
    "uniform float uFloor;\n"
    "uniform float uAlpha;\n"
    "out vec4 FragColor;\n"
    "vec3 at(vec2 p) { return texture(uTex, vec3((p + 2.0) / 84.0, uFloor)).rgb; }\n"
    "vec4 over(vec4 low, vec3 c, float a) { return vec4(c * a, a) + low * (1.0 - a); }\n"
    "void main() {\n"
    "  vec2 p = vField;\n"
    "  vec3 m = (at(p + vec2(0.34, 0.12)) + at(p + vec2(-0.12, 0.34)) + at(p + vec2(-0.34, -0.12)) + at(p + vec2(0.12, -0.34))) * 0.25;\n"
    "  float px = fwidth(p.x);\n"
    "  float aa = clamp(px * 0.75, 0.02, 0.4);\n"
    "  vec2 cell = abs(fract(p / 16.0 + 0.5) - 0.5) * 16.0;\n"
    "  float grid = 1.0 - smoothstep(px * 0.5, px * 1.5, min(cell.x, cell.y));\n"
    "  vec4 c = over(vec4(0.0), vec3(0.62, 0.74, 1.0), grid * 0.13);\n"
    "  vec3 low = (at(p + vec2(0.7, -0.4)) + at(p + vec2(-0.7, -0.4)) + at(p + vec2(0.0, -1.1)) + at(p + vec2(0.0, 0.3))) * 0.25;\n"
    "  c = over(c, vec3(0.0, 0.01, 0.04), low.r * 0.55);\n"
    "  float room = smoothstep(0.5 - aa, 0.5 + aa, m.r);\n"
    "  float seen = smoothstep(0.35, 0.65, m.g / max(m.r, 0.001));\n"
    "  float line = 1.0 - smoothstep(0.72 - aa, 0.72 + aa, m.r);\n"
    "  vec3 fill = mix(vec3(0.13, 0.22, 0.44), vec3(0.20, 0.45, 0.86), seen);\n"
    "  fill *= 1.10 - 0.22 * fract(p.y / 16.0);\n"
    "  vec3 rim = mix(vec3(0.38, 0.51, 0.79), vec3(0.72, 0.88, 1.0), seen);\n"
    "  c = over(c, mix(fill, rim, line), room);\n"
    "  float way = smoothstep(0.42 - aa, 0.42 + aa, m.b);\n"
    "  c = over(c, vec3(1.0, 0.84, 0.42), way);\n"
    "  FragColor = c * uAlpha;\n"
    "}\n";

void HdMap_GlDestroy(void) {
  if (g_gl.prog) glDeleteProgram(g_gl.prog);
  if (g_gl.vao) glDeleteVertexArrays(1, &g_gl.vao);
  if (g_gl.vbo) glDeleteBuffers(1, &g_gl.vbo);
  if (g_gl.tex) glDeleteTextures(1, &g_gl.tex);
  memset(&g_gl, 0, sizeof(g_gl));
}

void HdMap_GlInit(void) {
  HdMap_GlDestroy();
  if (!HdMenu_GlReady()) return;
  g_gl.prog = HdKit_GlLink(kPlanVs, kPlanFs);
  if (!g_gl.prog) return;
  g_gl.u_tex = glGetUniformLocation(g_gl.prog, "uTex");
  g_gl.u_floor = glGetUniformLocation(g_gl.prog, "uFloor");
  g_gl.u_alpha = glGetUniformLocation(g_gl.prog, "uAlpha");
  glGenVertexArrays(1, &g_gl.vao);
  glGenBuffers(1, &g_gl.vbo);
  glBindVertexArray(g_gl.vao);
  glBindBuffer(GL_ARRAY_BUFFER, g_gl.vbo);
  glBufferData(GL_ARRAY_BUFFER, 24 * sizeof(float), NULL, GL_DYNAMIC_DRAW);
  glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 0, (void *)0);
  glEnableVertexAttribArray(0);
  glBindVertexArray(0);
  glActiveTexture(GL_TEXTURE0);
  glGenTextures(1, &g_gl.tex);
  glBindTexture(GL_TEXTURE_2D_ARRAY, g_gl.tex);
  glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8, kTexSize, kTexSize, kHdMapMaxFloors, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
  g_gl.ready = true;
}

static void UploadFields(void) {
  static uint8_t pixels[kTexSize][kTexSize][4];
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D_ARRAY, g_gl.tex);
  for (int floor = 0; floor < g_map.floors; floor++) {
    if (g_gl.filled && !memcmp(g_gl.shown[floor], g_map.fields[floor], sizeof(g_gl.shown[floor]))) continue;
    memcpy(g_gl.shown[floor], g_map.fields[floor], sizeof(g_gl.shown[floor]));
    memset(pixels, 0, sizeof(pixels));
    for (int y = 0; y < kHdMapSize; y++) {
      for (int x = 0; x < kHdMapSize; x++) {
        const uint8_t v = g_map.fields[floor][y][x];
        uint8_t *q = pixels[y + kEdge][x + kEdge];
        q[0] = v ? 255 : 0;
        q[1] = v && v != kHdMapField_Unseen ? 255 : 0;
        q[2] = v == kHdMapField_Way ? 255 : 0;
      }
    }
    glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, floor, kTexSize, kTexSize, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
  }
  g_gl.filled = true;
}

static void DrawPlan(const HdHudFrameState *f, float alpha) {
  const HdMapPlan p = HdMap_PlanArea();
  const float unit = (p.x1 - p.x0) / (float)kHdMapSize, out = 1.0f;
  glUseProgram(g_gl.prog);
  glBindTexture(GL_TEXTURE_2D_ARRAY, g_gl.tex);
  glUniform1i(g_gl.u_tex, 0);
  glBindVertexArray(g_gl.vao);
  glBindBuffer(GL_ARRAY_BUFFER, g_gl.vbo);
  for (int floor = 0; floor < g_map.floors; floor++) {
    float dy;
    const float share = FloorShare(&g_gl.view, floor, &dy) * alpha;
    if (share <= 0.0f) continue;
    const float x0 = HdKit_NdcX(f, p.x0 - out * unit), x1 = HdKit_NdcX(f, p.x1 + out * unit);
    const float y0 = HdKit_NdcY(f, p.y0 - out * unit + dy), y1 = HdKit_NdcY(f, p.y1 + out * unit + dy);
    const float a = -out, b = (float)kHdMapSize + out;
    const float verts[24] = {
      x0, y0, a, a, x0, y1, a, b, x1, y0, b, a, x1, y0, b, a, x0, y1, a, b, x1, y1, b, b,
    };
    glUniform1f(g_gl.u_floor, (float)floor);
    glUniform1f(g_gl.u_alpha, share);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(verts), verts);
    glDrawArrays(GL_TRIANGLES, 0, 6);
  }
}

bool HdMap_GlRender(const HdHudFrameState *f, unsigned status_tex, unsigned items_tex, unsigned font_tex,
                    int screen_w, int screen_h, int vp_x, int vp_y, int vp_w, int vp_h) {
  static HdMenuList below, above;
  static const float kNight[4] = {0.008f, 0.014f, 0.045f, 0.60f}, kPlain[4] = {0.020f, 0.032f, 0.080f, 1.0f};
  if (!g_gl.ready || !font_tex) return false;
  if (!HdMap_IsActive(f)) {
    g_gl.was_active = g_gl.picture = g_gl.view.open = false;
    g_map_known = false;
    return false;
  }
  float backdrop, panels;
  HdMap_Fade(f, &backdrop, &panels);
  if (panels > 0.0f && !g_map_known) return false;

  const HdKitTarget t = {status_tex, items_tex, font_tex, screen_w, screen_h, vp_x, vp_y, vp_w, vp_h};
  // The last picture of the scene stays behind the map. After loading a saved state
  // there is none.
  if (!g_gl.was_active) g_gl.picture = f->ow_map_state == 0 && HdKit_GlKeepPicture(&t);
  g_gl.was_active = true;

  HdKit_GlBegin(f, &t);
  const float far = 4.0f * (float)(f->snes_w + f->snes_h);
  below.num_shapes = below.num_icons = below.num_glyphs = 0;
  HdKit_Shape(&below, -far, -far, far, far, 0.0f, 0.0f, g_gl.picture ? kNight : kPlain, kNone, backdrop)->frost =
      g_gl.picture ? 1.0f : 0.0f;
  HdKit_GlDraw(f, &t, &below, 1.0f, g_gl.picture);
  if (panels > 0.0f) {
    if (f->tick != g_gl.tick) HdMap_MoveView(&g_map, &g_gl.view);
    g_gl.tick = f->tick;
    UploadFields();
    HdMap_Build(f, &g_map, &g_gl.view, &below, &above);
    HdKit_GlDraw(f, &t, &below, 1.0f, g_gl.picture);
    DrawPlan(f, panels);
    HdKit_GlDraw(f, &t, &above, 1.0f, g_gl.picture);
  }
  HdKit_GlEnd();
  return true;
}

#endif  // HD_HUD_NO_GL
