#!/usr/bin/env python3
"""
Procedural painterly 64x64 RGBA tile generator for Moon Pearl HD dynamic props
and animated background tiles (100% original artwork, zero copyrighted pixels).

Generates tiles matching the diorama pilot palette:
  Overworld:
    - tiles/overworld/ow_bush_cut.png
    - tiles/overworld/ow_water.png (+ _f1, _f2, _f3)
    - tiles/overworld/ow_water_shallow.png (+ _f1, _f2, _f3)
    - tiles/overworld/ow_grass_flower_f1.png (wind-swayed frame derived from ow_grass_flower.png)
    - tiles/overworld/ow_grass_flowers2_f1.png (wind-swayed frame derived from ow_grass_flowers2.png)
  Indoor:
    - tiles/indoor/in_pot_pedestal.png
    - tiles/indoor/in_pot.png
    - tiles/indoor/in_chest_closed.png
    - tiles/indoor/in_chest_open.png
    - tiles/indoor/in_torch_lit.png (+ _f1, _f2)
  Dungeon:
    - tiles/dungeon/dungeon_switch_up.png
    - tiles/dungeon/dungeon_switch_down.png
"""

from __future__ import annotations

import math
from pathlib import Path
import struct
import sys
import zlib

SCRIPTS_DIR = Path(__file__).resolve().parent
if str(SCRIPTS_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPTS_DIR))

import hd_validate_pack as v

PACK_DIR = SCRIPTS_DIR.parent / "app/src/main/assets/hd-pack"
W = 64
H = 64


def clamp(x: float, lo: float = 0.0, hi: float = 1.0) -> float:
    return lo if x < lo else (hi if x > hi else x)


def clamp_u8(x: float) -> int:
    return int(clamp(round(x), 0, 255))


def lerp(a: float, b: float, t: float) -> float:
    return a + (b - a) * t


def smoothstep(edge0: float, edge1: float, x: float) -> float:
    if edge0 == edge1:
        return 0.0 if x < edge0 else 1.0
    t = clamp((x - edge0) / (edge1 - edge0), 0.0, 1.0)
    return t * t * (3.0 - 2.0 * t)


def mix_rgb(c0: tuple[float, float, float], c1: tuple[float, float, float], t: float) -> tuple[float, float, float]:
    t = clamp(t)
    return (lerp(c0[0], c1[0], t), lerp(c0[1], c1[1], t), lerp(c0[2], c1[2], t))


def hash2(ix: int, iy: int, seed: int = 0) -> float:
    n = (ix * 374761393 + iy * 668265263 + seed * 1442695041) & 0xFFFFFFFF
    n = (n ^ (n >> 13)) * 1274126177 & 0xFFFFFFFF
    n = n ^ (n >> 16)
    return (n & 0xFFFF) / 65535.0


def periodic_noise(x: float, y: float, period: int, seed: int = 0) -> float:
    fx = (x * period) % period
    fy = (y * period) % period
    ix = int(math.floor(fx))
    iy = int(math.floor(fy))
    tx = fx - ix
    ty = fy - iy
    ux = tx * tx * (3.0 - 2.0 * tx)
    uy = ty * ty * (3.0 - 2.0 * ty)
    x0, x1 = ix % period, (ix + 1) % period
    y0, y1 = iy % period, (iy + 1) % period
    a = hash2(x0, y0, seed)
    b = hash2(x1, y0, seed)
    c = hash2(x0, y1, seed)
    d = hash2(x1, y1, seed)
    return lerp(lerp(a, b, ux), lerp(c, d, ux), uy)


def write_rgba_png(path: Path, w: int, h: int, pix: bytearray) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    rows = [b"\x00" + bytes(pix[y * w * 4:(y + 1) * w * 4]) for y in range(h)]

    def chunk(tag: bytes, data: bytes) -> bytes:
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)

    ihdr = struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0)
    idat = zlib.compress(b"".join(rows), 9)
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", ihdr) + chunk(b"IDAT", idat) + chunk(b"IEND", b""))


def sample_bilinear(pix: bytearray, x: float, y: float) -> tuple[float, float, float]:
    x = clamp(x, 0.0, W - 1.001)
    y = clamp(y, 0.0, H - 1.001)
    x0 = int(math.floor(x))
    y0 = int(math.floor(y))
    x1 = min(x0 + 1, W - 1)
    y1 = min(y0 + 1, H - 1)
    tx = x - x0
    ty = y - y0

    def get(px: int, py: int) -> tuple[float, float, float]:
        i = (py * W + px) * 4
        return (float(pix[i]), float(pix[i + 1]), float(pix[i + 2]))

    c00, c10 = get(x0, y0), get(x1, y0)
    c01, c11 = get(x0, y1), get(x1, y1)
    top = mix_rgb(c00, c10, tx)
    bot = mix_rgb(c01, c11, tx)
    return mix_rgb(top, bot, ty)


def render_tile(fn) -> bytearray:
    """2x2 supersampled 64x64 RGBA renderer."""
    out = bytearray(W * H * 4)
    offsets = (0.25, 0.75)
    for y in range(H):
        for x in range(W):
            rs = gs = bs = 0.0
            for oy in offsets:
                for ox in offsets:
                    r, g, b = fn((x + ox) / W, (y + oy) / H)
                    rs += r
                    gs += g
                    bs += b
            i = (y * W + x) * 4
            out[i + 0] = clamp_u8(rs * 0.25)
            out[i + 1] = clamp_u8(gs * 0.25)
            out[i + 2] = clamp_u8(bs * 0.25)
            out[i + 3] = 255
    return out


def sdf_rounded_box(px: float, py: float, cx: float, cy: float, hx: float, hy: float, r: float) -> float:
    qx = abs(px - cx) - (hx - r)
    qy = abs(py - cy) - (hy - r)
    outside = math.hypot(max(qx, 0.0), max(qy, 0.0))
    inside = min(max(qx, qy), 0.0)
    return outside + inside - r


def make_water_frame(frame_idx: int, total_frames: int, shallow: bool = False) -> bytearray:
    phase = (frame_idx / total_frames) * math.tau
    if shallow:
        deep_col = (56.0, 152.0, 198.0)
        mid_col = (84.0, 186.0, 224.0)
        crest_col = (164.0, 232.0, 248.0)
        spark_col = (232.0, 250.0, 255.0)
    else:
        deep_col = (34.0, 102.0, 182.0)
        mid_col = (52.0, 134.0, 212.0)
        crest_col = (128.0, 198.0, 244.0)
        spark_col = (224.0, 244.0, 255.0)

    def shade(u: float, v: float) -> tuple[float, float, float]:
        # Strictly periodic in u and v so 3x3 wrap seam is ~0!
        w1 = math.sin(u * math.tau * 2.0 + v * math.tau * 1.0 + phase)
        w2 = math.sin(u * math.tau * 1.0 - v * math.tau * 2.0 - phase)
        w3 = math.cos((u + v) * math.tau * 3.0 + phase)
        n = periodic_noise(u + frame_idx * 0.0, v, 4, seed=17 if shallow else 7)
        ripple = 0.45 * w1 + 0.35 * w2 + 0.20 * w3
        t = clamp(0.5 + 0.32 * ripple + 0.18 * (n - 0.5))
        col = mix_rgb(deep_col, mid_col, t)

        # Horizontal stylized diorama wave arcs (periodic in u and v)
        wave_y = (v * 2.0 + 0.06 * math.sin(u * math.tau * 2.0 + phase)) % 1.0
        arc = math.exp(-((wave_y - 0.35) * 9.5) ** 2) * (0.5 + 0.5 * math.sin(u * math.tau * 2.0 + phase * 1.0))
        arc2 = math.exp(-((wave_y - 0.82) * 10.5) ** 2) * (0.5 + 0.5 * math.sin(u * math.tau * 2.0 + phase + 2.6))
        crest = clamp(arc * 0.65 + arc2 * 0.55)
        col = mix_rgb(col, crest_col, crest * 0.72)

        # Specular glint highlights
        glint = smoothstep(0.58, 0.92, crest)
        col = mix_rgb(col, spark_col, glint * 0.60)
        return col

    return render_tile(shade)


def make_swayed_flower(src_pix: bytearray, shift_px: float = 2.0) -> bytearray:
    """Create a subtle wind-swayed frame of an existing flower tile while keeping border pixels identical."""
    out = bytearray(W * H * 4)
    for y in range(H):
        for x in range(W):
            # Smoothly mask displacement to interior so borders stay 100% seamless
            u = (x + 0.5) / W
            v = (y + 0.5) / H
            edge_mask = (
                smoothstep(0.06, 0.18, u) * smoothstep(0.06, 0.18, 1.0 - u) *
                smoothstep(0.06, 0.18, v) * smoothstep(0.06, 0.18, 1.0 - v)
            )
            # Sway petals (bright/non-flat-grass pixels) more than grass base
            i = (y * W + x) * 4
            r0, g0, b0 = float(src_pix[i]), float(src_pix[i + 1]), float(src_pix[i + 2])
            # Gentle sinusoidal vertical sway profile
            dx = -shift_px * edge_mask * (0.65 + 0.35 * math.sin(v * math.pi))
            dy = 0.55 * edge_mask * math.sin(u * math.pi)
            sr, sg, sb = sample_bilinear(src_pix, x + dx, y + dy)
            # Blend smoothly
            w = edge_mask
            out[i + 0] = clamp_u8(lerp(r0, sr, w))
            out[i + 1] = clamp_u8(lerp(g0, sg, w))
            out[i + 2] = clamp_u8(lerp(b0, sb, w))
            out[i + 3] = 255
    return out


def make_ow_bush_cut(grass_pix: bytearray) -> bytearray:
    """Cut bush ground patch built seamlessly onto ow_grass.png."""
    soil_dark = (88.0, 62.0, 38.0)
    soil_mid = (122.0, 88.0, 52.0)
    soil_hi = (146.0, 110.0, 66.0)
    stem_dark = (52.0, 96.0, 36.0)
    stem_hi = (106.0, 158.0, 56.0)
    leaf_col = (84.0, 138.0, 48.0)

    def shade(u: float, v: float) -> tuple[float, float, float]:
        bg = sample_bilinear(grass_pix, u * W - 0.5, v * H - 0.5)
        dx = u - 0.50
        dy = (v - 0.54) * 1.12
        dist = math.hypot(dx, dy)
        ang = math.atan2(dy, dx)
        wobble = 0.035 * math.sin(ang * 5.0 + 0.7) + 0.020 * math.cos(ang * 3.0 - 1.2)
        d = dist + wobble

        # Soft grass ring shadow + cleared earth patch
        ring = smoothstep(0.37, 0.25, d)
        col = mix_rgb(bg, (bg[0] * 0.78, bg[1] * 0.80, bg[2] * 0.74), ring * 0.55)

        soil_mask = smoothstep(0.28, 0.19, d)
        if soil_mask > 0.001:
            n = periodic_noise(u, v, 8, seed=41)
            lit = clamp(0.55 - dx * 1.4 - dy * 1.4 + 0.28 * (n - 0.5))
            sc = mix_rgb(soil_dark, soil_mid, lit)
            sc = mix_rgb(sc, soil_hi, smoothstep(0.65, 0.95, lit) * 0.55)
            col = mix_rgb(col, sc, soil_mask)

        # Short cut stems / stubble cluster in the center
        stems = (
            (0.42, 0.53, -0.35, 0.12),
            (0.49, 0.56, 0.05, 0.14),
            (0.56, 0.52, 0.42, 0.12),
            (0.46, 0.46, -0.18, 0.10),
            (0.54, 0.47, 0.22, 0.10),
        )
        for sx, sy, tilt, length in stems:
            # Segment from (sx, sy) upward along tilt
            ex = sx + tilt * length
            ey = sy - length
            vx, vy = ex - sx, ey - sy
            l2 = vx * vx + vy * vy
            t = clamp(((u - sx) * vx + (v - sy) * vy) / l2)
            px, py = sx + t * vx, sy + t * vy
            sd = math.hypot(u - px, v - py)
            w_stem = lerp(0.028, 0.015, t)
            sm = smoothstep(w_stem + 0.010, w_stem - 0.004, sd)
            if sm > 0.001:
                st_c = mix_rgb(stem_dark, stem_hi, clamp(0.25 + 0.75 * t))
                col = mix_rgb(col, st_c, sm)

        # Two tiny snipped leaves resting on the edge
        for lx, ly, lr in ((0.30, 0.63, 0.048), (0.69, 0.42, 0.042), (0.66, 0.66, 0.040)):
            ld = math.hypot((u - lx) * 1.25, (v - ly) * 0.95)
            lm = smoothstep(lr + 0.010, lr - 0.006, ld)
            if lm > 0.001:
                lc = mix_rgb(stem_dark, leaf_col, smoothstep(-lr, lr, -(u - lx) - (v - ly)))
                col = mix_rgb(col, lc, lm * 0.90)

        return col

    return render_tile(shade)


def shade_pedestal_base(u: float, v: float, wood_pix: bytearray) -> tuple[float, float, float]:
    """Shared flat beveled stone pedestal resting cleanly on in_wood_floor.png."""
    bg = sample_bilinear(wood_pix, u * W - 0.5, v * H - 0.5)

    # Soft drop shadow under the stone slab (key light top-left -> shadow bottom-right)
    d_sh = sdf_rounded_box(u, v, 0.525, 0.535, 0.40, 0.40, 0.08)
    sh = smoothstep(0.06, -0.02, d_sh) * 0.42
    col = (bg[0] * (1.0 - sh), bg[1] * (1.0 - sh), bg[2] * (1.0 - sh))

    # Outer beveled stone slab
    d_outer = sdf_rounded_box(u, v, 0.50, 0.50, 0.39, 0.39, 0.08)
    outer_m = smoothstep(0.014, -0.010, d_outer)
    if outer_m > 0.001:
        n = periodic_noise(u, v, 8, seed=91)
        # Bevel lighting: top & left edges lighter, bottom & right darker
        bx = (u - 0.50) / 0.39
        by = (v - 0.50) / 0.39
        bevel_lit = clamp(0.55 - 0.32 * bx - 0.38 * by + 0.12 * (n - 0.5))
        rim_dark = (94.0, 86.0, 76.0)
        rim_hi = (182.0, 174.0, 160.0)
        stone = mix_rgb(rim_dark, rim_hi, bevel_lit)

        # Inner recessed flat stone top
        d_inner = sdf_rounded_box(u, v, 0.50, 0.49, 0.31, 0.31, 0.05)
        inner_m = smoothstep(0.015, -0.012, d_inner)
        top_dark = (128.0, 120.0, 108.0)
        top_hi = (168.0, 160.0, 146.0)
        top_lit = clamp(0.55 - 0.22 * (u - 0.5) - 0.26 * (v - 0.5) + 0.16 * (n - 0.5))
        top_stone = mix_rgb(top_dark, top_hi, top_lit)

        # Subtle center ring where pot rests
        cd = math.hypot(u - 0.50, v - 0.51)
        ring = math.exp(-((cd - 0.20) * 18.0) ** 2) * 0.14
        top_stone = (top_stone[0] * (1.0 - ring), top_stone[1] * (1.0 - ring), top_stone[2] * (1.0 - ring))

        stone = mix_rgb(stone, top_stone, inner_m)
        # Crisp dark outline around slab
        edge_ao = smoothstep(-0.025, 0.004, d_outer) * 0.35
        stone = (stone[0] * (1.0 - edge_ao), stone[1] * (1.0 - edge_ao), stone[2] * (1.0 - edge_ao))
        col = mix_rgb(col, stone, outer_m)

    return col


def make_in_pot_pedestal(wood_pix: bytearray) -> bytearray:
    return render_tile(lambda u, v: shade_pedestal_base(u, v, wood_pix))


def make_in_pot(wood_pix: bytearray) -> bytearray:
    """Glossy hand-painted terracotta pot standing cleanly on the stone pedestal."""
    terra_shadow = (98.0, 44.0, 26.0)
    terra_mid = (182.0, 92.0, 52.0)
    terra_hi = (232.0, 148.0, 92.0)
    terra_spec = (252.0, 214.0, 174.0)
    hollow_col = (44.0, 24.0, 16.0)

    def shade(u: float, v: float) -> tuple[float, float, float]:
        col = shade_pedestal_base(u, v, wood_pix)

        # Soft contact shadow beneath pot belly on pedestal
        sh_d = math.hypot((u - 0.52) / 0.33, (v - 0.62) / 0.26)
        sh = smoothstep(1.18, 0.72, sh_d) * 0.50
        col = (col[0] * (1.0 - sh), col[1] * (1.0 - sh), col[2] * (1.0 - sh))

        # Pot spherical/ovoid body
        bx = (u - 0.50) / 0.32
        by = (v - 0.54) / 0.31
        bd = math.hypot(bx, by)
        body_m = smoothstep(1.03, 0.96, bd)
        if body_m > 0.001:
            nz = math.sqrt(max(0.0, 1.0 - min(1.0, bx * bx + by * by)))
            # Top-left key light direction
            ndotl = clamp((-0.55 * bx - 0.55 * by + 0.65 * nz) * 0.85 + 0.28)
            pc = mix_rgb(terra_shadow, terra_mid, smoothstep(0.05, 0.65, ndotl))
            pc = mix_rgb(pc, terra_hi, smoothstep(0.55, 0.95, ndotl) * 0.85)
            # Subtle warm rim bounce on bottom-right
            spec = smoothstep(0.84, 0.98, ndotl)
            pc = mix_rgb(pc, terra_spec, spec * 0.45)
            # Decorative painted band around belly
            band = math.exp(-((v - 0.56) * 24.0) ** 2) * 0.22
            pc = mix_rgb(pc, (78.0, 38.0, 22.0), band)
            # Dark rim outline
            outline = smoothstep(0.86, 1.0, bd) * 0.42
            pc = (pc[0] * (1.0 - outline), pc[1] * (1.0 - outline), pc[2] * (1.0 - outline))
            col = mix_rgb(col, pc, body_m)

        # Rolled terracotta lip/rim at top
        rx = (u - 0.50) / 0.23
        ry = (v - 0.31) / 0.13
        rd = math.hypot(rx, ry)
        rim_m = smoothstep(1.05, 0.94, rd)
        if rim_m > 0.001:
            lit = clamp(0.62 - 0.45 * rx - 0.35 * ry)
            rc = mix_rgb(terra_shadow, terra_hi, lit)
            rc = mix_rgb(rc, terra_spec, smoothstep(0.75, 1.0, lit) * 0.38)
            col = mix_rgb(col, rc, rim_m)

        # Dark hollow opening inside lip
        hx = (u - 0.50) / 0.145
        hy = (v - 0.30) / 0.075
        hd = math.hypot(hx, hy)
        hol_m = smoothstep(1.06, 0.90, hd)
        if hol_m > 0.001:
            inner_wall = mix_rgb(hollow_col, terra_shadow, smoothstep(-0.8, 0.9, hy) * 0.45)
            col = mix_rgb(col, inner_wall, hol_m)

        return col

    return render_tile(shade)


def make_in_chest(wood_pix: bytearray, opened: bool) -> bytearray:
    """Warm oak & brass diorama treasure chest (closed or open) on in_wood_floor.png."""
    wood_dark = (92.0, 48.0, 24.0)
    wood_mid = (158.0, 86.0, 40.0)
    wood_hi = (206.0, 128.0, 64.0)
    brass_dark = (142.0, 102.0, 32.0)
    brass_mid = (218.0, 174.0, 62.0)
    brass_hi = (252.0, 232.0, 142.0)
    interior_dark = (42.0, 24.0, 18.0)
    interior_mid = (78.0, 44.0, 28.0)

    def shade(u: float, v: float) -> tuple[float, float, float]:
        bg = sample_bilinear(wood_pix, u * W - 0.5, v * H - 0.5)

        # Soft drop shadow on floor
        d_sh = sdf_rounded_box(u, v, 0.53, 0.56, 0.40, 0.36, 0.08)
        sh = smoothstep(0.06, -0.02, d_sh) * 0.46
        col = (bg[0] * (1.0 - sh), bg[1] * (1.0 - sh), bg[2] * (1.0 - sh))

        # Chest body box
        d_box = sdf_rounded_box(u, v, 0.50, 0.54, 0.39, 0.34, 0.06)
        box_m = smoothstep(0.015, -0.010, d_box)
        if box_m > 0.001:
            grain = periodic_noise(u * 0.5, v * 2.0, 8, seed=53)
            lit = clamp(0.58 - 0.32 * (u - 0.50) - 0.35 * (v - 0.50) + 0.14 * (grain - 0.5))
            wc = mix_rgb(wood_dark, wood_mid, smoothstep(0.1, 0.65, lit))
            wc = mix_rgb(wc, wood_hi, smoothstep(0.60, 0.95, lit) * 0.65)

            if not opened:
                # Domed top lid highlight & horizontal seam at v=0.49
                if v < 0.49:
                    dome = 1.0 - abs((v - 0.32) / 0.18)
                    wc = mix_rgb(wc, wood_hi, clamp(dome) * 0.38)
                seam = math.exp(-((v - 0.49) * 42.0) ** 2)
                wc = mix_rgb(wc, (48.0, 26.0, 14.0), seam * 0.85)
            else:
                # Open chest: top lid flipped back (v < 0.38), dark open cavity (0.38..0.64)
                d_cav = sdf_rounded_box(u, v, 0.50, 0.50, 0.30, 0.15, 0.03)
                cav_m = smoothstep(0.015, -0.010, d_cav)
                if cav_m > 0.001:
                    c_lit = clamp(0.2 + 0.6 * ((v - 0.35) / 0.30))
                    cc = mix_rgb(interior_dark, interior_mid, c_lit)
                    wc = mix_rgb(wc, cc, cav_m)
                # Lid rim back edge at v=0.28
                if v < 0.35:
                    lid_hi = clamp(1.0 - abs((v - 0.26) / 0.09))
                    wc = mix_rgb(wc, wood_hi, lid_hi * 0.35)

            # Vertical brass side bands (u near 0.18 and 0.82) & outer brass trim
            band_l = smoothstep(0.045, 0.028, abs(u - 0.18))
            band_r = smoothstep(0.045, 0.028, abs(u - 0.82))
            border_trim = smoothstep(-0.045, -0.012, d_box)
            brass_m = clamp(max(band_l, band_r, border_trim * 0.95))
            if brass_m > 0.001:
                b_lit = clamp(0.62 - 0.45 * (u - 0.5) - 0.40 * (v - 0.5))
                bc = mix_rgb(brass_dark, brass_mid, b_lit)
                bc = mix_rgb(bc, brass_hi, smoothstep(0.65, 0.98, b_lit) * 0.72)
                wc = mix_rgb(wc, bc, brass_m)

            # Center golden clasp / lock plate
            clasp_y = 0.50 if not opened else 0.67
            d_clasp = sdf_rounded_box(u, v, 0.50, clasp_y, 0.08, 0.075, 0.02)
            clasp_m = smoothstep(0.012, -0.008, d_clasp)
            if clasp_m > 0.001:
                c_lit = clamp(0.70 - 1.5 * (u - 0.50) - 1.2 * (v - clasp_y))
                cc = mix_rgb(brass_dark, brass_hi, c_lit)
                # Dark keyhole dot
                kh = smoothstep(0.028, 0.015, math.hypot(u - 0.50, v - (clasp_y + 0.01)))
                cc = mix_rgb(cc, (48.0, 30.0, 14.0), kh * 0.9)
                wc = mix_rgb(wc, cc, clasp_m)

            # Crisp dark outer outline
            out_ao = smoothstep(-0.025, 0.005, d_box) * 0.48
            wc = (wc[0] * (1.0 - out_ao), wc[1] * (1.0 - out_ao), wc[2] * (1.0 - out_ao))
            col = mix_rgb(col, wc, box_m)

        return col

    return render_tile(shade)


def make_torch_frame(frame_idx: int, wood_pix: bytearray) -> bytearray:
    """3-frame animated brazier torch with warm flickering flame."""
    iron_dark = (46.0, 44.0, 50.0)
    iron_mid = (86.0, 84.0, 92.0)
    iron_hi = (138.0, 136.0, 146.0)
    flame_outer = (224.0, 74.0, 18.0)
    flame_mid = (250.0, 162.0, 36.0)
    flame_core = (255.0, 246.0, 184.0)

    sway = (-0.035, 0.0, 0.038)[frame_idx % 3]
    stretch = (1.00, 1.10, 0.94)[frame_idx % 3]
    glow_boost = (1.00, 1.12, 0.95)[frame_idx % 3]

    def shade(u: float, v: float) -> tuple[float, float, float]:
        bg = sample_bilinear(wood_pix, u * W - 0.5, v * H - 0.5)
        # Warm radial firelight pool on floor around brazier
        fd = math.hypot(u - 0.50, v - 0.48)
        glow = math.exp(-(fd * fd) / 0.16) * 0.32 * glow_boost
        col = (
            clamp(bg[0] + 95.0 * glow, 0, 255),
            clamp(bg[1] + 52.0 * glow, 0, 255),
            clamp(bg[2] + 8.0 * glow, 0, 255),
        )

        # Iron brazier bowl & base
        bd = math.hypot((u - 0.50) / 0.30, (v - 0.62) / 0.25)
        bowl_m = smoothstep(1.05, 0.94, bd)
        if bowl_m > 0.001:
            lit = clamp(0.55 - 0.45 * (u - 0.50) - 0.40 * (v - 0.62))
            ic = mix_rgb(iron_dark, iron_mid, lit)
            ic = mix_rgb(ic, iron_hi, smoothstep(0.7, 1.0, lit) * 0.5)
            # Warm firelight reflection on upper rim of bowl
            rim_fire = smoothstep(0.68, 0.48, v) * 0.45
            ic = mix_rgb(ic, flame_outer, rim_fire)
            col = mix_rgb(col, ic, bowl_m)

        # Animated teardrop flame
        fx = (u - (0.50 + sway * smoothstep(0.55, 0.20, v))) / 0.22
        fy = (v - 0.44) / (0.28 * stretch)
        # Taper flame width toward the top tip
        taper = 1.0 + 0.65 * clamp(-fy, 0.0, 1.2)
        flame_d = math.hypot(fx * taper, fy)
        outer_m = smoothstep(1.08, 0.72, flame_d)
        if outer_m > 0.001:
            fc = mix_rgb(flame_outer, flame_mid, smoothstep(0.95, 0.40, flame_d))
            fc = mix_rgb(fc, flame_core, smoothstep(0.52, 0.14, math.hypot(fx * 1.1, (fy - 0.12) * 1.1)))
            col = mix_rgb(col, fc, outer_m)

        return col

    return render_tile(shade)


def make_dungeon_switch(pressed: bool) -> bytearray:
    """Dungeon floor pressure switch (raised up vs depressed down)."""
    stone_bg = (96.0, 98.0, 110.0)
    stone_hi = (128.0, 132.0, 146.0)
    stone_dark = (58.0, 60.0, 70.0)
    plate_up_hi = (206.0, 194.0, 162.0)
    plate_up_mid = (162.0, 150.0, 124.0)
    plate_up_dark = (108.0, 98.0, 80.0)
    plate_dn_hi = (132.0, 126.0, 114.0)
    plate_dn_dark = (84.0, 80.0, 74.0)
    gem_up = (232.0, 178.0, 58.0)
    gem_dn = (96.0, 188.0, 124.0)

    def shade(u: float, v: float) -> tuple[float, float, float]:
        n = periodic_noise(u, v, 8, seed=107)
        col = mix_rgb(stone_bg, stone_hi, clamp(0.45 + 0.30 * (n - 0.5) - 0.25 * (u + v - 1.0)))

        # Outer stone socket bezel
        d_sock = sdf_rounded_box(u, v, 0.50, 0.50, 0.42, 0.42, 0.06)
        sock_m = smoothstep(0.015, -0.010, d_sock)
        if sock_m > 0.001:
            col = mix_rgb(col, stone_dark, sock_m * 0.72)

        # Pressure plate (shifted up-left when raised, centered & recessed when pressed)
        cy = 0.46 if not pressed else 0.51
        if not pressed:
            # Drop shadow cast into socket below raised plate
            d_sh = sdf_rounded_box(u, v, 0.52, 0.54, 0.33, 0.33, 0.05)
            sh = smoothstep(0.04, -0.02, d_sh) * 0.58
            col = (col[0] * (1.0 - sh), col[1] * (1.0 - sh), col[2] * (1.0 - sh))

        d_plate = sdf_rounded_box(u, v, 0.50, cy, 0.33, 0.33, 0.05)
        plate_m = smoothstep(0.014, -0.010, d_plate)
        if plate_m > 0.001:
            lit = clamp(0.55 - 0.38 * (u - 0.50) - 0.42 * (v - cy) + 0.14 * (n - 0.5))
            if not pressed:
                pc = mix_rgb(plate_up_dark, plate_up_mid, smoothstep(0.1, 0.6, lit))
                pc = mix_rgb(pc, plate_up_hi, smoothstep(0.55, 0.95, lit) * 0.85)
            else:
                pc = mix_rgb(plate_dn_dark, plate_dn_hi, lit)
                # Recessed inner top shadow
                inset = smoothstep(-0.08, 0.0, d_plate) * 0.38
                pc = (pc[0] * (1.0 - inset), pc[1] * (1.0 - inset), pc[2] * (1.0 - inset))

            # Center diamond emblem (amber when up, emerald when pressed)
            dd = abs(u - 0.50) + abs(v - cy)
            em_m = smoothstep(0.15, 0.12, dd)
            if em_m > 0.001:
                ec = gem_dn if pressed else gem_up
                e_lit = clamp(0.65 - 1.4 * (u - 0.50) - 1.4 * (v - cy))
                ec = mix_rgb((ec[0] * 0.65, ec[1] * 0.65, ec[2] * 0.65),
                             (min(255.0, ec[0] * 1.2), min(255.0, ec[1] * 1.2), min(255.0, ec[2] * 1.2)),
                             e_lit)
                pc = mix_rgb(pc, ec, em_m)

            col = mix_rgb(col, pc, plate_m)

        return col

    return render_tile(shade)


def main() -> int:
    _, _, grass_pix = v.decode_rgba_png(PACK_DIR / "tiles/overworld/ow_grass.png")
    _, _, flower_pix = v.decode_rgba_png(PACK_DIR / "tiles/overworld/ow_grass_flower.png")
    _, _, flowers2_pix = v.decode_rgba_png(PACK_DIR / "tiles/overworld/ow_grass_flowers2.png")
    _, _, wood_pix = v.decode_rgba_png(PACK_DIR / "tiles/indoor/in_wood_floor.png")

    # Overworld dynamic & animated tiles
    write_rgba_png(PACK_DIR / "tiles/overworld/ow_bush_cut.png", W, H, make_ow_bush_cut(grass_pix))
    write_rgba_png(PACK_DIR / "tiles/overworld/ow_grass_flower_f1.png", W, H, make_swayed_flower(flower_pix, 2.0))
    write_rgba_png(PACK_DIR / "tiles/overworld/ow_grass_flowers2_f1.png", W, H, make_swayed_flower(flowers2_pix, 2.0))

    for idx in range(4):
        suffix = "" if idx == 0 else f"_f{idx}"
        write_rgba_png(PACK_DIR / f"tiles/overworld/ow_water{suffix}.png", W, H, make_water_frame(idx, 4, shallow=False))
        write_rgba_png(PACK_DIR / f"tiles/overworld/ow_water_shallow{suffix}.png", W, H, make_water_frame(idx, 4, shallow=True))

    # Indoor dynamic props & animated torch
    write_rgba_png(PACK_DIR / "tiles/indoor/in_pot_pedestal.png", W, H, make_in_pot_pedestal(wood_pix))
    write_rgba_png(PACK_DIR / "tiles/indoor/in_pot.png", W, H, make_in_pot(wood_pix))
    write_rgba_png(PACK_DIR / "tiles/indoor/in_chest_closed.png", W, H, make_in_chest(wood_pix, opened=False))
    write_rgba_png(PACK_DIR / "tiles/indoor/in_chest_open.png", W, H, make_in_chest(wood_pix, opened=True))
    for idx in range(3):
        suffix = "" if idx == 0 else f"_f{idx}"
        write_rgba_png(PACK_DIR / f"tiles/indoor/in_torch_lit{suffix}.png", W, H, make_torch_frame(idx, wood_pix))

    # Dungeon floor switches
    write_rgba_png(PACK_DIR / "tiles/dungeon/dungeon_switch_up.png", W, H, make_dungeon_switch(pressed=False))
    write_rgba_png(PACK_DIR / "tiles/dungeon/dungeon_switch_down.png", W, H, make_dungeon_switch(pressed=True))

    print("Generated all dynamic prop and animated HD tiles successfully.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
