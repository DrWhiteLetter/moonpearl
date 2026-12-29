// The item menu in HD: translucent panels, German or English text, icons of the HUD.
//
// The game keeps running its own menu; this file only draws what it holds. First
// HdMenu_Build turns the state of a frame into a list of shapes, icons and letters
// (no OpenGL, tested on the host), then HdMenu_GlRender puts the list on the screen.

#include "hd_menu.h"

#include <math.h>
#include <string.h>

#include "hd_dialogue_font.h"
#include "hd_menu_kit.h"

// ---------------------------------------------------------------------------
// Text
// ---------------------------------------------------------------------------

// Rows of a font cell (128 high): top of the capitals and the base line.
static const float kCapTop = 40.0f, kBaseline = 95.0f;
static const float kLetterGap = 7.5f, kSpaceWidth = 24.0f;

static uint8_t g_ink[kHdDialogueAtlasCols * kHdDialogueAtlasRows];

void HdMenu_MeasureFont(const uint8_t *rgba, int w, int h) {
  memset(g_ink, 0, sizeof(g_ink));
  if (w != kHdDialogueAtlasCols * kHdDialogueAtlasCellW || h != kHdDialogueAtlasRows * kHdDialogueAtlasCellH)
    return;
  for (int cell = 0; cell < kHdDialogueAtlasCols * kHdDialogueAtlasRows; cell++) {
    const int cx = cell % kHdDialogueAtlasCols * kHdDialogueAtlasCellW;
    const int cy = cell / kHdDialogueAtlasCols * kHdDialogueAtlasCellH;
    int lo = kHdDialogueAtlasCellW, hi = -1;
    for (int y = 0; y < kHdDialogueAtlasCellH; y++) {
      const uint8_t *row = rgba + ((size_t)(cy + y) * (size_t)w + (size_t)cx) * 4;
      for (int x = 0; x < kHdDialogueAtlasCellW; x++) {
        if (row[x * 4 + 3] < 96) continue;
        if (x < lo) lo = x;
        if (x > hi) hi = x;
      }
    }
    // The letters stand in the middle of their cells.
    if (hi >= lo) g_ink[cell] = (uint8_t)(hi - lo + 1);
  }
}

int HdMenu_NextCell(const char **text) {
  const uint8_t *s = (const uint8_t *)*text;
  const uint8_t c = s[0];
  *text += 1;
  if (c >= 'A' && c <= 'Z') return c - 'A';
  if (c >= 'a' && c <= 'z') return c - 'a' + 26;
  if (c >= '0' && c <= '9') return c - '0' + 52;
  switch (c) {
    case ' ': return 89;
    case '-': return 64;
    case '.': return 65;
    case ',': return 66;
    case ':': return 97;
    case '\'': return 81;
    default: break;
  }
  if (c == 0xc3 && s[1]) {
    *text += 1;
    switch (s[1]) {
      case 0x84: return 108;  // Ae
      case 0x96: return 109;  // Oe
      case 0x9c: return 110;  // Ue
      case 0xa4: return 111;  // ae
      case 0xb6: return 90;   // oe
      case 0xbc: return 95;   // ue
      case 0x9f: return 96;   // sz
      default: break;
    }
  }
  return -1;
}

static float Advance(int cell) {
  if (cell == 89 || cell < 0) return kSpaceWidth;
  const float ink = g_ink[cell] ? (float)g_ink[cell] : 34.0f;
  return ink + kLetterGap;
}

static float WidthOf(const char *text, const char *end, float size) {
  float w = 0.0f;
  while (*text && text < end) {
    if (*text == '|') { text++; continue; }
    w += Advance(HdMenu_NextCell(&text));
  }
  return w > 0.0f ? (w - kLetterGap) * size / (float)kHdDialogueAtlasCellH : 0.0f;
}

float HdMenu_TextWidth(const char *text, float size) {
  return WidthOf(text, text + strlen(text), size);
}

static void With(float out[4], const float rgba[4], float alpha) {
  for (int i = 0; i < 3; i++) out[i] = rgba[i];
  out[3] = rgba[3] * alpha;
}

// `cy` is the middle of the capitals.
static void Span(HdMenuList *l, const char *text, const char *end, float x, float cy,
                 float size, HdKitAlign align, const float rgba[4], float alpha) {
  const float unit = size / (float)kHdDialogueAtlasCellH;
  const float w = WidthOf(text, end, size);
  if (align == kCenter) x -= w * 0.5f;
  if (align == kRight) x -= w;
  const float y0 = cy - (kCapTop + kBaseline) * 0.5f * unit;
  while (*text && text < end) {
    if (*text == '|') { text++; continue; }
    const int cell = HdMenu_NextCell(&text);
    const float step = Advance(cell);
    if (cell >= 0 && cell != 89) {
      if (l->num_glyphs >= kHdMenuMaxGlyphs) { l->overflow = true; return; }
      HdMenuGlyph *g = &l->glyphs[l->num_glyphs++];
      const float cx = x + (step - kLetterGap) * 0.5f * unit;
      g->x0 = cx - (float)kHdDialogueAtlasCellW * 0.5f * unit;
      g->x1 = cx + (float)kHdDialogueAtlasCellW * 0.5f * unit;
      g->y0 = y0;
      g->y1 = y0 + size;
      g->cell = cell;
      With(g->color, rgba, alpha);
    }
    x += step * unit;
  }
}

void HdKit_Text(HdMenuList *l, const char *text, float x, float cy, float size,
                 HdKitAlign align, const float rgba[4], float alpha) {
  Span(l, text, text + strlen(text), x, cy, size, align, rgba, alpha);
}

// One line, a little smaller if it has to be, or two lines around the '|'.
void HdKit_TextBox(HdMenuList *l, const char *text, float x, float cy, float width, float size,
                    HdKitAlign align, const float rgba[4], float alpha) {
  const char *end = text + strlen(text), *bar = strchr(text, '|');
  const float w = WidthOf(text, end, size);
  if (w <= width || !bar || w * 0.9f <= width) {
    HdKit_Text(l, text, x, cy, w <= width ? size : size * width / w, align, rgba, alpha);
    return;
  }
  const float a = WidthOf(text, bar, size), b = WidthOf(bar + 1, end, size), m = a > b ? a : b;
  if (m > width) size *= width / m;
  Span(l, text, bar, x, cy - size * 0.32f, size, align, rgba, alpha);
  Span(l, bar + 1, end, x, cy + size * 0.32f, size, align, rgba, alpha);
}

// ---------------------------------------------------------------------------
// Names (the German ones are those the game's own dialogue uses)
// ---------------------------------------------------------------------------

typedef struct { const char *de, *en; } Name;

static const char *Pick(Name n, bool german) { return german ? n.de : n.en; }

const char *HdMenu_BottleName(uint8_t content, bool german) {
  static const Name kNames[9] = {
    {"", ""},
    {"Pilz", "Mushroom"},
    {"Leere |Flasche", "Empty |Bottle"},
    {"Lebenselixier", "Life |Medicine"},
    {"Zauberelixier", "Magic |Medicine"},
    {"Superelixier", "Cure-All |Medicine"},
    {"Fee", "Fairy"},
    {"Biene", "Bee"},
    {"Goldene |Biene", "Good Bee"},
  };
  return Pick(kNames[content < 9 ? content : 0], german);
}

const char *HdMenu_ItemName(const HdHudFrameState *f, int item, bool german) {
  static const Name kNames[21] = {
    {"Noch leer", "Empty"},
    {"Bogen", "Bow"},
    {"Bumerang", "Boomerang"},
    {"Enterhaken", "Hookshot"},
    {"Bomben", "Bombs"},
    {"Pilz", "Mushroom"},
    {"Feuerstab", "Fire Rod"},
    {"Eisstab", "Ice Rod"},
    {"Feuer-|Medaillon", "Bombos"},
    {"Luft-|Medaillon", "Ether"},
    {"Erde-|Medaillon", "Quake"},
    {"Lampe", "Lamp"},
    {"Hammer", "Magic |Hammer"},
    {"Schaufel", "Shovel"},
    {"Schmetterlings|netz", "Bug-Catching |Net"},
    {"Buch Mudora", "Book of |Mudora"},
    {"Flasche", "Bottle"},
    {"Somaria-Stab", "Cane of |Somaria"},
    {"Byrna-Stab", "Cane of |Byrna"},
    {"Zauber|umhang", "Magic Cape"},
    {"Zauber|spiegel", "Magic |Mirror"},
  };
  static const Name kArrows = {"Pfeil und |Bogen", "Bow and |Arrows"};
  static const Name kSilver = {"Bogen mit |Silberpfeilen", "Bow and |Silver Arrows"};
  static const Name kRedBoomerang = {"Zauber-|Bumerang", "Magical |Boomerang"};
  static const Name kPowder = {"Zauberpulver", "Magic |Powder"};
  static const Name kFlute = {"Fl\xc3\xb6te", "Flute"};
  if (item < 0 || item > 20) item = 0;
  const uint8_t v = item ? f->items[item - 1] : 0;
  if (item == 1 && v == 2) return Pick(kArrows, german);
  if (item == 1 && v == 4) return Pick(kSilver, german);
  if (item == 2 && v >= 2) return Pick(kRedBoomerang, german);
  if (item == 5 && v >= 2) return Pick(kPowder, german);
  if (item == 13 && v >= 2) return Pick(kFlute, german);
  if (item == 16 && f->bottle_idx >= 1 && f->bottle_idx <= 4 && f->bottles[f->bottle_idx - 1])
    return HdMenu_BottleName(f->bottles[f->bottle_idx - 1], german);
  return Pick(kNames[item], german);
}

// ---------------------------------------------------------------------------
// State of the menu
// ---------------------------------------------------------------------------

int HdMenu_ItemSlot(const HdHudFrameState *f, int item) {
  if (item < 1 || item > 20) return -1;
  if (f->inv_order[0] == 0) return item - 1;
  for (int i = 0; i < 20; i++)
    if (f->inv_order[i] == item) return i;
  return -1;
}

float HdMenu_OpenAmount(const HdHudFrameState *f) {
  // The game moves its own menu 232 lines down, 8 in each frame.
  const float t = (float)-(int16_t)f->bg3_vofs / 232.0f;
  if (t <= 0.0f) return 0.0f;
  if (t >= 1.0f) return 1.0f;
  return 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);
}

void HdMenu_RightPanels(const HdHudFrameState *f, float *progress, float *bottles) {
  const float row = (float)f->bottle_row;
  float p = 0.0f, b = 0.0f;
  switch (f->ow_map_state) {
    // One fades out late and the other in early, so the place is never empty for long.
    case 8: p = 1.0f - row * row / 361.0f; break;
    case 9: b = 1.0f - row * row / 289.0f; break;
    case 10: b = 1.0f; break;
    case 11: if (row < 9.0f) b = 1.0f - row * row / 81.0f; else p = 1.0f - (19.0f - row) * (19.0f - row) / 100.0f; break;
    case 4: case 7: case 12: p = 1.0f; break;
    // The menu comes and goes with the list of bottles when a bottle is chosen.
    default: if (f->cur_item == 16) b = 1.0f; else p = 1.0f; break;
  }
  *progress = p < 0.0f ? 0.0f : p > 1.0f ? 1.0f : p;
  *bottles = b < 0.0f ? 0.0f : b > 1.0f ? 1.0f : b;
}

// ---------------------------------------------------------------------------
// Layout
// ---------------------------------------------------------------------------

static const float kLeft0 = 4.0f, kLeft1 = 162.0f, kRight0 = 166.0f, kRight1 = 252.0f;
static const float kTop = 4.0f, kLeftMid0 = 116.5f, kLeftMid1 = 120.5f;
static const float kRightMid0 = 58.0f, kRightMid1 = 62.0f;
static const float kCellW = 26.4f, kCellH = 21.4f, kCellGapX = 3.0f, kCellGapY = 2.6f;

static const float kEmptyFill[4] = {0.00f, 0.02f, 0.08f, 0.20f};
static const float kEmptyLine[4] = {0.70f, 0.80f, 1.00f, 0.09f};

HdMenuShape *HdKit_Shape(HdMenuList *l, float x0, float y0, float x1, float y1,
                          float radius, float border, const float fill[4], const float line[4],
                          float alpha) {
  static HdMenuShape spare;
  if (l->num_shapes >= kHdMenuMaxShapes) { l->overflow = true; return &spare; }
  HdMenuShape *s = &l->shapes[l->num_shapes++];
  memset(s, 0, sizeof(*s));
  s->x0 = x0; s->y0 = y0; s->x1 = x1; s->y1 = y1;
  s->radius = radius;
  s->border = border;
  memcpy(s->fill, fill, sizeof(s->fill));
  memcpy(s->line, line, sizeof(s->line));
  s->alpha = alpha;
  return s;
}

HdMenuIcon *HdKit_Icon(HdMenuList *l, float cx, float cy, float size, HdHudIconRef ref,
                        const float rgba[4], float alpha) {
  static HdMenuIcon spare;
  if (ref.atlas == kHdAtlas_None || ref.cell < 0) return &spare;
  if (l->num_icons >= kHdMenuMaxIcons) { l->overflow = true; return &spare; }
  HdMenuIcon *i = &l->icons[l->num_icons++];
  i->x0 = cx - size * 0.5f; i->x1 = cx + size * 0.5f;
  i->y0 = cy - size * 0.5f; i->y1 = cy + size * 0.5f;
  i->u0 = i->v0 = 0.0f;
  i->u1 = i->v1 = 1.0f;
  i->ref = ref;
  i->flat = 0.0f;
  With(i->color, rgba, alpha);
  return i;
}

// The shape of something that is still to be found.
void HdKit_Outline(HdMenuList *l, float cx, float cy, float size, HdHudIconRef ref, float alpha) {
  static const float kShade[4] = {0.62f, 0.70f, 0.90f, 0.20f};
  HdKit_Icon(l, cx, cy, size, ref, kShade, alpha)->flat = 1.0f;
}

void HdKit_Panel(HdMenuList *l, float x0, float y0, float x1, float y1, float alpha) {
  HdKit_Shape(l, x0, y0, x1, y1, 5.0f, 0.42f, kPanelFill, kPanelLine, alpha)->frost = 1.0f;
}

static void Title(HdMenuList *l, const char *text, float x0, float y0, float x1, float alpha) {
  (void)x1;
  HdKit_Text(l, text, x0 + kPad, y0 + 8.0f, 12.5f, kLeft, kGold, alpha);
}

static void Badge(HdMenuList *l, const char *letter, float cx, float cy, const float rgba[4], float alpha) {
  static const float kRim[4] = {1.0f, 1.0f, 1.0f, 0.55f};
  HdKit_Shape(l, cx - 4.6f, cy - 4.6f, cx + 4.6f, cy + 4.6f, 4.6f, 0.3f, rgba, kRim, alpha);
  HdKit_Text(l, letter, cx, cy, 11.0f, kCenter, kInk, alpha);
}

void HdKit_Slot(HdMenuList *l, float x0, float y0, float w, float h, bool filled, float alpha) {
  HdKit_Shape(l, x0, y0, x0 + w, y0 + h, 3.0f, 0.3f, filled ? kCellFill : kEmptyFill,
        filled ? kCellLine : kEmptyLine, alpha);
}

static void SlotIcon(HdMenuList *l, float x0, float y0, float w, float h, HdHudIconRef ref, float alpha) {
  HdKit_Slot(l, x0, y0, w, h, ref.cell >= 0, alpha);
  HdKit_Icon(l, x0 + w * 0.5f, y0 + h * 0.5f, 18.5f, ref, kWhite, alpha);
}

static HdHudIconRef Items(int cell) {
  HdHudIconRef r = {kHdAtlas_Items, cell};
  return r;
}

HdHudIconRef HdKit_Status(int cell) {
  HdHudIconRef r = {kHdAtlas_Status, cell};
  return r;
}

static const HdHudIconRef kNoIcon = {kHdAtlas_None, -1};

static void SlotPos(int slot, float *x, float *y) {
  *x = kLeft0 + kPad + (float)(slot % 5) * (kCellW + kCellGapX);
  *y = kTop + kHead + (float)(slot / 5) * (kCellH + kCellGapY);
}

static int ChosenItem(const HdHudFrameState *f) {
  return f->btn_index == 0 ? f->cur_item : f->btn_items[f->btn_index - 1];
}

void HdMenu_MoveCursor(const HdHudFrameState *f, HdMenuCursor *c) {
  const int slot = HdMenu_ItemSlot(f, ChosenItem(f));
  c->pulse = 0.5f + 0.5f * cosf((float)(f->tick % 60) * 6.2831853f / 60.0f);
  if (slot < 0) {
    c->visible = false;
    return;
  }
  float x, y;
  SlotPos(slot, &x, &y);
  if (!c->visible || HdMenu_OpenAmount(f) < 0.5f) {
    c->x = x;
    c->y = y;
  }
  c->visible = true;
  c->x += (x - c->x) * 0.42f;
  c->y += (y - c->y) * 0.42f;
  if (fabsf(x - c->x) < 0.05f) c->x = x;
  if (fabsf(y - c->y) < 0.05f) c->y = y;
}

void HdKit_Selection(HdMenuList *l, float x0, float y0, float w, float h, const float rgba[4],
                      float pulse, float alpha) {
  float fill[4], line[4];
  With(fill, rgba, 0.16f + 0.06f * pulse);
  With(line, rgba, 1.0f);
  HdMenuShape *s = HdKit_Shape(l, x0 - 0.6f, y0 - 0.6f, x0 + w + 0.6f, y0 + h + 0.6f, 3.6f, 0.9f, fill, line, alpha);
  s->glow = 2.2f + 1.3f * pulse;
}

static void Count(HdMenuList *l, int n, float x1, float y1, float alpha) {
  char text[4];
  int k = 0;
  if (n > 99) n = 99;
  if (n >= 10) text[k++] = (char)('0' + n / 10);
  text[k++] = (char)('0' + n % 10);
  text[k] = 0;
  HdKit_Text(l, text, x1 - 1.6f, y1 - 3.8f, 10.5f, kRight, n ? kInk : kSoft, alpha);
}

static void BuildItems(const HdHudFrameState *f, const HdMenuCursor *c, HdMenuList *l,
                       float dx, float a, const float accent[4], const char *letter, const float badge[4]) {
  HdKit_Panel(l, kLeft0 + dx, kTop, kLeft1 + dx, kLeftMid0, a);
  Title(l, f->german ? "Gegenst\xc3\xa4nde" : "Items", kLeft0 + dx, kTop, kLeft1 + dx, a);
  Badge(l, letter, kLeft1 + dx - kPad - 4.6f, kTop + 8.0f, badge, a);
  for (int i = 0; i < 20; i++) {
    float x, y;
    SlotPos(i, &x, &y);
    const int item = f->inv_order[i] ? f->inv_order[i] : i + 1;
    HdHudIconRef ref = kNoIcon;
    if (item <= 20) {
      const uint8_t bottle = f->bottle_idx >= 1 && f->bottle_idx <= 4 ? f->bottles[f->bottle_idx - 1] : 0;
      ref = HdHud_MapInventoryItem(item, f->items[item - 1], bottle);
    }
    const bool counted = ref.cell >= 0 && (item == 1 || item == 4);
    HdKit_Slot(l, x + dx, y, kCellW, kCellH, ref.cell >= 0, a);
    // The icon makes room for the number.
    HdKit_Icon(l, x + dx + kCellW * 0.5f - (counted ? 2.6f : 0.0f), y + kCellH * 0.5f, 18.5f, ref, kWhite, a);
    if (counted)
      Count(l, item == 1 ? f->arrows : f->bombs, x + dx + kCellW, y + kCellH, a);
  }
  if (c->visible) HdKit_Selection(l, c->x + dx, c->y, kCellW, kCellH, accent, c->pulse, a);
}

static void BuildAbilities(const HdHudFrameState *f, HdMenuList *l, float dx, float a) {
  static const Name kWords[6] = {
    {"Heben", "Lift"}, {"Lesen", "Read"}, {"Reden", "Talk"},
    {"Ziehen", "Pull"}, {"Rennen", "Run"}, {"Schwimmen", "Swim"},
  };
  static const uint8_t kBits[6] = {0x80, 0x40, 0x20, 0x08, 0x04, 0x02};
  static const float kRed[4] = {0.76f, 0.16f, 0.17f, 0.95f};
  static const float kChip[4] = {0.62f, 0.74f, 1.00f, 0.13f};
  const float y0 = kLeftMid1, x = kLeft0 + kPad + dx;
  HdKit_Panel(l, kLeft0 + dx, y0, kLeft1 + dx, (float)kHdMenuBottom, a);
  Title(l, f->german ? "F\xc3\xa4higkeiten" : "Abilities", kLeft0 + dx, y0, kLeft1 + dx, a);
  Badge(l, "A", kLeft1 + dx - kPad - 4.6f, y0 + 8.0f, kRed, a);

  const HdHudIconRef gear[4] = {
    f->boots ? Items(28) : kNoIcon,
    f->gloves ? Items(f->gloves >= 2 ? 27 : 26) : kNoIcon,
    f->flippers ? Items(29) : kNoIcon,
    f->moon_pearl ? Items(30) : kNoIcon,
  };
  const float inner = kLeft1 - kLeft0 - 2.0f * kPad;
  const float gw = (inner - 3.0f * kCellGapX) / 4.0f, cw = (inner - 2.0f * kCellGapX) / 3.0f;
  for (int i = 0; i < 4; i++)
    SlotIcon(l, x + (float)i * (gw + kCellGapX), y0 + kHead, gw, 21.0f, gear[i], a);

  int n = 0;
  for (int i = 0; i < 6; i++) {
    if (!(f->ability_flags & kBits[i]) && !(i == 0 && f->gloves)) continue;
    const float cx = x + (float)(n % 3) * (cw + kCellGapX);
    const float cy = y0 + 39.0f + (float)(n / 3) * 14.6f;
    const char *word = Pick(kWords[i], f->german);
    n++;
    HdKit_Shape(l, cx, cy, cx + cw, cy + 12.4f, 6.2f, 0.3f, kChip, kCellLine, a);
    if (i == 0) {
      const char level[2] = {(char)('1' + (f->gloves > 2 ? 2 : f->gloves)), 0};
      const float w = HdMenu_TextWidth(word, 11.5f), d = HdMenu_TextWidth(level, 11.5f), gap = 2.6f;
      const float left = cx + (cw - w - gap - d) * 0.5f;
      HdKit_Text(l, word, left, cy + 6.2f, 11.5f, kLeft, kInk, a);
      HdKit_Text(l, level, left + w + gap, cy + 6.2f, 11.5f, kLeft, kGold, a);
    } else {
      HdKit_TextBox(l, word, cx + cw * 0.5f, cy + 6.2f, cw - 5.0f, 11.5f, kCenter, kInk, a);
    }
  }
}

static void BuildChosen(const HdHudFrameState *f, HdMenuList *l, float dx, float a) {
  static const Name kUnset = {"Nicht belegt", "Not |assigned"};
  const int item = ChosenItem(f);
  const float cx = (kRight0 + kRight1) * 0.5f + dx;
  HdKit_Panel(l, kRight0 + dx, kTop, kRight1 + dx, kRightMid0, a);
  if (item < 1 || item > 20) {
    HdKit_TextBox(l, f->btn_index ? Pick(kUnset, f->german) : HdMenu_ItemName(f, 0, f->german),
            cx, (kTop + kRightMid0) * 0.5f, kRight1 - kRight0 - 12.0f, 13.5f, kCenter, kSoft, a);
    return;
  }
  const uint8_t bottle = f->bottle_idx >= 1 && f->bottle_idx <= 4 ? f->bottles[f->bottle_idx - 1] : 0;
  HdKit_Icon(l, cx, kTop + 18.0f, 27.0f, HdHud_MapInventoryItem(item, f->items[item - 1], bottle), kWhite, a);
  HdKit_TextBox(l, HdMenu_ItemName(f, item, f->german), cx, kTop + 43.0f, kRight1 - kRight0 - 10.0f, 13.5f, kCenter, kInk, a);
}

static void BuildProgress(const HdHudFrameState *f, HdMenuList *l, float dx, float a) {
  const float x0 = kRight0 + dx, x1 = kRight1 + dx, y0 = kRightMid1, cx = (x0 + x1) * 0.5f;
  HdKit_Panel(l, x0, y0, x1, kLeftMid0, a);
  if (f->progress_ind < 3) {
    // Courage first, then power and wisdom: the order in which the story asks for them.
    static const uint8_t kBit[3] = {4, 2, 1}, kCell[3] = {33, 32, 31};
    Title(l, f->german ? "Amulette" : "Pendants", x0, y0, x1, a);
    for (int i = 0; i < 3; i++) {
      const float px = cx + (float)(i - 1) * 25.0f, py = y0 + 33.5f;
      if (f->pendants & kBit[i]) HdKit_Icon(l, px, py, 23.0f, Items(kCell[i]), kWhite, a);
      else HdKit_Outline(l, px, py, 23.0f, Items(kCell[i]), a);
    }
  } else {
    static const float kPos[7][2] = {{-1.5f, 0}, {-0.5f, 0}, {0.5f, 0}, {1.5f, 0}, {-1, 1}, {0, 1}, {1, 1}};
    Title(l, f->german ? "Kristalle" : "Crystals", x0, y0, x1, a);
    for (int i = 0; i < 7; i++) {
      const float px = cx + kPos[i][0] * 18.0f, py = y0 + 24.5f + kPos[i][1] * 18.0f;
      if (f->crystals & (1 << i)) HdKit_Icon(l, px, py, 17.0f, HdKit_Status(47), kWhite, a);
      else HdKit_Outline(l, px, py, 17.0f, HdKit_Status(47), a);
    }
  }
}

static void BuildEquipment(const HdHudFrameState *f, HdMenuList *l, float dx, float a) {
  const float x0 = kRight0 + dx, x1 = kRight1 + dx, y0 = kLeftMid1, x = x0 + kPad;
  const float inner = kRight1 - kRight0 - 2.0f * kPad, w = (inner - 2.0f * kCellGapX) / 3.0f, h = 21.0f;
  HdKit_Panel(l, x0, y0, x1, (float)kHdMenuBottom, a);
  Title(l, f->german ? "Ausr\xc3\xbcstung" : "Equipment", x0, y0, x1, a);
  const HdHudIconRef gear[3] = {
    f->sword != 0xff ? HdHud_MapSword(f->sword) : kNoIcon, HdHud_MapShield(f->shield), HdHud_MapArmor(f->armor),
  };
  for (int i = 0; i < 3; i++)
    SlotIcon(l, x + (float)i * (w + kCellGapX), y0 + kHead, w, h, gear[i], a);
  const float y2 = y0 + kHead + h + 4.5f, h2 = 24.0f;
  if (f->in_palace) {
    const HdHudIconRef found[3] = {
      f->dungeon_map ? HdKit_Status(48) : kNoIcon, f->compass ? HdKit_Status(49) : kNoIcon,
      f->big_key ? HdKit_Status(f->palace_treasure ? 51 : 50) : kNoIcon,
    };
    for (int i = 0; i < 3; i++)
      SlotIcon(l, x + (float)i * (w + kCellGapX), y2, w, h2, found[i], a);
    return;
  }
  // A heart in four parts, and how many of them are found.
  static const uint8_t kPart[4][2] = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};
  static const Name kPieces = {"Herzteile", "Heart Pieces"};
  const float size = 22.0f, hx = x + 11.0f, hy = y2 + h2 * 0.5f;
  HdKit_Icon(l, hx, hy, size, HdKit_Status(2), kWhite, a);
  for (int i = 0; i < (f->heart_pieces & 3); i++) {
    HdMenuIcon *p = HdKit_Icon(l, hx, hy, size, HdKit_Status(0), kWhite, a);
    p->u0 = (float)kPart[i][0] * 0.5f; p->u1 = p->u0 + 0.5f;
    p->v0 = (float)kPart[i][1] * 0.5f; p->v1 = p->v0 + 0.5f;
    p->x0 = hx - size * 0.5f + p->u0 * size; p->x1 = p->x0 + size * 0.5f;
    p->y0 = hy - size * 0.5f + p->v0 * size; p->y1 = p->y0 + size * 0.5f;
  }
  char count[] = "0 von 4";
  if (!f->german) memcpy(count, "0 of 4", 7);
  count[0] = (char)('0' + (f->heart_pieces & 3));
  const float tw = x1 - kPad - (x + 24.0f);
  const char *label = Pick(kPieces, f->german);
  const float lw = HdMenu_TextWidth(label, 11.5f);
  HdKit_Text(l, label, x + 24.0f, hy - 4.2f, lw > tw ? 11.5f * tw / lw : 11.5f, kLeft, kInk, a);
  HdKit_Text(l, count, x + 24.0f, hy + 4.6f, 11.0f, kLeft, kSoft, a);
}

static void BuildBottles(const HdHudFrameState *f, const HdMenuCursor *c, HdMenuList *l, float dx, float a) {
  const float x0 = kRight0 + dx, x1 = kRight1 + dx, y0 = kRightMid1;
  HdKit_Panel(l, x0, y0, x1, (float)kHdMenuBottom, a);
  Title(l, f->german ? "Flaschen" : "Bottles", x0, y0, x1, a);
  const float h = 25.4f, w = x1 - x0 - 2.0f * kPad;
  for (int i = 0; i < 4; i++) {
    const float x = x0 + kPad, y = y0 + kHead + (float)i * (h + 2.6f);
    const HdHudIconRef ref = HdHud_MapInventoryItem(16, 1, f->bottles[i]);
    const bool chosen = i + 1 == f->bottle_idx && ref.cell >= 0;
    HdKit_Slot(l, x, y, w, h, ref.cell >= 0, a);
    if (ref.cell < 0) continue;
    if (chosen) HdKit_Selection(l, x, y, w, h, kGold, c->pulse, a);
    HdKit_Icon(l, x + 12.0f, y + h * 0.5f, 19.0f, ref, kWhite, a);
    HdKit_TextBox(l, HdMenu_BottleName(f->bottles[i], f->german), x + 24.0f, y + h * 0.5f,
            w - 27.0f, 11.5f, kLeft, chosen ? kInk : kSoft, a);
  }
}

void HdMenu_Build(const HdHudFrameState *f, const HdMenuCursor *c, HdMenuList *l) {
  static const float kLetters[4][4] = {
    {0.12f, 0.55f, 0.27f, 0.95f}, {0.17f, 0.36f, 0.78f, 0.95f},
    {0.38f, 0.40f, 0.48f, 0.95f}, {0.38f, 0.40f, 0.48f, 0.95f},
  };
  static const float kFrames[4][4] = {
    {1.00f, 0.82f, 0.36f, 1.0f}, {0.45f, 0.72f, 1.00f, 1.0f},
    {0.86f, 0.88f, 0.94f, 1.0f}, {0.86f, 0.88f, 0.94f, 1.0f},
  };
  static const char *const kButton[4] = {"Y", "X", "L", "R"};
  static const float kDark[4] = {0.0f, 0.01f, 0.04f, 0.42f};
  l->num_shapes = l->num_icons = l->num_glyphs = 0;
  l->overflow = false;
  const float open = HdMenu_OpenAmount(f);
  if (open <= 0.0f) return;
  const int btn = f->btn_index & 3;
  // Far beyond the picture: on an upright screen the menu is much smaller than it.
  const float far = 4.0f * (float)(f->snes_w + f->snes_h), slide = (1.0f - open) * 16.0f;
  HdKit_Shape(l, -far, -far, far, far, 0.0f, 0.0f, kDark, kNone, open);

  float progress, bottles;
  HdMenu_RightPanels(f, &progress, &bottles);
  BuildItems(f, c, l, -slide, open, kFrames[btn], kButton[btn], kLetters[btn]);
  BuildAbilities(f, l, -slide, open);
  BuildChosen(f, l, slide, open);
  if (progress > 0.0f) {
    const float dx = slide + (1.0f - progress) * 8.0f;
    BuildProgress(f, l, dx, open * progress);
    BuildEquipment(f, l, dx, open * progress);
  }
  if (bottles > 0.0f) BuildBottles(f, c, l, slide + (1.0f - bottles) * 8.0f, open * bottles);
}

HdMenuFit HdMenu_Fit(int snes_w, int snes_h, int screen_w, int screen_h,
                     int vp_x, int vp_y, int vp_w, int vp_h) {
  const float px = (float)snes_w / (float)vp_w, py = (float)snes_h / (float)vp_h;
  const float left = fmaxf(0.0f, (float)-vp_x * px);
  const float right = fminf((float)snes_w, (float)(screen_w - vp_x) * px);
  const float top = fmaxf(0.0f, (float)(vp_y + vp_h - screen_h) * py);
  const float bottom = fminf((float)snes_h, (float)(vp_y + vp_h) * py);
  HdMenuFit fit;
  fit.scale = fminf(1.0f, fminf((right - left) / 256.0f, (bottom - top) / 224.0f));
  if (!(fit.scale > 0.0f)) fit.scale = 1.0f;
  // In the middle of what is left, also of a taller or wider picture.
  fit.x = (left + right - 256.0f * fit.scale) * 0.5f;
  fit.y = (top + bottom - 224.0f * fit.scale) * 0.5f;
  return fit;
}

// ---------------------------------------------------------------------------
// OpenGL ES 3.0
// ---------------------------------------------------------------------------

#ifndef HD_HUD_NO_GL

#include <stdio.h>
#include "third_party/gl_core/gl_core_3_1.h"
#ifdef __ANDROID__
#include <android/log.h>
#define HD_MENU_LOGW(...) __android_log_print(ANDROID_LOG_WARN, "moonpearl", __VA_ARGS__)
#else
#define HD_MENU_LOGW(...) fprintf(stderr, __VA_ARGS__)
#endif

enum { kShapeFloats = 19, kSpriteFloats = 9 };

static struct {
  bool ready;
  GLuint shape_prog, sprite_prog, shape_vao, shape_vbo, sprite_vao, sprite_vbo;
  GLint u_shape_back, u_shape_view, u_shape_brightness, u_shape_lod;
  GLint u_sprite_tex, u_sprite_brightness, u_sprite_shadow;
  GLuint back_tex;   // the game picture behind the panels
  int back_w, back_h;
  bool back_failed;
} g_menu;

static const char kShapeVs[] =
    "#version 300 es\n"
    "layout(location = 0) in vec2 aPos;\n"
    "layout(location = 1) in vec2 aLocal;\n"
    "layout(location = 2) in vec2 aHalf;\n"
    "layout(location = 3) in vec4 aParam;\n"  // radius, border, frost, glow
    "layout(location = 4) in vec4 aFill;\n"
    "layout(location = 5) in vec4 aLine;\n"
    "layout(location = 6) in float aAlpha;\n"
    "out vec2 vLocal;\n"
    "flat out vec2 vHalf;\n"
    "flat out vec4 vParam;\n"
    "flat out vec4 vFill;\n"
    "flat out vec4 vLine;\n"
    "flat out float vAlpha;\n"
    "void main() {\n"
    "  gl_Position = vec4(aPos, 0.0, 1.0);\n"
    "  vLocal = aLocal; vHalf = aHalf; vParam = aParam; vFill = aFill; vLine = aLine; vAlpha = aAlpha;\n"
    "}\n";

static const char kShapeFs[] =
    "#version 300 es\n"
    "precision highp float;\n"
    "in vec2 vLocal;\n"
    "flat in vec2 vHalf;\n"
    "flat in vec4 vParam;\n"
    "flat in vec4 vFill;\n"
    "flat in vec4 vLine;\n"
    "flat in float vAlpha;\n"
    "uniform sampler2D uBack;\n"
    "uniform vec4 uView;\n"
    "uniform float uLod;\n"         // below 0: no picture of the game
    "uniform float uBrightness;\n"
    "out vec4 FragColor;\n"
    "float box(vec2 p, float r) {\n"
    "  vec2 q = abs(p) - vHalf + vec2(r);\n"
    "  return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - r;\n"
    "}\n"
    "vec3 behind() {\n"
    "  vec2 uv = (gl_FragCoord.xy - uView.xy) / uView.zw;\n"
    "  vec2 d = exp2(uLod) * 1.1 / uView.zw;\n"
    "  vec3 c = textureLod(uBack, uv, uLod).rgb * 4.0;\n"
    "  c += (textureLod(uBack, uv + vec2(d.x, 0.0), uLod).rgb + textureLod(uBack, uv - vec2(d.x, 0.0), uLod).rgb +\n"
    "        textureLod(uBack, uv + vec2(0.0, d.y), uLod).rgb + textureLod(uBack, uv - vec2(0.0, d.y), uLod).rgb) * 2.0;\n"
    "  c += textureLod(uBack, uv + d, uLod).rgb + textureLod(uBack, uv - d, uLod).rgb +\n"
    "       textureLod(uBack, uv + vec2(d.x, -d.y), uLod).rgb + textureLod(uBack, uv + vec2(-d.x, d.y), uLod).rgb;\n"
    "  return c / 16.0 * vec3(0.74, 0.88, 1.12);\n"
    "}\n"
    "void main() {\n"
    "  float d = box(vLocal, vParam.x);\n"
    "  float mask = 1.0 - smoothstep(-0.75, 0.75, d);\n"
    "  float inner = vParam.y > 0.0 ? 1.0 - smoothstep(-0.75, 0.75, d + vParam.y) : 1.0;\n"
    "  vec4 fill = vec4(vFill.rgb * uBrightness * vFill.a, vFill.a);\n"
    "  vec4 around = vec4(0.0);\n"
    "  if (vParam.z > 0.0) {\n"
    // A lighter upper edge gives the pane some thickness.
    "    float light = 0.05 * (1.0 - smoothstep(0.0, vHalf.y * 0.9, vLocal.y + vHalf.y));\n"
    "    if (uLod >= 0.0) fill = vec4(mix(behind(), vFill.rgb * uBrightness, vFill.a) + light * uBrightness, 1.0);\n"
    "    else fill = vec4((vFill.rgb + light) * uBrightness * 0.84, 0.84);\n"
    "    float s = box(vLocal - vec2(0.0, vParam.x * 0.25), vParam.x);\n"
    "    around.a = 0.34 * (1.0 - smoothstep(-vParam.x * 0.4, vParam.x * 0.9, s));\n"
    "  }\n"
    "  if (vParam.w > 0.0) {\n"
    "    float g = exp(-max(d, 0.0) * 2.2 / vParam.w) * 0.55 * smoothstep(vParam.w * 1.8, 0.0, d);\n"
    "    around = vec4(vLine.rgb * g * uBrightness, g * 0.6);\n"
    "  }\n"
    "  vec4 edge = vec4(vLine.rgb * vLine.a * uBrightness, vLine.a) + fill * (1.0 - vLine.a);\n"
    "  FragColor = (mix(edge, fill, inner) * mask + around * (1.0 - mask)) * vAlpha;\n"
    "}\n";

static const char kSpriteVs[] =
    "#version 300 es\n"
    "layout(location = 0) in vec2 aPos;\n"
    "layout(location = 1) in vec2 aUv;\n"
    "layout(location = 2) in vec4 aColor;\n"
    "layout(location = 3) in float aFlat;\n"
    "out vec2 vUv;\n"
    "out vec4 vColor;\n"
    "out float vFlat;\n"
    "void main() {\n"
    "  gl_Position = vec4(aPos, 0.0, 1.0);\n"
    "  vUv = aUv; vColor = aColor; vFlat = aFlat;\n"
    "}\n";

static const char kSpriteFs[] =
    "#version 300 es\n"
    "precision highp float;\n"
    "in vec2 vUv;\n"
    "in vec4 vColor;\n"
    "in float vFlat;\n"
    "uniform sampler2D uTex;\n"
    "uniform float uBrightness;\n"
    "uniform vec2 uShadow;\n"  // offset of the shadow of the letters, 0 for icons
    "out vec4 FragColor;\n"
    "void main() {\n"
    "  vec4 t = texture(uTex, vUv);\n"
    "  float under = uShadow.y > 0.0 ? texture(uTex, vUv - uShadow).a * 0.75 * (1.0 - t.a) : 0.0;\n"
    "  vec3 rgb = mix(t.rgb, vec3(1.0), vFlat) * vColor.rgb * uBrightness;\n"
    "  FragColor = vec4(rgb * t.a, t.a + under) * vColor.a;\n"
    "}\n";

static GLuint Compile(GLenum type, const char *src) {
  GLuint s = glCreateShader(type);
  GLint ok = 0;
  glShaderSource(s, 1, &src, NULL);
  glCompileShader(s);
  glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
  if (!ok) {
    char log[512];
    glGetShaderInfoLog(s, sizeof(log), NULL, log);
    HD_MENU_LOGW("HD menu shader: %s", log);
    glDeleteShader(s);
    return 0;
  }
  return s;
}

GLuint HdKit_GlLink(const char *vs_src, const char *fs_src) {
  GLuint vs = Compile(GL_VERTEX_SHADER, vs_src), fs = Compile(GL_FRAGMENT_SHADER, fs_src), prog = 0;
  GLint ok = 0;
  if (vs && fs) {
    prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
  }
  if (vs) glDeleteShader(vs);
  if (fs) glDeleteShader(fs);
  if (prog && !ok) {
    HD_MENU_LOGW("HD menu program does not link");
    glDeleteProgram(prog);
    prog = 0;
  }
  return prog;
}

static void Attributes(GLuint *vao, GLuint *vbo, const int *sizes, int count, int floats, int quads) {
  glGenVertexArrays(1, vao);
  glGenBuffers(1, vbo);
  glBindVertexArray(*vao);
  glBindBuffer(GL_ARRAY_BUFFER, *vbo);
  glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)((size_t)(quads * 6 * floats) * sizeof(float)), NULL, GL_DYNAMIC_DRAW);
  size_t at = 0;
  for (int i = 0; i < count; i++) {
    glVertexAttribPointer((GLuint)i, sizes[i], GL_FLOAT, GL_FALSE, floats * (int)sizeof(float), (void *)(at * sizeof(float)));
    glEnableVertexAttribArray((GLuint)i);
    at += (size_t)sizes[i];
  }
  glBindVertexArray(0);
}

bool HdMenu_GlInit(void) {
  static const int kShapeSizes[7] = {2, 2, 2, 4, 4, 4, 1}, kSpriteSizes[4] = {2, 2, 4, 1};
  HdMenu_GlDestroy();
  g_menu.shape_prog = HdKit_GlLink(kShapeVs, kShapeFs);
  g_menu.sprite_prog = HdKit_GlLink(kSpriteVs, kSpriteFs);
  if (!g_menu.shape_prog || !g_menu.sprite_prog) {
    HdMenu_GlDestroy();
    return false;
  }
  g_menu.u_shape_back = glGetUniformLocation(g_menu.shape_prog, "uBack");
  g_menu.u_shape_view = glGetUniformLocation(g_menu.shape_prog, "uView");
  g_menu.u_shape_lod = glGetUniformLocation(g_menu.shape_prog, "uLod");
  g_menu.u_shape_brightness = glGetUniformLocation(g_menu.shape_prog, "uBrightness");
  g_menu.u_sprite_tex = glGetUniformLocation(g_menu.sprite_prog, "uTex");
  g_menu.u_sprite_brightness = glGetUniformLocation(g_menu.sprite_prog, "uBrightness");
  g_menu.u_sprite_shadow = glGetUniformLocation(g_menu.sprite_prog, "uShadow");
  Attributes(&g_menu.shape_vao, &g_menu.shape_vbo, kShapeSizes, 7, kShapeFloats, kHdMenuMaxShapes);
  Attributes(&g_menu.sprite_vao, &g_menu.sprite_vbo, kSpriteSizes, 4, kSpriteFloats, kHdMenuMaxGlyphs);
  g_menu.ready = true;
  return true;
}

void HdMenu_GlDestroy(void) {
  if (g_menu.shape_prog) glDeleteProgram(g_menu.shape_prog);
  if (g_menu.sprite_prog) glDeleteProgram(g_menu.sprite_prog);
  if (g_menu.shape_vao) glDeleteVertexArrays(1, &g_menu.shape_vao);
  if (g_menu.shape_vbo) glDeleteBuffers(1, &g_menu.shape_vbo);
  if (g_menu.sprite_vao) glDeleteVertexArrays(1, &g_menu.sprite_vao);
  if (g_menu.sprite_vbo) glDeleteBuffers(1, &g_menu.sprite_vbo);
  if (g_menu.back_tex) glDeleteTextures(1, &g_menu.back_tex);
  memset(&g_menu, 0, sizeof(g_menu));
}

bool HdMenu_GlReady(void) { return g_menu.ready; }

// Keeps the picture of the game, with smaller copies that serve as its blur.
static bool KeepBackground(int x, int y, int w, int h) {
  if (g_menu.back_failed) return false;
  glActiveTexture(GL_TEXTURE0);
  if (!g_menu.back_tex || g_menu.back_w != w || g_menu.back_h != h) {
    if (!g_menu.back_tex) glGenTextures(1, &g_menu.back_tex);
    g_menu.back_w = w;
    g_menu.back_h = h;
    glBindTexture(GL_TEXTURE_2D, g_menu.back_tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    while (glGetError() != GL_NO_ERROR) {}
    glCopyTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, x, y, w, h, 0);
    glGenerateMipmap(GL_TEXTURE_2D);
    if (glGetError() != GL_NO_ERROR) {
      HD_MENU_LOGW("HD menu: no copy of the picture, plain panels");
      g_menu.back_failed = true;
      return false;
    }
    return true;
  }
  glBindTexture(GL_TEXTURE_2D, g_menu.back_tex);
  glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, x, y, w, h);
  glGenerateMipmap(GL_TEXTURE_2D);
  return true;
}

static const uint8_t kCorner[6][2] = {{0, 0}, {0, 1}, {1, 0}, {1, 0}, {0, 1}, {1, 1}};

static HdMenuFit g_fit;

float HdKit_NdcX(const HdHudFrameState *f, float x) {
  return (g_fit.x + g_fit.scale * x) / (float)f->snes_w * 2.0f - 1.0f;
}

float HdKit_NdcY(const HdHudFrameState *f, float y) {
  return 1.0f - (g_fit.y + g_fit.scale * y) / (float)f->snes_h * 2.0f;
}

static float g_verts[kHdMenuMaxGlyphs * 6 * kSpriteFloats];
_Static_assert(kHdMenuMaxShapes * kShapeFloats <= kHdMenuMaxGlyphs * kSpriteFloats, "vertex buffer");

static void Sprite(float **v, const HdHudFrameState *f, float x0, float y0, float x1, float y1,
                   float u0, float v0, float u1, float v1, const float rgba[4], float flat) {
  for (int k = 0; k < 6; k++, *v += kSpriteFloats) {
    const int right = kCorner[k][0], low = kCorner[k][1];
    const float vert[kSpriteFloats] = {
      HdKit_NdcX(f, right ? x1 : x0), HdKit_NdcY(f, low ? y1 : y0), right ? u1 : u0, low ? v1 : v0,
      rgba[0], rgba[1], rgba[2], rgba[3], flat,
    };
    memcpy(*v, vert, sizeof(vert));
  }
}

static void DrawSprites(const float *end, unsigned tex) {
  const int floats = (int)(end - g_verts);
  if (floats <= 0) return;
  glBindTexture(GL_TEXTURE_2D, tex);
  glBufferSubData(GL_ARRAY_BUFFER, 0, (GLsizeiptr)((size_t)floats * sizeof(float)), g_verts);
  glDrawArrays(GL_TRIANGLES, 0, floats / kSpriteFloats);
}

static void DrawIcons(const HdHudFrameState *f, const HdMenuList *l, HdHudAtlasKind atlas, int cols, unsigned tex) {
  float *v = g_verts;
  const float cell = 1.0f / (float)cols, half = 0.5f / (float)(cols * 64);
  for (int i = 0; i < l->num_icons; i++) {
    const HdMenuIcon *n = &l->icons[i];
    if (n->ref.atlas != atlas) continue;
    const float u = (float)(n->ref.cell % cols), w = (float)(n->ref.cell / cols);
    Sprite(&v, f, n->x0, n->y0, n->x1, n->y1, (u + n->u0) * cell + half, (w + n->v0) * cell + half,
           (u + n->u1) * cell - half, (w + n->v1) * cell - half, n->color, n->flat);
  }
  DrawSprites(v, tex);
}

// The part of the picture that is on the screen. Pixels outside of it cannot be read.
typedef struct SeenPart { int x, y, w, h; } SeenPart;

static SeenPart Seen(const HdKitTarget *t) {
  SeenPart s = {t->vp_x > 0 ? t->vp_x : 0, t->vp_y > 0 ? t->vp_y : 0, 0, 0};
  s.w = (t->vp_x + t->vp_w < t->screen_w ? t->vp_x + t->vp_w : t->screen_w) - s.x;
  s.h = (t->vp_y + t->vp_h < t->screen_h ? t->vp_y + t->vp_h : t->screen_h) - s.y;
  return s;
}

bool HdKit_GlKeepPicture(const HdKitTarget *t) {
  const SeenPart s = Seen(t);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  return s.w > 0 && s.h > 0 && KeepBackground(s.x, s.y, s.w, s.h);
}

void HdKit_GlBegin(const HdHudFrameState *f, const HdKitTarget *t) {
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  glViewport(t->vp_x, t->vp_y, t->vp_w, t->vp_h);
  glDisable(GL_DEPTH_TEST);
  glDisable(GL_SCISSOR_TEST);
  glEnable(GL_BLEND);
  glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
  g_fit = HdMenu_Fit(f->snes_w, f->snes_h, t->screen_w, t->screen_h, t->vp_x, t->vp_y, t->vp_w, t->vp_h);
}

void HdKit_GlEnd(void) {
  glBindVertexArray(0);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glDisable(GL_BLEND);
}

void HdKit_GlDraw(const HdHudFrameState *f, const HdKitTarget *t, const HdMenuList *l,
                  float brightness, bool picture) {
  const SeenPart seen = Seen(t);
  const float scale = g_fit.scale * (float)t->vp_h / (float)f->snes_h;
  const float scale_x = g_fit.scale * (float)t->vp_w / (float)f->snes_w;
  float *v = g_verts;
  for (int i = 0; i < l->num_shapes; i++) {
    const HdMenuShape *s = &l->shapes[i];
    const float pad = s->frost > 0.0f ? s->radius * 1.3f : s->glow > 0.0f ? s->glow * 1.9f : 0.3f;
    const float hx = (s->x1 - s->x0) * 0.5f, hy = (s->y1 - s->y0) * 0.5f;
    for (int k = 0; k < 6; k++, v += kShapeFloats) {
      const float sx = kCorner[k][0] ? 1.0f : -1.0f, sy = kCorner[k][1] ? 1.0f : -1.0f;
      const float lx = sx * (hx + pad), ly = sy * (hy + pad);
      const float border = s->border > 0.0f ? fmaxf(1.4f, s->border * scale) : 0.0f;
      const float vert[kShapeFloats] = {
        HdKit_NdcX(f, s->x0 + hx + lx), HdKit_NdcY(f, s->y0 + hy + ly), lx * scale_x, ly * scale, hx * scale_x, hy * scale,
        s->radius * scale, border, s->frost, s->glow * scale,
        s->fill[0], s->fill[1], s->fill[2], s->fill[3], s->line[0], s->line[1], s->line[2], s->line[3], s->alpha,
      };
      memcpy(v, vert, sizeof(vert));
    }
  }
  glUseProgram(g_menu.shape_prog);
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, picture ? g_menu.back_tex : t->font_tex);
  glUniform1i(g_menu.u_shape_back, 0);
  glUniform4f(g_menu.u_shape_view, (float)seen.x, (float)seen.y, (float)seen.w, (float)seen.h);
  glUniform1f(g_menu.u_shape_lod, picture ? log2f(fmaxf(scale * 2.2f, 1.0f)) : -1.0f);
  glUniform1f(g_menu.u_shape_brightness, brightness);
  glBindVertexArray(g_menu.shape_vao);
  glBindBuffer(GL_ARRAY_BUFFER, g_menu.shape_vbo);
  glBufferSubData(GL_ARRAY_BUFFER, 0, (GLsizeiptr)((char *)v - (char *)g_verts), g_verts);
  glDrawArrays(GL_TRIANGLES, 0, l->num_shapes * 6);

  glUseProgram(g_menu.sprite_prog);
  glUniform1i(g_menu.u_sprite_tex, 0);
  glUniform1f(g_menu.u_sprite_brightness, brightness);
  glUniform2f(g_menu.u_sprite_shadow, 0.0f, 0.0f);
  glBindVertexArray(g_menu.sprite_vao);
  glBindBuffer(GL_ARRAY_BUFFER, g_menu.sprite_vbo);
  DrawIcons(f, l, kHdAtlas_Status, kHdStatusAtlasCols, t->status_tex);
  DrawIcons(f, l, kHdAtlas_Items, kHdItemsAtlasCols, t->items_tex);

  v = g_verts;
  const float cw = 1.0f / (float)kHdDialogueAtlasCols, ch = 1.0f / (float)kHdDialogueAtlasRows;
  for (int i = 0; i < l->num_glyphs; i++) {
    const HdMenuGlyph *g = &l->glyphs[i];
    const float u = (float)(g->cell % kHdDialogueAtlasCols) * cw, w = (float)(g->cell / kHdDialogueAtlasCols) * ch;
    Sprite(&v, f, g->x0, g->y0, g->x1, g->y1, u, w, u + cw, w + ch, g->color, 1.0f);
  }
  // The dialogue draws the same letters larger, without the smaller copies.
  glBindTexture(GL_TEXTURE_2D, t->font_tex);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glUniform2f(g_menu.u_sprite_shadow, 0.0f, 5.0f / 1024.0f);
  DrawSprites(v, t->font_tex);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

}

void HdMenu_GlRender(const HdHudFrameState *f, float brightness,
                     unsigned status_tex, unsigned items_tex, unsigned font_tex,
                     int screen_w, int screen_h, int vp_x, int vp_y, int vp_w, int vp_h) {
  static HdMenuList list;
  static HdMenuCursor cursor;
  static uint32_t last_tick;
  if (!g_menu.ready) return;
  // One step of the cursor for each frame of the game, however often it is drawn.
  if (f->tick != last_tick) {
    if (f->tick != last_tick + 1) cursor.visible = false;
    HdMenu_MoveCursor(f, &cursor);
    last_tick = f->tick;
  }
  HdMenu_Build(f, &cursor, &list);
  if (list.num_shapes == 0) return;

  const HdKitTarget t = {status_tex, items_tex, font_tex, screen_w, screen_h, vp_x, vp_y, vp_w, vp_h};
  const bool picture = HdKit_GlKeepPicture(&t);
  HdKit_GlBegin(f, &t);
  HdKit_GlDraw(f, &t, &list, brightness, picture);
  HdKit_GlEnd();
}

#endif  // HD_HUD_NO_GL
