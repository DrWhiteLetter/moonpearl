#!/usr/bin/env python3
"""
Generate 4x Scale2x-smoothed common HD sprite sheets (512x128 RGBA PNGs,
16x4 grid of 32x32 tiles) for Moon Pearl's HD pack directly from
zelda3_assets.dat, and register them in assets/hd-pack/manifest.json.

Each sheet is upscaled 1x (128x32) -> 2x (256x64) -> 4x (512x128) on its exact
SNES 3bpp index grid using AdvMAME2x (Scale2x), then mapped to its canonical
opaque 7-color palette with transparent index 0 -> (0, 0, 0, 0) (zero alpha
halos). Distinct canonical RGB triplets per index 1..7 allow the native GLES
loader to recover exact SNES CGRAM indices for dynamic runtime palette support
(e.g. green/blue/red soldiers, green/blue/red rupees, hearts, damage flashes)
while keeping every PNG a standard, viewable, artist-editable 4x RGBA sheet.
"""

from __future__ import annotations

import argparse
import json
from pathlib import Path
import struct
import sys
import zlib

SCRIPTS_DIR = Path(__file__).resolve().parent
if str(SCRIPTS_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPTS_DIR))

import hd_export_assets as exporter

# (spr_gfx_id, id/stem, pal_base, pal_subidx, high_3bit)
COMMON_SPRITE_SPECS: list[tuple[int, str, int, int, bool]] = [
    # Drops & effects (hearts, rupees, keys, bombs, arrows, bush leaves, pot shards)
    (0,  "spr_000_items_weapons",       4, 0, True),
    (1,  "spr_001_ow_drops_bushes_lw",  4, 0, True),
    (6,  "spr_006_drops_bushes_a",      4, 0, False),
    (7,  "spr_007_drops_bushes_b",      3, 0, False),
    # Soldiers (green/blue/red guards & soldiers)
    (19, "spr_019_green_knife_guard",   3, 0, False),
    (70, "spr_070_red_knight",          1, 0, False),
    (72, "spr_072_palace_guard",        2, 0, False),
    (73, "spr_073_soldier_bodies",      2, 0, False),
    # Villagers & Uncle
    (71, "spr_071_uncle_priest_knights", 4, 0, False),
    (74, "spr_074_villagers_kakariko",  4, 0, False),
    (80, "spr_080_old_woman_villagers", 3, 0, False),
    (81, "spr_081_uncle_house",         4, 0, False),
]


def scale2x_indices(grid: list[int], w: int, h: int) -> tuple[int, int, list[int]]:
    """AdvMAME2x (Scale2x) on a 2D palette-index grid (0 = transparent outside)."""
    ow, oh = w * 2, h * 2
    out = [0] * (ow * oh)
    for y in range(h):
        row = y * w
        row_u = (y - 1) * w if y > 0 else -1
        row_d = (y + 1) * w if y + 1 < h else -1
        oy0 = (y * 2) * ow
        oy1 = (y * 2 + 1) * ow
        for x in range(w):
            e = grid[row + x]
            b = grid[row_u + x] if row_u >= 0 else 0
            h_px = grid[row_d + x] if row_d >= 0 else 0
            d = grid[row + x - 1] if x > 0 else 0
            f = grid[row + x + 1] if x + 1 < w else 0
            if b != h_px and d != f:
                e0 = d if d == b else e
                e1 = f if b == f else e
                e2 = d if d == h_px else e
                e3 = f if h_px == f else e
            else:
                e0 = e1 = e2 = e3 = e
            ox = x * 2
            out[oy0 + ox] = e0
            out[oy0 + ox + 1] = e1
            out[oy1 + ox] = e2
            out[oy1 + ox + 1] = e3
    return ow, oh, out


def tiles_to_index_grid(tiles: list[list[int]], cols: int = 16) -> tuple[int, int, list[int]]:
    rows = (len(tiles) + cols - 1) // cols
    w, h = cols * 8, rows * 8
    grid = [0] * (w * h)
    for idx, tile in enumerate(tiles):
        tx = (idx % cols) * 8
        ty = (idx // cols) * 8
        for py in range(8):
            dst = (ty + py) * w + tx
            src = py * 8
            grid[dst:dst + 8] = tile[src:src + 8]
    return w, h, grid


def deduplicate_palette_7(pal_rgba: list[tuple[int, int, int, int]]) -> list[tuple[int, int, int, int]]:
    """Ensure indices 1..7 have unique RGB triplets so index recovery is exact."""
    out = [pal_rgba[0]]
    seen: set[tuple[int, int, int]] = set()
    for i in range(1, 8):
        r, g, b, a = pal_rgba[i]
        rgb = (r, g, b)
        while rgb in seen:
            # Nudge blue channel by +/-1 (imperceptible) to keep 1..7 invertible.
            b = (b + 1) if b < 255 else (b - 1)
            rgb = (r, g, b)
        seen.add(rgb)
        out.append((r, g, b, 255))
    return out


def write_rgba_png(path: Path, w: int, h: int, rgba: bytes | bytearray) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    raw_rows = [b"\x00" + bytes(rgba[y * w * 4:(y + 1) * w * 4]) for y in range(h)]

    def chunk(tag: bytes, data: bytes) -> bytes:
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)

    ihdr = struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0)
    idat = zlib.compress(b"".join(raw_rows), 9)
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", ihdr) + chunk(b"IDAT", idat) + chunk(b"IEND", b""))


def main(argv: list[str] | None = None) -> int:
    repo_root = SCRIPTS_DIR.parent
    parser = argparse.ArgumentParser(description="Generate 4x Scale2x common HD sprite sheets.")
    parser.add_argument(
        "--assets",
        type=Path,
        default=repo_root.parent / "zelda3_assets.dat",
        help="Path to zelda3_assets.dat",
    )
    parser.add_argument(
        "--pack",
        type=Path,
        default=repo_root / "app/src/main/assets/hd-pack",
        help="Path to hd-pack directory",
    )
    parser.add_argument(
        "--print-c-table",
        action="store_true",
        help="Print C initializer table for hd_sprite_layer.c",
    )
    args = parser.parse_args(argv)

    assets = exporter.ZeldaAssets(args.assets.read_bytes())
    manifest_path = args.pack / "manifest.json"
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))

    # Keep non-common sprite entries (e.g. link_core) intact.
    common_ids = {stem for _, stem, _, _, _ in COMMON_SPRITE_SPECS}
    sprites = [s for s in manifest.get("sprites", []) if s.get("id") not in common_ids]

    c_rows: list[str] = []
    for spr_id, stem, pal_base, pal_subidx, high_3bit in COMMON_SPRITE_SPECS:
        raw = assets.get_spr_sheet_raw(spr_id)
        _, _, tiles = exporter.decode_tileset_grid(raw, bpp=3, cols=16)
        w1, h1, grid1 = tiles_to_index_grid(tiles, cols=16)
        w2, h2, grid2 = scale2x_indices(grid1, w1, h1)
        w4, h4, grid4 = scale2x_indices(grid2, w2, h2)
        assert (w4, h4) == (512, 128), f"unexpected size {w4}x{h4} for {stem}"

        pal_raw = exporter.get_sprite_palette_7(assets, pal_base=pal_base, high_3bit=high_3bit, pal_subidx=pal_subidx)
        pal = deduplicate_palette_7(pal_raw)

        rgba = bytearray(w4 * h4 * 4)
        for i, idx in enumerate(grid4):
            r, g, b, a = pal[idx]
            off = i * 4
            rgba[off] = r
            rgba[off + 1] = g
            rgba[off + 2] = b
            rgba[off + 3] = a

        rel_path = f"sprites/common/{stem}.png"
        write_rgba_png(args.pack / rel_path, w4, h4, rgba)

        sprites.append({
            "id": stem,
            "path": rel_path,
            "spr_gfx_id": spr_id,
            "high_3bit": high_3bit,
            "cols": 16,
            "rows": 4,
            "cell_size": [32, 32],
            "alpha_cutout": True,
        })

        rgb_init = ", ".join(f"{{{pal[i][0]}, {pal[i][1]}, {pal[i][2]}}}" for i in range(1, 8))
        c_rows.append(
            f'  {{{spr_id}, {str(high_3bit).lower()}, "hd-pack/{rel_path}", {{{rgb_init}}}}},'
        )
        print(f"Generated {rel_path} ({w4}x{h4}, spr_gfx_id={spr_id}, high_3bit={high_3bit})")

    manifest["sprites"] = sprites
    manifest_path.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"Updated {manifest_path} ({len(sprites)} total sprite sheets)")

    if args.print_c_table:
        print("\n// Generated C table:")
        for row in c_rows:
            print(row)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
