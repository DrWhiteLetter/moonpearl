// The world map in HD. HdWorld_Build lays out panels, names and markers without OpenGL
// (tested on the host). The ground is drawn once into a picture, from the drawn tiles of
// the HD pack and, where it has none, from the graphics of the game.

#include "hd_world_map.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hd_menu_kit.h"

static HdWorldMap g_world;
static bool g_world_known;

void HdWorld_Sync(const HdWorldMap *w) {
  g_world = *w;
  g_world_known = true;
}

// ---------------------------------------------------------------------------
// Names (the German ones are those of the game's own signs and dialogue)
// ---------------------------------------------------------------------------

static const HdWorldPlace kPlaces[] = {
  {"Verlorene|W\xc3\xa4lder", "Lost|Woods", 560, 520, 0x00, 0, 1},
  {"Todesberg", "Death Mountain", 2350, 600, 0x03, 0, 1},
  {"Kakariko", "Kakariko", 530, 1780, 0x18, 0, 1},
  {"Burg Hyrule", "Hyrule Castle", 2048, 1890, 0x1b, 0, 1},
  {"Ost-Palast", "Eastern Palace", 3560, 1960, 0x1e, 0, 1},
  {"W\xc3\xbcste der|Geheimnisse", "Desert of|Mystery", 700, 3830, 0x30, 0, 1},
  {"Hylia See", "Lake Hylia", 3130, 3750, 0x35, 0, 1},
  {"Heras Turm", "Tower of Hera", 2296, 235, 0x03, 0, 0},
  {"Kathedrale", "Sanctuary", 1888, 1150, 0x13, 0, 0},
  {"Friedhof", "Graveyard", 2310, 1420, 0x14, 0, 0},
  {"Magieshop", "Magic Shop", 3290, 1400, 0x16, 0, 0},
  {"Wasserfall|der W\xc3\xbcnsche", "Waterfall|of Wishing", 3680, 600, 0x0f, 0, 0},
  {"Schmiede", "Smithy", 1248, 2230, 0x22, 0, 0},
  {"Links Haus", "Link's House", 2236, 2890, 0x2c, 0, 0},
  {"Skelett-|Wald", "Skull|Woods", 660, 560, 0x40, 1, 1},
  {"Todesberg", "Death Mountain", 2350, 600, 0x43, 1, 1},
  {"Dorf der|Verbannten", "Village of|Outcasts", 530, 2300, 0x58, 1, 1},
  {"Pyramide", "Pyramid", 2048, 2010, 0x5b, 1, 1},
  {"Sumpf|des B\xc3\xb6sen", "Misery|Mire", 520, 3720, 0x70, 1, 1},
};

const HdWorldPlace *HdWorld_Places(int *count) {
  *count = (int)(sizeof(kPlaces) / sizeof(kPlaces[0]));
  return kPlaces;
}

const char *HdWorld_BirdName(int spot, bool german) {
  static const char *const kNames[kHdWorldBirdSpots][2] = {
    {"Todesberg", "Mountain"}, {"Magieshop", "Magic Shop"}, {"Kakariko", "Kakariko"},
    {"Links Haus", "Link's House"}, {"Osten", "The East"}, {"W\xc3\xbcste", "Desert"},
    {"Sumpf", "Swamp"}, {"Hylia See", "Lake Hylia"},
  };
  return spot >= 0 && spot < kHdWorldBirdSpots ? kNames[spot][german ? 0 : 1] : "";
}

// ---------------------------------------------------------------------------
// State
// ---------------------------------------------------------------------------

bool HdWorld_IsActive(const HdHudFrameState *f) {
  return f->main_mod == 14 && (f->sub_mod == 7 || f->sub_mod == 10) && f->ow_map_state <= 6;
}

void HdWorld_Fade(const HdHudFrameState *f, float *backdrop, float *panels, float *light) {
  const float on = f->inidisp & 0x80 ? 0.0f : fminf((float)(f->inidisp & 15) / 14.0f, 1.0f);
  // The map of the bird has one step of loading less.
  const int brighten = f->sub_mod == 10 ? 3 : 4;
  *backdrop = *light = 1.0f;
  *panels = 0.0f;
  if (f->ow_map_state == 0) *backdrop = 1.0f - on;
  else if (f->ow_map_state == brighten) *panels = on;
  else if (f->ow_map_state == 6) *panels = *light = on;  // the game reloads the scene in the dark
  else if (f->ow_map_state > brighten) *panels = 1.0f;
}

static const float kNearSpan = 1600.0f;  // pixels of the world along the closer view

static float Clamp(float v, float lo, float hi) { return v < lo ? lo : v > hi ? hi : v; }

void HdWorld_MoveView(const HdWorldMap *w, HdWorldView *v) {
  const float half = kNearSpan * 0.5f, end = (float)kHdWorldSize - half, step = 24.0f;
  if (!v->open) {
    v->open = true;
    v->near = w->near ? 1.0f : 0.0f;
    v->x = v->to_x = Clamp((float)w->link_x, half, end);
    v->y = v->to_y = Clamp((float)w->link_y, half, end);
    return;
  }
  if (w->near) {
    v->to_x = Clamp(v->to_x + step * (float)((w->right != 0) - (w->left != 0)), half, end);
    v->to_y = Clamp(v->to_y + step * (float)((w->down != 0) - (w->up != 0)), half, end);
  } else if (v->near < 0.01f) {
    // The next closer look starts at Link again, as in the original.
    v->x = v->to_x = Clamp((float)w->link_x, half, end);
    v->y = v->to_y = Clamp((float)w->link_y, half, end);
  }
  v->x += (v->to_x - v->x) * 0.3f;
  v->y += (v->to_y - v->y) * 0.3f;
  const float goal = w->near ? 1.0f : 0.0f;
  v->near += (goal - v->near) * 0.2f;
  if (fabsf(goal - v->near) < 0.004f) v->near = goal;
}

// ---------------------------------------------------------------------------
// Layout
// ---------------------------------------------------------------------------

static const float kX0 = 4.0f, kX1 = 252.0f, kY0 = 4.0f, kSide = 60.0f;
static const float kPlanPad = 2.0f;

HdWorldPlan HdWorld_Plan(const HdWorldView *v) {
  const float size = (float)kHdMenuBottom - kY0 - 2.0f * kPlanPad;
  HdWorldPlan p;
  p.x1 = kX1 - kPlanPad;
  p.x0 = p.x1 - size;
  p.y0 = kY0 + kPlanPad;
  p.y1 = p.y0 + size;
  const float span = (float)kHdWorldSize * powf(kNearSpan / (float)kHdWorldSize, v->near);
  const float half = span * 0.5f, middle = (float)kHdWorldSize * 0.5f;
  // On the way to the whole world the middle returns with the growing view.
  const float share = ((float)kHdWorldSize - span) / ((float)kHdWorldSize - kNearSpan);
  p.scale = size / span;
  p.wx = middle + (v->x - middle) * share - half;
  p.wy = middle + (v->y - middle) * share - half;
  return p;
}

static void LinkDot(HdMenuList *l, float x, float y, float r, float pulse, float a) {
  static const float kGreen[4] = {0.20f, 0.80f, 0.32f, 1.0f}, kRim[4] = {0.96f, 1.0f, 0.94f, 1.0f};
  static const float kLight[4] = {0.45f, 1.0f, 0.55f, 1.0f};
  HdKit_Shape(l, x - r, y - r, x + r, y + r, r, 0.0f, kLight, kLight, a)->glow = 3.0f + 3.0f * pulse;
  HdKit_Shape(l, x - r, y - r, x + r, y + r, r, r * 0.30f, kGreen, kRim, a);
}

static void PortalDot(HdMenuList *l, float x, float y, float r, float pulse, float a) {
  static const float kViolet[4] = {0.62f, 0.36f, 0.95f, 1.0f}, kRim[4] = {0.95f, 0.90f, 1.0f, 1.0f};
  HdKit_Shape(l, x - r, y - r, x + r, y + r, r, 0.0f, kViolet, kViolet, a)->glow = 3.0f + 3.0f * pulse;
  HdKit_Shape(l, x - r, y - r, x + r, y + r, r, r * 0.30f, kViolet, kRim, a);
}

static void Number(HdMenuList *l, int n, float x, float y, float r, const float fill[4], float a) {
  static const float kRim[4] = {1.0f, 0.95f, 0.82f, 1.0f};
  char text[2] = {(char)('0' + n % 10), 0};
  HdKit_Shape(l, x - r, y - r, x + r, y + r, r, r * 0.18f, fill, kRim, a);
  HdKit_Text(l, text, x, y, r * 2.0f, kCenter, kWhite, a);
}

static const float kRed[4] = {0.80f, 0.16f, 0.14f, 1.0f}, kBlue[4] = {0.13f, 0.30f, 0.62f, 1.0f};

static void GoalRing(HdMenuList *l, float x, float y, float r, float a) {
  static const float kFire[4] = {1.0f, 0.42f, 0.22f, 1.0f};
  HdKit_Shape(l, x - r, y - r, x + r, y + r, r, 0.0f, kFire, kFire, a)->glow = 3.0f;
  HdKit_Shape(l, x - r, y - r, x + r, y + r, r, 0.9f, kNone, kWhite, a);
}

// The ring marks the place itself, the sign stands above it.
static void Goal(HdMenuList *l, const HdWorldPlan *p, const HdWorldGoal *g, float x, float y, float pulse, float a) {
  GoalRing(l, x, y, 2.4f + 1.4f * pulse, a);
  HdHudIconRef ref = HdKit_Status(30);
  switch (g->kind) {
    case kHdGoal_Courage: ref = (HdHudIconRef){kHdAtlas_Items, 33}; break;
    case kHdGoal_Power: ref = (HdHudIconRef){kHdAtlas_Items, 32}; break;
    case kHdGoal_Wisdom: ref = (HdHudIconRef){kHdAtlas_Items, 31}; break;
    case kHdGoal_Sword: ref = HdHud_MapSword(2); break;
    case kHdGoal_Wizard: ref = HdKit_Status(29); break;
    case kHdGoal_Crystal: ref = HdKit_Status(47); break;
    default: break;
  }
  // At the upper edge the sign hangs below its place.
  const float side = y - kY0 < 19.0f ? 1.0f : -1.0f;
  // Only the sign gives way at the sides, the ring stays on the place.
  x = Clamp(x, p->x0 + 8.0f, p->x1 - (g->number ? 11.0f : 8.0f));
  if (g->kind == kHdGoal_Beacon) {
    HdKit_Icon(l, x, y + side * 8.5f, 13.0f, ref, kWhite, a);
    return;
  }
  HdKit_Icon(l, x, y + side * 10.5f, 14.0f, ref, kWhite, a);
  if (g->number) Number(l, g->number, x + 6.5f, y + side * 10.5f + 4.0f, 3.9f, kRed, a);
}

static bool OnPlan(const HdWorldPlan *p, float x, float y, float room) {
  return x >= p->x0 + room && x <= p->x1 - room && y >= p->y0 + room && y <= p->y1 - room;
}

static void PlaceNames(HdMenuList *l, const HdWorldMap *w, const HdWorldView *v, const HdWorldPlan *p, float a) {
  for (size_t i = 0; i < sizeof(kPlaces) / sizeof(kPlaces[0]); i++) {
    const HdWorldPlace *n = &kPlaces[i];
    if (n->dark != w->dark) continue;
    const float share = n->large ? 1.0f : v->near;
    if (share <= 0.02f) continue;
    const char *text = w->german ? n->de : n->en, *bar = strchr(text, '|');
    const float size = (n->large ? 9.5f : 8.5f) + 3.0f * v->near;
    const float x = p->x0 + ((float)n->x - p->wx) * p->scale, y = p->y0 + ((float)n->y - p->wy) * p->scale;
    char row[2][24];
    snprintf(row[0], sizeof(row[0]), "%.*s", bar ? (int)(bar - text) : 23, text);
    snprintf(row[1], sizeof(row[1]), "%s", bar ? bar + 1 : "");
    const float half = fmaxf(HdMenu_TextWidth(row[0], size), HdMenu_TextWidth(row[1], size)) * 0.5f;
    if (x - half < p->x0 + 3.0f || x + half > p->x1 - 3.0f || !OnPlan(p, x, y, size * (bar ? 1.0f : 0.6f))) continue;
    // The ground is colourful: a dark plate keeps the name readable.
    static const float kPlate[4] = {0.02f, 0.035f, 0.09f, 0.58f};
    const float tall = size * (bar ? 0.76f : 0.42f);
    HdKit_Shape(l, x - half - 2.5f, y - tall, x + half + 2.5f, y + tall, 2.5f, 0.0f, kPlate, kPlate, a * share);
    for (int r = 0; r < (bar ? 2 : 1); r++)
      HdKit_Text(l, row[r], x, y + (bar ? size * 0.36f * (r ? 1.0f : -1.0f) : 0.0f), size, kCenter, kInk, a * share);
  }
}

static void Side(HdMenuList *l, const HdWorldMap *w, float pulse, float a) {
  static const float kChosen[4] = {0.45f, 0.72f, 1.00f, 1.0f};
  const bool de = w->german != 0;
  const float x = kX0 + kPad, x1 = kX0 + kSide, bottom = (float)kHdMenuBottom;
  HdKit_Panel(l, kX0, kY0, x1, bottom, a);
  if (w->bird) {
    HdKit_TextBox(l, de ? "Flugziel" : "Fly to", x, kY0 + 11.0f, kSide - 2.0f * kPad, 14.0f, kLeft, kGold, a);
    for (int i = 0; i < kHdWorldBirdSpots; i++) {
      const float y = kY0 + 21.0f + (float)i * 20.4f, h = 18.0f;
      HdKit_Slot(l, kX0 + 3.0f, y, kSide - 6.0f, h, true, a);
      if (i == w->bird_choice) HdKit_Selection(l, kX0 + 3.0f, y, kSide - 6.0f, h, kChosen, pulse, a);
      Number(l, i + 1, kX0 + 10.0f, y + h * 0.5f, 4.2f, i == w->bird_choice ? kRed : kBlue, a);
      HdKit_TextBox(l, HdWorld_BirdName(i, de), kX0 + 17.0f, y + h * 0.5f, kSide - 23.0f, 10.0f, kLeft,
                    i == w->bird_choice ? kInk : kSoft, a);
    }
    return;
  }
  HdKit_Text(l, "Hyrule", x, kY0 + 11.0f, 15.5f, kLeft, kGold, a);
  HdKit_TextBox(l, w->dark ? (de ? "Schattenwelt" : "Dark World") : (de ? "Lichtwelt" : "Light World"),
                x, kY0 + 23.0f, kSide - 2.0f * kPad, 11.0f, kLeft, kSoft, a);

  float y = kY0 + 44.0f;
  const float ix = x + 4.0f, tx = x + 12.0f, tw = x1 - tx - 3.0f;
  LinkDot(l, ix, y, 3.0f, 0.0f, a);
  HdKit_TextBox(l, "Link", tx, y, tw, 10.5f, kLeft, kSoft, a);
  if (w->num_goals) {
    y += 13.0f;
    GoalRing(l, ix, y, 3.0f, a);
    HdKit_TextBox(l, de ? "Ziel" : "Goal", tx, y, tw, 10.5f, kLeft, kSoft, a);
  }
  if (w->portal_shown) {
    y += 13.0f;
    PortalDot(l, ix, y, 3.0f, 0.0f, a);
    HdKit_TextBox(l, de ? "Weltentor" : "Portal", tx, y, tw, 10.5f, kLeft, kSoft, a);
  }

  y = bottom - 21.0f;
  HdKit_TextBox(l, w->near ? (de ? "R: Ganz" : "R: All") : (de ? "R: Nah" : "R: Near"),
                x, y, kSide - 2.0f * kPad, 10.0f, kLeft, kSoft, a);
  HdKit_TextBox(l, w->near ? (de ? "Kreuz: Bewegen" : "Pad: Move") : (de ? "X: Schlie\xc3\x9f" "en" : "X: Close"),
                x, y + 11.0f, kSide - 2.0f * kPad, 10.0f, kLeft, kSoft, a);
}

void HdWorld_Build(const HdHudFrameState *f, const HdWorldMap *w, const HdWorldView *v,
                   HdMenuList *below, HdMenuList *above) {
  below->num_shapes = below->num_icons = below->num_glyphs = 0;
  above->num_shapes = above->num_icons = above->num_glyphs = 0;
  below->overflow = above->overflow = false;
  float backdrop, a, light;
  HdWorld_Fade(f, &backdrop, &a, &light);
  if (a <= 0.0f) return;
  const float pulse = 0.5f + 0.5f * cosf((float)(f->tick % 60) * 6.2831853f / 60.0f);
  const HdWorldPlan p = HdWorld_Plan(v);
  Side(below, w, pulse, a);
  HdKit_Panel(below, p.x0 - kPlanPad, p.y0 - kPlanPad, p.x1 + kPlanPad, p.y1 + kPlanPad, a);

  PlaceNames(above, w, v, &p, a);
#define PLACE(wx_, wy_) \
  const float x = p.x0 + ((float)(wx_) - p.wx) * p.scale, y = p.y0 + ((float)(wy_) - p.wy) * p.scale
  if (w->bird) {
    for (int k = 0; k < kHdWorldBirdSpots; k++) {
      const int i = k < w->bird_choice ? k : k < kHdWorldBirdSpots - 1 ? k + 1 : w->bird_choice;  // the chosen one on top
      PLACE(w->bird_x[i], w->bird_y[i]);
      const bool chosen = i == w->bird_choice;
      Number(above, i + 1, Clamp(x, p.x0 + 5.5f, p.x1 - 5.5f), Clamp(y, p.y0 + 5.5f, p.y1 - 5.5f),
             chosen ? 5.0f + 0.5f * pulse : 4.0f, chosen ? kRed : kBlue, a);
    }
  }
  for (int i = 0; i < w->num_goals && i < kHdWorldMaxGoals; i++) {
    PLACE(w->goals[i].x, w->goals[i].y);
    if (OnPlan(&p, x, y, 0.0f)) Goal(above, &p, &w->goals[i], x, y, pulse, a);
  }
  if (w->portal_shown) {
    PLACE(w->portal_x, w->portal_y);
    if (OnPlan(&p, x, y, 0.0f)) PortalDot(above, x, y, 3.2f, pulse, a);
  }
  {
    PLACE(w->link_x, w->link_y);
    if (OnPlan(&p, x, y, 0.0f)) LinkDot(above, x, y, 3.4f, pulse, a);
  }
#undef PLACE
}

// ---------------------------------------------------------------------------
// OpenGL ES 3.0
// ---------------------------------------------------------------------------

#ifndef HD_HUD_NO_GL

#include "third_party/gl_core/gl_core_3_1.h"
#include "hd_tile_layer.h"

static struct {
  bool ready, picture, was_active, failed;
  GLuint prog, vao, vbo, ibo, tex;  // the drawn tiles
  GLuint plan_prog, plan_vao, plan_vbo, mist_prog;
  GLint u_place, u_atlas, u_cols, u_reach, u_alpha, u_area, u_round;
  GLint u_plan_tex, u_plan_alpha, u_plan_area, u_plan_round;
  GLint u_mist_tex, u_mist_alpha, u_mist_dark, u_mist_area, u_mist_round;
  int row_start[kHdWorldBlocks + 1];  // first tile of each row of blocks
  bool dark;
  HdWorldView view;
  uint32_t tick;
} g_gl;

// Both shaders cut the map to a rounded window. uArea: middle and half size in pixels.
#define ROUND_WINDOW \
    "uniform vec4 uArea;\n" \
    "uniform float uRound;\n" \
    "float window() {\n" \
    "  if (uRound < 0.0) return 1.0;\n" \
    "  vec2 q = abs(gl_FragCoord.xy - uArea.xy) - uArea.zw + uRound;\n" \
    "  float d = length(max(q, vec2(0.0))) + min(max(q.x, q.y), 0.0) - uRound;\n" \
    "  return clamp(0.5 - d, 0.0, 1.0);\n" \
    "}\n"

static const char kTilesVs[] =
    "#version 300 es\n"
    "layout(location = 0) in highp uvec2 aTile;\n"  // block, cell, flips | colour behind, corner
    "uniform vec4 uPlace;\n"  // position of block 0 and size of a block
    "uniform int uCols;\n"
    "out vec2 vIn;\n"
    "flat out ivec2 vCell;\n"
    "flat out vec3 vBack;\n"
    "void main() {\n"
    "  vec2 corner = vec2(float((aTile.y >> 24) & 1u), float(aTile.y >> 25));\n"
    "  vec2 block = vec2(float(aTile.x & 255u), float((aTile.x >> 8) & 255u));\n"
    "  gl_Position = vec4(uPlace.xy + (block + corner) * uPlace.zw, 0.0, 1.0);\n"
    "  int cell = int((aTile.x >> 16) & 16383u);\n"
    "  vCell = ivec2(cell % uCols, cell / uCols) * 66 + 1;\n"
    "  vIn = vec2((aTile.x & 0x40000000u) != 0u ? 1.0 - corner.x : corner.x,\n"
    "             (aTile.x & 0x80000000u) != 0u ? 1.0 - corner.y : corner.y) * 64.0;\n"
    "  vBack = vec3(float(aTile.y & 255u), float((aTile.y >> 8) & 255u), float((aTile.y >> 16) & 255u)) / 255.0;\n"
    "}\n";

// A pixel of the map covers several texels of the tile. 4 x 4 readings between two texels
// each take the average of all of them, so nothing flickers and no line gets lost.
static const char kTilesFs[] =
    "#version 300 es\n"
    "precision highp float;\n"
    "precision highp int;\n"
    "in vec2 vIn;\n"
    "flat in ivec2 vCell;\n"
    "flat in vec3 vBack;\n"
    "uniform sampler2D uAtlas;\n"
    "uniform float uReach;\n"  // texels of a tile per pixel
    "uniform float uAlpha;\n"
    ROUND_WINDOW
    "out vec4 FragColor;\n"
    "void main() {\n"
    "  vec2 size = vec2(textureSize(uAtlas, 0));\n"
    "  vec4 sum = vec4(0.0);\n"
    "  for (int j = 0; j < 4; j++)\n"
    "    for (int i = 0; i < 4; i++) {\n"
    "      vec2 q = clamp(vIn + (vec2(float(i), float(j)) - 1.5) * uReach * 0.25, 0.5, 63.5);\n"
    "      vec4 c = textureLod(uAtlas, (vec2(vCell) + q) / size, 0.0);\n"
    "      sum += vec4(c.rgb * c.a, c.a);\n"
    "    }\n"
    "  sum *= 1.0 / 16.0;\n"
    "  float a = uAlpha * window();\n"
    "  FragColor = vec4((sum.rgb + vBack * (1.0 - sum.a)) * a, a);\n"
    "}\n";

static const char kPlanVs[] =
    "#version 300 es\n"
    "layout(location = 0) in vec4 aPos;\n"
    "out vec2 vUv;\n"
    "void main() { gl_Position = vec4(aPos.xy, 0.0, 1.0); vUv = aPos.zw; }\n";

static const char kPlanFs[] =
    "#version 300 es\n"
    "precision highp float;\n"
    "in vec2 vUv;\n"
    "uniform sampler2D uTex;\n"
    "uniform float uAlpha;\n"
    ROUND_WINDOW
    "out vec4 FragColor;\n"
    "void main() {\n"
    "  float a = uAlpha * window();\n"
    "  FragColor = vec4(texture(uTex, vUv, -0.4).rgb * a, a);\n"
    "}\n";

// Death Mountain lies far above the land around it, and its cliffs just end where its areas
// end. Clouds at its foot hide that edge and rise in the chasm. They stay low enough to leave
// the caves and paths on both sides clear.
static const char kMistFs[] =
    "#version 300 es\n"
    "precision highp float;\n"
    "in vec2 vUv;\n"
    "uniform sampler2D uTex;\n"
    "uniform float uAlpha;\n"
    "uniform float uDark;\n"
    ROUND_WINDOW
    "out vec4 FragColor;\n"
    "float spot(vec2 p) { return fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453); }\n"
    "float noise(vec2 p) {\n"
    "  vec2 i = floor(p), f = fract(p);\n"
    "  f = f * f * (3.0 - 2.0 * f);\n"
    "  return mix(mix(spot(i), spot(i + vec2(1.0, 0.0)), f.x), mix(spot(i + vec2(0.0, 1.0)), spot(i + 1.0), f.x), f.y);\n"
    "}\n"
    "void main() {\n"
    "  vec2 p = vUv * 4096.0;\n"
    "  float n = noise(p / 74.0) * 0.55 + noise(p / 31.0 + 7.0) * 0.30 + noise(p / 13.0 + 19.0) * 0.15;\n"
    "  float along = smoothstep(1470.0, 1640.0, p.x) * (1.0 - smoothstep(3480.0, 3650.0, p.x));\n"
    "  float middle = 1006.0 + (noise(vec2(p.x / 120.0, 3.0)) - 0.5) * 22.0;\n"
    "  float width = mix(34.0, 62.0, noise(vec2(p.x / 95.0, 11.0))) * (p.y > middle ? 0.72 : 1.0);\n"
    "  float puff = along * 1.15 - abs(p.y - middle) / width + (n - 0.5) * 0.9;\n"
    "  float a = 0.95 * smoothstep(0.0, 0.50, puff) * along;\n"
    "  if (p.x > 1536.0 && p.x < 3584.0 && p.y < 1024.0) {\n"
    "    float light = dot(textureLod(uTex, vUv, 3.5).rgb, vec3(0.3, 0.6, 0.1));\n"
    "    float deep = 1.0 - smoothstep(0.10, 0.24, light);\n"
    "    float rise = smoothstep(700.0, 1010.0, p.y + (n - 0.5) * 260.0);\n"
    "    a = max(a, deep * rise * 0.75);\n"
    "  }\n"
    "  float lit = clamp(0.5 + (middle - p.y) / width * 0.45 + (n - 0.5) * 0.9, 0.0, 1.0);\n"
    "  vec3 c = mix(mix(vec3(0.62, 0.70, 0.76), vec3(0.93, 0.95, 0.95), lit),\n"
    "               mix(vec3(0.24, 0.20, 0.22), vec3(0.47, 0.40, 0.42), lit), uDark);\n"
    "  a *= uAlpha * window();\n"
    "  FragColor = vec4(c * a, a);\n"
    "}\n";

static void ReleasePicture(void) {
  if (g_gl.tex) glDeleteTextures(1, &g_gl.tex);
  g_gl.tex = 0;
}

void HdWorld_GlDestroy(void) {
  ReleasePicture();
  if (g_gl.prog) glDeleteProgram(g_gl.prog);
  if (g_gl.plan_prog) glDeleteProgram(g_gl.plan_prog);
  if (g_gl.mist_prog) glDeleteProgram(g_gl.mist_prog);
  if (g_gl.vao) glDeleteVertexArrays(1, &g_gl.vao);
  if (g_gl.plan_vao) glDeleteVertexArrays(1, &g_gl.plan_vao);
  if (g_gl.vbo) glDeleteBuffers(1, &g_gl.vbo);
  if (g_gl.ibo) glDeleteBuffers(1, &g_gl.ibo);
  if (g_gl.plan_vbo) glDeleteBuffers(1, &g_gl.plan_vbo);
  memset(&g_gl, 0, sizeof(g_gl));
}

void HdWorld_GlInit(void) {
  HdWorld_GlDestroy();
  if (!HdMenu_GlReady()) return;
  g_gl.prog = HdKit_GlLink(kTilesVs, kTilesFs);
  g_gl.plan_prog = HdKit_GlLink(kPlanVs, kPlanFs);
  g_gl.mist_prog = HdKit_GlLink(kPlanVs, kMistFs);
  if (!g_gl.prog || !g_gl.plan_prog || !g_gl.mist_prog) {
    HdWorld_GlDestroy();
    return;
  }
  g_gl.u_place = glGetUniformLocation(g_gl.prog, "uPlace");
  g_gl.u_atlas = glGetUniformLocation(g_gl.prog, "uAtlas");
  g_gl.u_cols = glGetUniformLocation(g_gl.prog, "uCols");
  g_gl.u_reach = glGetUniformLocation(g_gl.prog, "uReach");
  g_gl.u_alpha = glGetUniformLocation(g_gl.prog, "uAlpha");
  g_gl.u_area = glGetUniformLocation(g_gl.prog, "uArea");
  g_gl.u_round = glGetUniformLocation(g_gl.prog, "uRound");
  g_gl.u_plan_tex = glGetUniformLocation(g_gl.plan_prog, "uTex");
  g_gl.u_plan_alpha = glGetUniformLocation(g_gl.plan_prog, "uAlpha");
  g_gl.u_plan_area = glGetUniformLocation(g_gl.plan_prog, "uArea");
  g_gl.u_plan_round = glGetUniformLocation(g_gl.plan_prog, "uRound");
  g_gl.u_mist_tex = glGetUniformLocation(g_gl.mist_prog, "uTex");
  g_gl.u_mist_alpha = glGetUniformLocation(g_gl.mist_prog, "uAlpha");
  g_gl.u_mist_dark = glGetUniformLocation(g_gl.mist_prog, "uDark");
  g_gl.u_mist_area = glGetUniformLocation(g_gl.mist_prog, "uArea");
  g_gl.u_mist_round = glGetUniformLocation(g_gl.mist_prog, "uRound");
  glGenVertexArrays(1, &g_gl.vao);
  glGenBuffers(1, &g_gl.vbo);
  glGenBuffers(1, &g_gl.ibo);
  glGenVertexArrays(1, &g_gl.plan_vao);
  glGenBuffers(1, &g_gl.plan_vbo);
  glBindVertexArray(g_gl.plan_vao);
  glBindBuffer(GL_ARRAY_BUFFER, g_gl.plan_vbo);
  glBufferData(GL_ARRAY_BUFFER, 16 * sizeof(float), NULL, GL_DYNAMIC_DRAW);
  glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 0, (void *)0);
  glEnableVertexAttribArray(0);
  glBindVertexArray(0);
  g_gl.ready = true;
}

// Draws the tiles of the rows of blocks y0..y1.
static void DrawTiles(int y0, int y1) {
  y0 = y0 < 0 ? 0 : y0;
  y1 = y1 > kHdWorldBlocks - 1 ? kHdWorldBlocks - 1 : y1;
  if (y1 < y0) return;
  const int first = g_gl.row_start[y0], count = g_gl.row_start[y1 + 1] - first;
  if (count <= 0) return;
  glBindVertexArray(g_gl.vao);
  glDrawElements(GL_TRIANGLES, count * 6, GL_UNSIGNED_INT, (void *)((size_t)first * 6 * sizeof(uint32_t)));
}

// Puts the picture of the world together while the screen is dark.
static bool MakePicture(bool dark) {
  HdWorldGround *g = (HdWorldGround *)malloc(sizeof(HdWorldGround));
  uint32_t *cells = (uint32_t *)malloc(sizeof(uint32_t) * kHdWorldBlocks * kHdWorldBlocks);
  uint32_t (*tiles)[4][2] = (uint32_t (*)[4][2])malloc(sizeof(*tiles) * kHdWorldBlocks * kHdWorldBlocks);
  uint32_t (*order)[6] = (uint32_t (*)[6])malloc(sizeof(*order) * kHdWorldBlocks * kHdWorldBlocks);
  bool ok = g && cells && tiles && order;
  if (ok) {
    WorldMap_FillHdGround(dark, g);
    for (int i = 0; i < 8 && glGetError() != GL_NO_ERROR; i++) {}
    glActiveTexture(GL_TEXTURE0);
    glGenTextures(1, &g_gl.tex);
    glBindTexture(GL_TEXTURE_2D, g_gl.tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, kHdWorldPicture, kHdWorldPicture, 0, GL_RGBA, GL_UNSIGNED_BYTE, g->base);

    unsigned atlas = 0;
    int cols = 1, n = 0;
    const bool drawn = HdTile_WorldCells(dark, &g->words[0][0], cells) && HdTile_GlAtlas(&atlas, &cols);
    for (int by = 0; by < kHdWorldBlocks; by++) {
      g_gl.row_start[by] = n;
      for (int bx = 0; drawn && bx < kHdWorldBlocks; bx++) {
        const uint32_t c = cells[by * kHdWorldBlocks + bx];
        if (!c) continue;
        const int area = by / 32 * 8 + bx / 32;
        uint8_t back[3] = {g->back[area][0], g->back[area][1], g->back[area][2]};
        if (!back[0] && !back[1] && !back[2]) HdWorld_Sky(dark, by * 16, back);
        static const uint8_t kOrder[6] = {0, 1, 2, 2, 1, 3};
        for (uint32_t k = 0; k < 4; k++) {
          tiles[n][k][0] = (uint32_t)bx | (uint32_t)by << 8 | ((c >> 2) - 1) << 16 | (c & 3) << 30;
          tiles[n][k][1] = (uint32_t)back[0] | (uint32_t)back[1] << 8 | (uint32_t)back[2] << 16 | k << 24;
        }
        for (int k = 0; k < 6; k++) order[n][k] = (uint32_t)n * 4 + kOrder[k];
        n++;
      }
    }
    g_gl.row_start[kHdWorldBlocks] = n;
    if (n > 0) {
      GLuint fbo = 0;
      glGenFramebuffers(1, &fbo);
      glBindFramebuffer(GL_FRAMEBUFFER, fbo);
      glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_gl.tex, 0);
      glBindVertexArray(g_gl.vao);
      glBindBuffer(GL_ARRAY_BUFFER, g_gl.vbo);
      glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)((size_t)n * sizeof(*tiles)), tiles, GL_STATIC_DRAW);
      glVertexAttribIPointer(0, 2, GL_UNSIGNED_INT, 8, (void *)0);
      glEnableVertexAttribArray(0);
      glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, g_gl.ibo);
      glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)((size_t)n * sizeof(*order)), order, GL_STATIC_DRAW);
      if (glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE) {
        glDisable(GL_BLEND);
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_SCISSOR_TEST);
        glViewport(0, 0, kHdWorldPicture, kHdWorldPicture);
        glUseProgram(g_gl.prog);
        glBindTexture(GL_TEXTURE_2D, atlas);
        glUniform1i(g_gl.u_atlas, 0);
        glUniform1i(g_gl.u_cols, cols);
        glUniform4f(g_gl.u_place, -1.0f, -1.0f, 2.0f / kHdWorldBlocks, 2.0f / kHdWorldBlocks);
        glUniform1f(g_gl.u_reach, 64.0f * kHdWorldBlocks / kHdWorldPicture);
        glUniform1f(g_gl.u_alpha, 1.0f);
        glUniform1f(g_gl.u_round, -1.0f);
        DrawTiles(0, kHdWorldBlocks - 1);
      }
      glBindVertexArray(0);
      glBindFramebuffer(GL_FRAMEBUFFER, 0);
      glDeleteFramebuffers(1, &fbo);
      glBindTexture(GL_TEXTURE_2D, g_gl.tex);
    }
    glGenerateMipmap(GL_TEXTURE_2D);
    ok = glGetError() == GL_NO_ERROR;
    if (!ok) ReleasePicture();
  }
  free(order);
  free(tiles);
  free(cells);
  free(g);
  return ok;
}

static void DrawGround(const HdHudFrameState *f, const HdKitTarget *t, float alpha) {
  const HdWorldPlan p = HdWorld_Plan(&g_gl.view);
  const float x0 = HdKit_NdcX(f, p.x0), x1 = HdKit_NdcX(f, p.x1), y0 = HdKit_NdcY(f, p.y0), y1 = HdKit_NdcY(f, p.y1);
  const float w = (float)t->vp_w * 0.5f, h = (float)t->vp_h * 0.5f;
  const float half_x = (x1 - x0) * 0.5f * w, half_y = (y0 - y1) * 0.5f * h;
  const float mid_x = (float)t->vp_x + ((x0 + x1) * 0.5f + 1.0f) * w, mid_y = (float)t->vp_y + ((y0 + y1) * 0.5f + 1.0f) * h;
  const float radius = 4.0f * half_x * 2.0f / (p.x1 - p.x0);

  const float span = (p.x1 - p.x0) / p.scale, size = (float)kHdWorldSize;
  const float u0 = p.wx / size, v0 = p.wy / size, u1 = (p.wx + span) / size, v1 = (p.wy + span) / size;
  const float verts[16] = {x0, y0, u0, v0, x1, y0, u1, v0, x0, y1, u0, v1, x1, y1, u1, v1};
  glActiveTexture(GL_TEXTURE0);
  glUseProgram(g_gl.plan_prog);
  glBindTexture(GL_TEXTURE_2D, g_gl.tex);
  glUniform1i(g_gl.u_plan_tex, 0);
  glUniform1f(g_gl.u_plan_alpha, alpha);
  glUniform4f(g_gl.u_plan_area, mid_x, mid_y, half_x, half_y);
  glUniform1f(g_gl.u_plan_round, radius);
  glBindVertexArray(g_gl.plan_vao);
  glBindBuffer(GL_ARRAY_BUFFER, g_gl.plan_vbo);
  glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(verts), verts);
  glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

  // Up close the tiles have more to show than the picture holds.
  unsigned atlas;
  int cols;
  const float close = Clamp(g_gl.view.near * 2.0f, 0.0f, 1.0f);
  if (close > 0.0f && g_gl.row_start[kHdWorldBlocks] &&
      HdTile_ResidentGroup() == (g_gl.dark ? kHdTileGroup_Dark : kHdTileGroup_Light) && HdTile_GlAtlas(&atlas, &cols)) {
    const float block_x = 16.0f / span * (x1 - x0), block_y = 16.0f / span * (y1 - y0);
    glUseProgram(g_gl.prog);
    glBindTexture(GL_TEXTURE_2D, atlas);
    glUniform1i(g_gl.u_atlas, 0);
    glUniform1i(g_gl.u_cols, cols);
    glUniform4f(g_gl.u_place, x0 - p.wx / 16.0f * block_x, y0 - p.wy / 16.0f * block_y, block_x, block_y);
    glUniform1f(g_gl.u_reach, Clamp(64.0f / (block_x * w), 1.0f, 16.0f));
    glUniform1f(g_gl.u_alpha, alpha * close);
    glUniform4f(g_gl.u_area, mid_x, mid_y, half_x, half_y);
    glUniform1f(g_gl.u_round, radius);
    DrawTiles((int)(p.wy / 16.0f), (int)((p.wy + span) / 16.0f));
  }

  glUseProgram(g_gl.mist_prog);
  glBindTexture(GL_TEXTURE_2D, g_gl.tex);
  glUniform1i(g_gl.u_mist_tex, 0);
  glUniform1f(g_gl.u_mist_alpha, alpha);
  glUniform1f(g_gl.u_mist_dark, g_gl.dark ? 1.0f : 0.0f);
  glUniform4f(g_gl.u_mist_area, mid_x, mid_y, half_x, half_y);
  glUniform1f(g_gl.u_mist_round, radius);
  glBindVertexArray(g_gl.plan_vao);
  glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

bool HdWorld_GlRender(const HdHudFrameState *f, unsigned status_tex, unsigned items_tex, unsigned font_tex,
                      int screen_w, int screen_h, int vp_x, int vp_y, int vp_w, int vp_h) {
  static HdMenuList below, above;
  static const float kNight[4] = {0.008f, 0.014f, 0.045f, 0.60f}, kPlain[4] = {0.020f, 0.032f, 0.080f, 1.0f};
  if (!g_gl.ready || !font_tex) return false;
  if (!HdWorld_IsActive(f)) {
    ReleasePicture();
    g_gl.was_active = g_gl.picture = g_gl.failed = g_gl.view.open = false;
    g_world_known = false;
    return false;
  }
  if (f->ow_map_state > 0 && g_world_known && g_gl.tex && g_gl.dark != (g_world.dark != 0)) ReleasePicture();
  if (f->ow_map_state > 0 && g_world_known && !g_gl.tex && !g_gl.failed) {
    g_gl.dark = g_world.dark != 0;
    g_gl.failed = !MakePicture(g_gl.dark);
  }
  if (g_gl.failed) return false;
  float backdrop, panels, light;
  HdWorld_Fade(f, &backdrop, &panels, &light);
  if (panels > 0.0f && !g_gl.tex) return false;

  const HdKitTarget t = {status_tex, items_tex, font_tex, screen_w, screen_h, vp_x, vp_y, vp_w, vp_h};
  if (!g_gl.was_active) g_gl.picture = f->ow_map_state == 0 && HdKit_GlKeepPicture(&t);
  g_gl.was_active = true;

  HdKit_GlBegin(f, &t);
  const float far = 4.0f * (float)(f->snes_w + f->snes_h);
  below.num_shapes = below.num_icons = below.num_glyphs = 0;
  HdKit_Shape(&below, -far, -far, far, far, 0.0f, 0.0f, g_gl.picture ? kNight : kPlain, kNone, backdrop)->frost =
      g_gl.picture ? 1.0f : 0.0f;
  HdKit_GlDraw(f, &t, &below, light, g_gl.picture);
  if (panels > 0.0f) {
    if (f->tick != g_gl.tick) HdWorld_MoveView(&g_world, &g_gl.view);
    g_gl.tick = f->tick;
    HdWorld_Build(f, &g_world, &g_gl.view, &below, &above);
    HdKit_GlDraw(f, &t, &below, 1.0f, g_gl.picture);
    DrawGround(f, &t, panels);
    HdKit_GlDraw(f, &t, &above, 1.0f, g_gl.picture);
  }
  HdKit_GlEnd();
  return true;
}

#endif  // HD_HUD_NO_GL
