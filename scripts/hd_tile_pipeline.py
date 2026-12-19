#!/usr/bin/env python3
"""
Automated Context-Aware HD Tile & Sprite Pipeline for Moon Pearl.

Workflow:
  1. `prepare`: Builds coherent, grid-aligned context sheets from `build/hd-assets-export/4x/`
     (padded HUD items, cohesive 8x8 Overworld grass/path/bush island, cohesive 6x4 Indoor room corner).
  2. (External / Nano Banana): Transforms each context sheet into hand-painted HD 2D art.
  3. `pack`: Resizes/aligns HD outputs back to exact 4x grid, removes white background on HUD items
     via border flood-fill (preserving interior whites), slices individual 64x64 tiles, applies
     seamless wrap blending on repeating base tiles, validates raster/alpha/3x3-seam quality,
     writes `manifest.json`, and builds side-by-side re-assembled test scenes proving tiles connect cleanly.
"""

import argparse
import json
import math
import os
from pathlib import Path
import struct
import zlib

ROOT = Path(__file__).resolve().parents[1]
EXPORT_4X = ROOT / "build/hd-assets-export/4x"
DEFAULT_WORK = ROOT / "build/hd-tile-pilot"


def read_png(path):
    with open(path, "rb") as f:
        data = f.read()
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError(f"Not a PNG file: {path}")
    pos = 8
    idat = bytearray()
    w = h = bd = ct = 0
    plte = None
    trns = None
    while pos < len(data):
        ln = struct.unpack(">I", data[pos:pos + 4])[0]
        tag = data[pos + 4:pos + 8]
        chunk = data[pos + 8:pos + 8 + ln]
        pos += 12 + ln
        if tag == b"IHDR":
            w, h, bd, ct = struct.unpack(">IIBB", chunk[:10])
        elif tag == b"PLTE":
            plte = chunk
        elif tag == b"tRNS":
            trns = chunk
        elif tag == b"IDAT":
            idat.extend(chunk)
    raw = zlib.decompress(bytes(idat))
    if ct == 6:
        bpp = 4
    elif ct == 2:
        bpp = 3
    elif ct == 3:
        bpp = 1
    elif ct == 0:
        bpp = 1
    elif ct == 4:
        bpp = 2
    else:
        raise ValueError(f"Unsupported PNG color type {ct} in {path}")
    stride = w * bpp + 1
    pix = bytearray(w * h * 4)
    prev = bytearray(w * bpp)
    for y in range(h):
        ft = raw[y * stride]
        row = bytearray(raw[y * stride + 1:(y + 1) * stride])
        for i in range(len(row)):
            a = row[i - bpp] if i >= bpp else 0
            b = prev[i]
            c = prev[i - bpp] if i >= bpp else 0
            if ft == 1:
                row[i] = (row[i] + a) & 0xFF
            elif ft == 2:
                row[i] = (row[i] + b) & 0xFF
            elif ft == 3:
                row[i] = (row[i] + ((a + b) >> 1)) & 0xFF
            elif ft == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                row[i] = (row[i] + (a if pa <= pb and pa <= pc else (b if pb <= pc else c))) & 0xFF
        prev = row
        for x in range(w):
            di = (y * w + x) * 4
            if ct == 6:
                si = x * 4
                pix[di:di + 4] = row[si:si + 4]
            elif ct == 2:
                si = x * 3
                pix[di:di + 3] = row[si:si + 3]
                pix[di + 3] = 255
            elif ct == 3:
                idx = row[x]
                pix[di:di + 3] = plte[idx * 3:idx * 3 + 3]
                pix[di + 3] = trns[idx] if (trns and idx < len(trns)) else 255
            elif ct == 0:
                v = row[x]
                pix[di:di + 4] = bytes((v, v, v, 255))
            elif ct == 4:
                v, a = row[x * 2], row[x * 2 + 1]
                pix[di:di + 4] = bytes((v, v, v, a))
    return w, h, pix


def write_png(path, w, h, pix):
    Path(path).parent.mkdir(parents=True, exist_ok=True)
    rows = [b"\x00" + bytes(pix[y * w * 4:(y + 1) * w * 4]) for y in range(h)]
    def chunk(tag, data):
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)
    ihdr = struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0)
    idat = zlib.compress(b"".join(rows), 6)
    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", ihdr) + chunk(b"IDAT", idat) + chunk(b"IEND", b""))


def load_image_any(path):
    """Read PNG directly, or convert JPEG/WebP via ffmpeg to temporary RGBA buffer."""
    p = Path(path)
    with open(p, "rb") as f:
        sig = f.read(8)
    if sig == b"\x89PNG\r\n\x1a\n":
        return read_png(p)
    import subprocess, tempfile
    with tempfile.NamedTemporaryFile(suffix=".png", delete=False) as tmp:
        tmp_path = tmp.name
    try:
        subprocess.run(
            ["ffmpeg", "-y", "-v", "error", "-i", str(p), tmp_path],
            check=True,
        )
        return read_png(tmp_path)
    finally:
        if os.path.exists(tmp_path):
            os.remove(tmp_path)


def resize_bilinear(src, sw, sh, dw, dh):
    if sw == dw and sh == dh:
        return bytearray(src)
    out = bytearray(dw * dh * 4)
    for y in range(dh):
        sy = (y + 0.5) * sh / dh - 0.5
        sy = max(0.0, min(sh - 1.001, sy))
        y0 = int(sy)
        y1 = min(sh - 1, y0 + 1)
        ty = sy - y0
        for x in range(dw):
            sx = (x + 0.5) * sw / dw - 0.5
            sx = max(0.0, min(sw - 1.001, sx))
            x0 = int(sx)
            x1 = min(sw - 1, x0 + 1)
            tx = sx - x0
            i00 = (y0 * sw + x0) * 4
            i10 = (y0 * sw + x1) * 4
            i01 = (y1 * sw + x0) * 4
            i11 = (y1 * sw + x1) * 4
            w00 = (1 - tx) * (1 - ty)
            w10 = tx * (1 - ty)
            w01 = (1 - tx) * ty
            w11 = tx * ty
            di = (y * dw + x) * 4
            for c in range(4):
                v = src[i00 + c] * w00 + src[i10 + c] * w10 + src[i01 + c] * w01 + src[i11 + c] * w11
                out[di + c] = int(round(v))
    return out


def extract_tile(buf, bw, col, row, size=64, flip_x=False, flip_y=False):
    out = bytearray(size * size * 4)
    x0, y0 = col * size, row * size
    for y in range(size):
        sy = y0 + (size - 1 - y if flip_y else y)
        for x in range(size):
            sx = x0 + (size - 1 - x if flip_x else x)
            si = (sy * bw + sx) * 4
            di = (y * size + x) * 4
            out[di:di + 4] = buf[si:si + 4]
    return out


def blit_tile(dst, dw, tile, col, row, size=64, ox=0, oy=0):
    x0, y0 = ox + col * size, oy + row * size
    for y in range(size):
        di = ((y0 + y) * dw + x0) * 4
        si = y * size * 4
        dst[di:di + size * 4] = tile[si:si + size * 4]


# Context layout definitions: (dst_col, dst_row) -> (tile_name, src_col, src_row, flip_x, flip_y)
# Overworld 8x8 context sheet (512x512) built from overworld_grass_path_trees.png
OW_CONTEXT_MAP = [
    # Row 0: pure grass border + flowers
    ("ow_grass",        9, 0, False, False), ("ow_grass",        9, 0, False, False),
    ("ow_grass_tuft",  10, 0, False, False), ("ow_grass",        9, 0, False, False),
    ("ow_grass_flower",11, 0, False, False), ("ow_grass",        9, 0, False, False),
    ("ow_grass_tuft",  10, 0, False, False), ("ow_grass",        9, 0, False, False),
    # Row 1: grass + bush + grass
    ("ow_grass",        9, 0, False, False), ("ow_grass_tuft",  10, 0, False, False),
    ("ow_grass",        9, 0, False, False), ("ow_grass",        9, 0, False, False),
    ("ow_grass",        9, 0, False, False), ("ow_grass_flowers2",9, 3, False, False),
    ("ow_bush",        15, 1, False, False), ("ow_grass",        9, 0, False, False),
    # Row 2: grass + path top-left, top, top, top-right + grass
    ("ow_grass_flower",11, 0, False, False), ("ow_path_tl",     11, 3, False, False),
    ("ow_path_t",      12, 8, False, False), ("ow_path_t",      12, 8, False, False),
    ("ow_path_tr",     11, 3, True,  False), ("ow_grass",        9, 0, False, False),
    ("ow_grass",        9, 0, False, False), ("ow_grass_tuft",  10, 0, False, False),
    # Row 3: grass + path left, dirt, dirt_pebble, right + grass
    ("ow_grass",        9, 0, False, False), ("ow_path_l",      14, 0, False, False),
    ("ow_dirt",        13, 3, False, False), ("ow_dirt_pebble", 10, 9, False, False),
    ("ow_path_r",      14, 0, True,  False), ("ow_grass",        9, 0, False, False),
    ("ow_bush",        15, 1, False, False), ("ow_grass",        9, 0, False, False),
    # Row 4: grass + path left, dirt_pebble, dirt, right + grass
    ("ow_grass_tuft",  10, 0, False, False), ("ow_path_l",      14, 0, False, False),
    ("ow_dirt_pebble", 10, 9, False, False), ("ow_dirt",        13, 3, False, False),
    ("ow_path_r",      14, 0, True,  False), ("ow_grass_tuft",  10, 0, False, False),
    ("ow_grass",        9, 0, False, False), ("ow_grass_flower",11, 0, False, False),
    # Row 5: grass + path bottom-left, bottom, bottom, bottom-right + grass
    ("ow_grass",        9, 0, False, False), ("ow_path_bl",     11, 3, False, True),
    ("ow_path_b",      12, 8, False, True),  ("ow_path_b",      12, 8, False, True),
    ("ow_path_br",     11, 3, True,  True),  ("ow_grass",        9, 0, False, False),
    ("ow_grass",        9, 0, False, False), ("ow_grass",        9, 0, False, False),
    # Row 6: grass + flowers + bush
    ("ow_grass",        9, 0, False, False), ("ow_grass",        9, 0, False, False),
    ("ow_grass_flower",11, 0, False, False), ("ow_grass_tuft",  10, 0, False, False),
    ("ow_grass",        9, 0, False, False), ("ow_bush",        15, 1, False, False),
    ("ow_grass_flowers2",9, 3, False, False), ("ow_grass",       9, 0, False, False),
    # Row 7: pure grass bottom border
    ("ow_grass",        9, 0, False, False), ("ow_grass_tuft",  10, 0, False, False),
    ("ow_grass",        9, 0, False, False), ("ow_grass",        9, 0, False, False),
    ("ow_grass",        9, 0, False, False), ("ow_grass",        9, 0, False, False),
    ("ow_grass_tuft",  10, 0, False, False), ("ow_grass",        9, 0, False, False),
]

# Representative (col, row) inside the 8x8 OW context sheet to extract each canonical tile from
OW_CANONICAL_EXTRACT = {
    "ow_grass":          (3, 1),
    "ow_grass_tuft":     (1, 1),
    "ow_grass_flower":   (4, 0),
    "ow_grass_flowers2": (5, 1),
    "ow_bush":           (6, 3),
    "ow_dirt":           (2, 3),
    "ow_dirt_pebble":    (3, 3),
    "ow_path_tl":        (1, 2),
    "ow_path_t":         (2, 2),
    "ow_path_tr":        (4, 2),
    "ow_path_l":         (1, 3),
    "ow_path_r":         (4, 3),
    "ow_path_bl":        (1, 5),
    "ow_path_b":         (2, 5),
    "ow_path_br":        (4, 5),
}

# Indoor 6x4 context sheet (384x256) built from links_house_indoor.png
INDOOR_CONTEXT_MAP = [
    # Row 0: NW top-left wall corner + top walls
    ("in_corner_nw_tl", 0, 1, False, False), ("in_corner_nw_tr", 1, 1, False, False),
    ("in_wall_top",     4, 0, False, False), ("in_wall_top",     4, 0, False, False),
    ("in_wall_top",     4, 0, False, False), ("in_wall_top",     4, 0, False, False),
    # Row 1: NW bottom-left wall corner + wall bottom molding
    ("in_corner_nw_bl", 2, 1, False, False), ("in_corner_nw_br", 3, 1, False, False),
    ("in_wall_bot",     5, 0, False, False), ("in_wall_bot",     5, 0, False, False),
    ("in_wall_bot",     5, 0, False, False), ("in_wall_bot",     5, 0, False, False),
    # Row 2: Left wall + continuous wood planks + pot + closed chest
    ("in_wall_left",    6, 0, False, False), ("in_wood_floor",   0, 0, False, False),
    ("in_wood_floor",   0, 0, False, False), ("in_wood_floor",   0, 0, False, False),
    ("in_pot",          4, 2, False, False), ("in_chest_closed", 6, 2, False, False),
    # Row 3: Left wall + continuous wood planks + open chest
    ("in_wall_left",    6, 0, False, False), ("in_wood_floor",   0, 0, False, False),
    ("in_wood_floor",   0, 0, False, False), ("in_wood_floor",   0, 0, False, False),
    ("in_wood_floor",   0, 0, False, False), ("in_chest_open",   7, 2, False, False),
]

INDOOR_CANONICAL_EXTRACT = {
    "in_corner_nw_tl": (0, 0),
    "in_corner_nw_tr": (1, 0),
    "in_wall_top":     (3, 0),
    "in_corner_nw_bl": (0, 1),
    "in_corner_nw_br": (1, 1),
    "in_wall_bot":     (3, 1),
    "in_wall_left":    (0, 2),
    "in_wood_floor":   (2, 2),
    "in_pot":          (4, 2),
    "in_chest_closed": (5, 2),
    "in_chest_open":   (5, 3),
}


def cmd_prepare(work_dir: Path):
    inp_dir = work_dir / "input"
    inp_dir.mkdir(parents=True, exist_ok=True)

    # 1) HUD Items Padded Sheet (6x6 grid of 112x112 cells = 672x672 on solid dark slate #182030)
    #    Dark slate preserves BOTH bright white outlines (bottles, hookshot, net) AND pure black details!
    hw, hh, hud_src = read_png(EXPORT_4X / "hud/hud_items_assembled.png")
    cell_out = 112
    pad = (cell_out - 64) // 2  # 24px
    hud_w = hud_h = 6 * cell_out
    bg_rgb = (24, 32, 48)
    hud_padded = bytearray(hud_w * hud_h * 4)
    for i in range(0, len(hud_padded), 4):
        hud_padded[i:i + 4] = bytes((bg_rgb[0], bg_rgb[1], bg_rgb[2], 255))
    for row in range(6):
        for col in range(6):
            for y in range(64):
                for x in range(64):
                    si = ((row * 64 + y) * hw + (col * 64 + x)) * 4
                    r, g, b, _ = hud_src[si:si + 4]
                    di = ((row * cell_out + pad + y) * hud_w + (col * cell_out + pad + x)) * 4
                    hud_padded[di:di + 4] = bytes((r, g, b, 255))
            # Flood-fill pure black (0,0,0) from the 64x64 cell edges to dark slate #182030
            bx0, by0 = col * cell_out + pad, row * cell_out + pad
            visited = [[False] * 64 for _ in range(64)]
            q = []
            for i in range(64):
                for sx, sy in ((i, 0), (i, 63), (0, i), (63, i)):
                    if not visited[sy][sx]:
                        di = ((by0 + sy) * hud_w + (bx0 + sx)) * 4
                        if hud_padded[di] < 8 and hud_padded[di + 1] < 8 and hud_padded[di + 2] < 8:
                            visited[sy][sx] = True
                            q.append((sx, sy))
            while q:
                cx, cy = q.pop()
                di = ((by0 + cy) * hud_w + (bx0 + cx)) * 4
                hud_padded[di:di + 4] = bytes((bg_rgb[0], bg_rgb[1], bg_rgb[2], 255))
                for nx, ny in ((cx - 1, cy), (cx + 1, cy), (cx, cy - 1), (cx, cy + 1)):
                    if 0 <= nx < 64 and 0 <= ny < 64 and not visited[ny][nx]:
                        ni = ((by0 + ny) * hud_w + (bx0 + nx)) * 4
                        if hud_padded[ni] < 8 and hud_padded[ni + 1] < 8 and hud_padded[ni + 2] < 8:
                            visited[ny][nx] = True
                            q.append((nx, ny))
    write_png(inp_dir / "hud_items_padded.png", hud_w, hud_h, hud_padded)

    # 2) Overworld 8x8 Context Sheet (512x512)
    ow_w, ow_h, ow_src = read_png(EXPORT_4X / "map16-samples/overworld_grass_path_trees.png")
    ow_ctx = bytearray(512 * 512 * 4)
    for idx, (_, sc, sr, fx, fy) in enumerate(OW_CONTEXT_MAP):
        dc, dr = idx % 8, idx // 8
        tile = extract_tile(ow_src, ow_w, sc, sr, 64, fx, fy)
        blit_tile(ow_ctx, 512, tile, dc, dr, 64)
    write_png(inp_dir / "overworld_context_512.png", 512, 512, ow_ctx)

    # 3) Indoor 6x4 Context Sheet (384x256)
    in_w, in_h, in_src = read_png(EXPORT_4X / "map16-samples/links_house_indoor.png")
    in_ctx = bytearray(384 * 256 * 4)
    # Synthesize authentic vertical house plaster+wood left wall by vertically repeating the bottom 16px band of corner_nw_bl (0,1 -> row 1 col 2)
    nw_bl_tile = extract_tile(in_src, in_w, 2, 1, 64)
    vert_wall_tile = bytearray(64 * 64 * 4)
    for y in range(64):
        sy = 48 + (y % 16)
        vert_wall_tile[y * 64 * 4:(y + 1) * 64 * 4] = nw_bl_tile[sy * 64 * 4:(sy + 1) * 64 * 4]
    for idx, (name, sc, sr, fx, fy) in enumerate(INDOOR_CONTEXT_MAP):
        dc, dr = idx % 6, idx // 6
        tile = vert_wall_tile if name == "in_wall_left" else extract_tile(in_src, in_w, sc, sr, 64, fx, fy)
        blit_tile(in_ctx, 384, tile, dc, dr, 64)
    write_png(inp_dir / "indoor_context_384x256.png", 384, 256, in_ctx)

    print(f"Prepared 3 context sheets in {inp_dir}")


def make_tile_seamless(tile, size=64, band=5):
    """Cross-fade opposite borders so repeating 64x64 tiles wrap cleanly in 3x3 grids."""
    out = bytearray(tile)
    # Horizontal wrap blend
    tmp = bytearray(out)
    for y in range(size):
        for k in range(band):
            t = (k + 0.5) / (band * 2.0)  # 0..0.5
            i_l = (y * size + k) * 4
            i_r = (y * size + (size - 1 - k)) * 4
            for c in range(3):
                vl, vr = out[i_l + c], out[i_r + c]
                # Blend toward midpoint at exact border (k=0), fading smoothly to original by k=band
                w = 0.5 - t
                tmp[i_l + c] = int(round(vl * (1 - w) + vr * w))
                tmp[i_r + c] = int(round(vr * (1 - w) + vl * w))
    out = bytearray(tmp)
    # Vertical wrap blend
    for x in range(size):
        for k in range(band):
            t = (k + 0.5) / (band * 2.0)
            i_t = (k * size + x) * 4
            i_b = ((size - 1 - k) * size + x) * 4
            for c in range(3):
                vt, vb = tmp[i_t + c], tmp[i_b + c]
                w = 0.5 - t
                out[i_t + c] = int(round(vt * (1 - w) + vb * w))
                out[i_b + c] = int(round(vb * (1 - w) + vt * w))
    return out


def measure_wrap_seam_delta(tile, size=64):
    """Mean absolute RGB difference across left/right and top/bottom wrap boundaries."""
    diff_lr = 0.0
    diff_tb = 0.0
    for y in range(size):
        il = (y * size + 0) * 4
        ir = (y * size + (size - 1)) * 4
        diff_lr += sum(abs(tile[il + c] - tile[ir + c]) for c in range(3)) / 3.0
    for x in range(size):
        it = (0 * size + x) * 4
        ib = ((size - 1) * size + x) * 4
        diff_tb += sum(abs(tile[it + c] - tile[ib + c]) for c in range(3)) / 3.0
    return round(diff_lr / size, 2), round(diff_tb / size, 2)


def cutout_bg_cell(cell, size, tol=34):
    """Border flood-fill background removal using corner-sampled backdrop color (preserves interior whites & blacks)."""
    out = bytearray(cell)
    # Sample average backdrop color from the 4 cell corners
    corners = [(2, 2), (size - 3, 2), (2, size - 3), (size - 3, size - 3)]
    br = sum(out[(y * size + x) * 4] for x, y in corners) / 4.0
    bg_g = sum(out[(y * size + x) * 4 + 1] for x, y in corners) / 4.0
    bb = sum(out[(y * size + x) * 4 + 2] for x, y in corners) / 4.0

    def bg_dist(x, y):
        i = (y * size + x) * 4
        return math.hypot(out[i] - br, out[i + 1] - bg_g, out[i + 2] - bb)

    bg = [[False] * size for _ in range(size)]
    q = []
    for k in range(size):
        for sx, sy in ((k, 0), (k, size - 1), (0, k), (size - 1, k)):
            if not bg[sy][sx] and bg_dist(sx, sy) <= tol:
                bg[sy][sx] = True
                q.append((sx, sy))
    while q:
        cx, cy = q.pop()
        for nx, ny in ((cx - 1, cy), (cx + 1, cy), (cx, cy - 1), (cx, cy + 1)):
            if 0 <= nx < size and 0 <= ny < size and not bg[ny][nx] and bg_dist(nx, ny) <= tol:
                bg[ny][nx] = True
                q.append((nx, ny))

    for y in range(size):
        for x in range(size):
            i = (y * size + x) * 4
            if bg[y][x]:
                out[i:i + 4] = b"\x00\x00\x00\x00"
            else:
                adj = any(
                    0 <= x + dx < size and 0 <= y + dy < size and bg[y + dy][x + dx]
                    for dx, dy in ((-1, 0), (1, 0), (0, -1), (0, 1))
                )
                if adj:
                    d = bg_dist(x, y)
                    if d < tol * 1.9:
                        a = max(0, min(255, int(round((d - tol) / (tol * 0.9) * 255))))
                        out[i + 3] = a
    return out


def pack_hud_items(hd_path: Path, out_dir: Path):
    sw, sh, raw = load_image_any(hd_path)
    cell_in = 112
    aligned = resize_bilinear(raw, sw, sh, 6 * cell_in, 6 * cell_in)
    final_hud = bytearray(384 * 384 * 4)
    halo_warnings = 0

    for row in range(6):
        for col in range(6):
            cell = extract_tile(aligned, 6 * cell_in, col, row, cell_in)
            cut = cutout_bg_cell(cell, cell_in, tol=36)
            # Measure tight opaque bounding box inside the 112x112 padded cell
            x0, x1, y0, y1 = cell_in, -1, cell_in, -1
            for y in range(cell_in):
                for x in range(cell_in):
                    if cut[(y * cell_in + x) * 4 + 3] > 24:
                        x0 = min(x0, x); x1 = max(x1, x)
                        y0 = min(y0, y); y1 = max(y1, y)
            if x1 < x0:
                continue
            bw, bh = x1 - x0 + 1, y1 - y0 + 1
            # Fit cleanly inside 58x58 centered in 64x64
            scale = min(58.0 / max(1, bw), 58.0 / max(1, bh), 1.0)
            dw = max(1, int(round(bw * scale)))
            dh = max(1, int(round(bh * scale)))
            cropped = bytearray(bw * bh * 4)
            for y in range(bh):
                cropped[y * bw * 4:(y + 1) * bw * 4] = cut[((y0 + y) * cell_in + x0) * 4:((y0 + y) * cell_in + x1 + 1) * 4]
            fitted = resize_bilinear(cropped, bw, bh, dw, dh)
            ox = col * 64 + (64 - dw) // 2
            oy = row * 64 + (64 - dh) // 2
            for y in range(dh):
                for x in range(dw):
                    si = (y * dw + x) * 4
                    di = ((oy + y) * 384 + (ox + x)) * 4
                    final_hud[di:di + 4] = fitted[si:si + 4]
                    if 20 < fitted[si + 3] < 200 and fitted[si] > 240 and fitted[si + 1] > 240 and fitted[si + 2] > 240:
                        halo_warnings += 1

    write_png(out_dir / "hud_items_hd.png", 384, 384, final_hud)

    # Side-by-side comparison on dark HUD backdrop (#141820)
    _, _, orig_hud = read_png(EXPORT_4X / "hud/hud_items_assembled.png")
    cmp_w, cmp_h = 384 * 2 + 24, 384
    cmp_buf = bytearray(cmp_w * cmp_h * 4)
    for y in range(cmp_h):
        for x in range(cmp_w):
            i = (y * cmp_w + x) * 4
            cmp_buf[i:i + 4] = b"\x16\x1a\x22\xff"
    for y in range(384):
        for x in range(384):
            si = (y * 384 + x) * 4
            # Left: original
            di_l = (y * cmp_w + x) * 4
            cmp_buf[di_l:di_l + 4] = orig_hud[si:si + 4]
            # Right: alpha-blended HD over dark HUD backdrop
            di_r = (y * cmp_w + (384 + 24 + x)) * 4
            a = final_hud[si + 3] / 255.0
            for c in range(3):
                cmp_buf[di_r + c] = int(round(cmp_buf[di_r + c] * (1 - a) + final_hud[si + c] * a))
            cmp_buf[di_r + 3] = 255
    write_png(out_dir / "pilot_hud_compare.png", cmp_w, cmp_h, cmp_buf)
    return {"file": "hud_items_hd.png", "size": [384, 384], "halo_pixels": halo_warnings}


def compose_tile_grid(tiles_dict, layout_rows, size=64):
    h_tiles = len(layout_rows)
    w_tiles = len(layout_rows[0])
    out = bytearray((w_tiles * size) * (h_tiles * size) * 4)
    for r, row in enumerate(layout_rows):
        for c, name in enumerate(row):
            blit_tile(out, w_tiles * size, tiles_dict[name], c, r, size)
    return w_tiles * size, h_tiles * size, out


def make_side_by_side(w, h, left, right, gap=24):
    out_w = w * 2 + gap
    out = bytearray(out_w * h * 4)
    for y in range(h):
        for x in range(gap):
            i = (y * out_w + w + x) * 4
            out[i:i + 4] = b"\x18\x1c\x24\xff"
        out[y * out_w * 4:(y * out_w + w) * 4] = left[y * w * 4:(y + 1) * w * 4]
        out[(y * out_w + w + gap) * 4:(y * out_w + w + gap + w) * 4] = right[y * w * 4:(y + 1) * w * 4]
    return out_w, h, out


def mean_border_rgb(tile, size=64, sides=("L", "R", "T", "B")):
    rs, gs, bs = [], [], []
    for k in range(size):
        pts = []
        if "L" in sides: pts.append((1, k))
        if "R" in sides: pts.append((size - 2, k))
        if "T" in sides: pts.append((k, 1))
        if "B" in sides: pts.append((k, size - 2))
        for x, y in pts:
            i = (y * size + x) * 4
            rs.append(tile[i]); gs.append(tile[i + 1]); bs.append(tile[i + 2])
    return (sum(rs) / len(rs), sum(gs) / len(gs), sum(bs) / len(bs))


def color_match_tile(tile, src_rgb, tgt_rgb, size=64):
    """Gain-match tile RGB smoothly so vignette/edge brightness drift disappears across tiled neighbors."""
    out = bytearray(tile)
    gr = tgt_rgb[0] / max(1.0, src_rgb[0])
    gg = tgt_rgb[1] / max(1.0, src_rgb[1])
    gb = tgt_rgb[2] / max(1.0, src_rgb[2])
    # Clamp gentle gain so highlights/shadows stay natural
    gr = max(0.82, min(1.22, gr))
    gg = max(0.82, min(1.22, gg))
    gb = max(0.82, min(1.22, gb))
    for i in range(0, len(out), 4):
        out[i]     = max(0, min(255, int(round(out[i] * gr))))
        out[i + 1] = max(0, min(255, int(round(out[i + 1] * gg))))
        out[i + 2] = max(0, min(255, int(round(out[i + 2] * gb))))
    return out


def feather_grass_perimeter(tile, grass_ref, size=64, band=6, sides=("L", "R", "T", "B")):
    """Feather specified outer edges smoothly into canonical seamless grass_ref so adjacent tiles have zero grid seams."""
    out = bytearray(tile)
    for y in range(size):
        for x in range(size):
            d = 999
            if "L" in sides: d = min(d, x)
            if "R" in sides: d = min(d, size - 1 - x)
            if "T" in sides: d = min(d, y)
            if "B" in sides: d = min(d, size - 1 - y)
            if d < band:
                w = 0.5 + 0.5 * math.cos(math.pi * (d + 0.5) / band)  # 1 at border -> 0 at d=band
                i = (y * size + x) * 4
                for c in range(3):
                    out[i + c] = int(round(out[i + c] * (1.0 - w) + grass_ref[i + c] * w))
    return out


def cmd_pack(work_dir: Path):
    hd_dir = work_dir / "hd_raw"
    out_dir = work_dir / "packed"
    tiles_dir = out_dir / "tiles"
    tiles_dir.mkdir(parents=True, exist_ok=True)
    report = {"schema_version": 1, "scale": 4, "tile_size": 64, "checks": {}}

    # 1) HUD Items
    hud_hd_path = hd_dir / "hud_items_hd_raw.png"
    if hud_hd_path.exists():
        report["checks"]["hud_items"] = pack_hud_items(hud_hd_path, out_dir)

    # 2) Overworld Context -> Slice 64x64 tiles -> Auto De-Vignette & Seamless Match -> Reassembly!
    ow_hd_path = hd_dir / "overworld_context_hd_raw.png"
    if ow_hd_path.exists():
        sw, sh, raw = load_image_any(ow_hd_path)
        hd_ow = resize_bilinear(raw, sw, sh, 512, 512)
        _, _, orig_ow = read_png(work_dir / "input/overworld_context_512.png")

        ow_hd_tiles = {}
        ow_orig_tiles = {}
        seam_metrics = {}
        for name, (c, r) in OW_CANONICAL_EXTRACT.items():
            ow_hd_tiles[name] = extract_tile(hd_ow, 512, c, r, 64)
            ow_orig_tiles[name] = extract_tile(orig_ow, 512, c, r, 64)

        # Make canonical repeating base tiles seamless first
        ow_hd_tiles["ow_grass"] = make_tile_seamless(ow_hd_tiles["ow_grass"], 64, band=6)
        ow_hd_tiles["ow_dirt"] = make_tile_seamless(ow_hd_tiles["ow_dirt"], 64, band=6)
        ow_hd_tiles["ow_dirt_pebble"] = make_tile_seamless(ow_hd_tiles["ow_dirt_pebble"], 64, band=6)

        grass_ref = ow_hd_tiles["ow_grass"]
        dirt_ref = ow_hd_tiles["ow_dirt"]
        grass_rgb = mean_border_rgb(grass_ref, 64)
        dirt_rgb = mean_border_rgb(dirt_ref, 64)

        # Normalize grass-surrounded tiles & path grass/dirt borders so zero checkerboard vignette remains
        grass_sides = {
            "ow_grass_tuft":     ("L", "R", "T", "B"),
            "ow_grass_flower":   ("L", "R", "T", "B"),
            "ow_grass_flowers2": ("L", "R", "T", "B"),
            "ow_bush":           ("L", "R", "T", "B"),
            "ow_path_tl":        ("L", "T"),
            "ow_path_t":         ("T",),
            "ow_path_tr":        ("R", "T"),
            "ow_path_l":         ("L",),
            "ow_path_r":         ("R",),
            "ow_path_bl":        ("L", "B"),
            "ow_path_b":         ("B",),
            "ow_path_br":        ("R", "B"),
        }
        dirt_sides = {
            "ow_path_t":         ("B",),
            "ow_path_b":         ("T",),
            "ow_path_l":         ("R",),
            "ow_path_r":         ("L",),
            "ow_dirt_pebble":    ("L", "R", "T", "B"),
        }
        for name, sides in grass_sides.items():
            src_rgb = mean_border_rgb(ow_hd_tiles[name], 64, sides)
            matched = color_match_tile(ow_hd_tiles[name], src_rgb, grass_rgb, 64)
            ow_hd_tiles[name] = feather_grass_perimeter(matched, grass_ref, 64, band=6, sides=sides)
        for name, sides in dirt_sides.items():
            ow_hd_tiles[name] = feather_grass_perimeter(ow_hd_tiles[name], dirt_ref, 64, band=5, sides=sides)

        for name in ("ow_grass", "ow_dirt", "ow_dirt_pebble"):
            seam_metrics[name] = measure_wrap_seam_delta(ow_hd_tiles[name], 64)
        for name, t_hd in ow_hd_tiles.items():
            write_png(tiles_dir / f"{name}.png", 64, 64, t_hd)

        # Build a BRAND NEW 9x7 Overworld test layout (different from the 8x8 input!)
        # proving sliced tiles re-assemble cleanly in arbitrary combinations
        G, T, F, F2, B = "ow_grass", "ow_grass_tuft", "ow_grass_flower", "ow_grass_flowers2", "ow_bush"
        D, DP = "ow_dirt", "ow_dirt_pebble"
        TL, PT, TR, PL, PR, BL, PB, BR = (
            "ow_path_tl", "ow_path_t", "ow_path_tr", "ow_path_l",
            "ow_path_r", "ow_path_bl", "ow_path_b", "ow_path_br",
        )
        new_ow_layout = [
            [G,  T,  G,  F,  G,  B,  G,  T,  G],
            [G,  TL, PT, PT, PT, PT, PT, TR, G],
            [F2, PL, D,  DP, D,  D,  DP, PR, B],
            [G,  PL, DP, D,  DP, D,  D,  PR, G],
            [T,  BL, PB, PB, PB, PB, PB, BR, F],
            [G,  B,  G,  F,  G,  T,  G,  B,  G],
            [G,  G,  T,  G,  F2, G,  G,  G,  T],
        ]
        rw, rh, orig_re = compose_tile_grid(ow_orig_tiles, new_ow_layout, 64)
        _, _, hd_re = compose_tile_grid(ow_hd_tiles, new_ow_layout, 64)
        sw_c, sh_c, cmp_ow = make_side_by_side(rw, rh, orig_re, hd_re)
        write_png(out_dir / "pilot_overworld_reassembled.png", sw_c, sh_c, cmp_ow)
        write_png(out_dir / "pilot_overworld_hd_only.png", rw, rh, hd_re)
        report["checks"]["overworld"] = {"tile_count": len(ow_hd_tiles), "seam_delta_lr_tb": seam_metrics}

    # 3) Indoor Context -> Slice 64x64 tiles -> Seamless check -> Brand-new 7x5 Room Corner!
    in_hd_path = hd_dir / "indoor_context_hd_raw.png"
    if in_hd_path.exists():
        sw, sh, raw = load_image_any(in_hd_path)
        hd_in = resize_bilinear(raw, sw, sh, 384, 256)
        _, _, orig_in = read_png(work_dir / "input/indoor_context_384x256.png")

        in_hd_tiles = {}
        in_orig_tiles = {}
        seam_metrics = {}
        for name, (c, r) in INDOOR_CANONICAL_EXTRACT.items():
            t_hd = extract_tile(hd_in, 384, c, r, 64)
            t_or = extract_tile(orig_in, 384, c, r, 64)
            if name == "in_wood_floor":
                t_hd = make_tile_seamless(t_hd, 64, band=5)
                seam_metrics[name] = measure_wrap_seam_delta(t_hd, 64)
            in_hd_tiles[name] = t_hd
            in_orig_tiles[name] = t_or
            write_png(tiles_dir / f"{name}.png", 64, 64, t_hd)

        CT, CR, CB, CI = "in_corner_nw_tl", "in_corner_nw_tr", "in_corner_nw_bl", "in_corner_nw_br"
        WT, WB, WL, W = "in_wall_top", "in_wall_bot", "in_wall_left", "in_wood_floor"
        P, CC, CO = "in_pot", "in_chest_closed", "in_chest_open"
        new_in_layout = [
            [CT, CR, WT, WT, WT, WT, WT],
            [CB, CI, WB, WB, WB, WB, WB],
            [WL, P,  W,  W,  W,  CC, W ],
            [WL, P,  W,  W,  W,  W,  W ],
            [WL, W,  W,  W,  W,  CO, W ],
        ]
        rw, rh, orig_re = compose_tile_grid(in_orig_tiles, new_in_layout, 64)
        _, _, hd_re = compose_tile_grid(in_hd_tiles, new_in_layout, 64)
        sw_c, sh_c, cmp_in = make_side_by_side(rw, rh, orig_re, hd_re)
        write_png(out_dir / "pilot_indoor_reassembled.png", sw_c, sh_c, cmp_in)
        write_png(out_dir / "pilot_indoor_hd_only.png", rw, rh, hd_re)
        report["checks"]["indoor"] = {"tile_count": len(in_hd_tiles), "seam_delta_lr_tb": seam_metrics}

    with open(out_dir / "validation_report.json", "w") as f:
        json.dump(report, f, indent=2)
    print(json.dumps(report, indent=2))


def main():
    ap = argparse.ArgumentParser(description="Automated context-aware HD tile/sprite pipeline")
    ap.add_argument("cmd", choices=["prepare", "pack"])
    ap.add_argument("--work", default=str(DEFAULT_WORK))
    args = ap.parse_args()
    work_dir = Path(args.work)
    if args.cmd == "prepare":
        cmd_prepare(work_dir)
    else:
        cmd_pack(work_dir)


if __name__ == "__main__":
    main()
