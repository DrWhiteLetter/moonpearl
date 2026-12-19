#!/usr/bin/env python3
"""
Pack BOTH complete Link's House exterior (Overworld 0x2C, 22x18 -> 115 unique Map16 tiles)
AND complete Link's House interior (Room 0x104, 14x11 -> 150 static room tiles + 4 dynamic prop tiles)
into moonpearl/app/src/main/assets/hd-pack/manifest.json.
"""

import argparse
import json
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import hd_export_assets as ex
import hd_tile_pipeline as pipe

PACK = ROOT / "app/src/main/assets/hd-pack"
DEFAULT_META_PATH = ROOT / "build/hd-tile-pilot/input/ow_0x2c_yard_meta.json"
DEFAULT_ASSETS_DAT = ROOT.parent / "zelda3_assets.dat"


def blend_prop_over_tile(bg_tile, prop_tile):
    out = bytearray(bg_tile)
    for i in range(0, 64 * 64 * 4, 4):
        a = prop_tile[i + 3] / 255.0
        if a > 0.004:
            ia = 1.0 - a
            out[i]     = int(round(out[i] * ia + prop_tile[i] * a))
            out[i + 1] = int(round(out[i + 1] * ia + prop_tile[i + 1] * a))
            out[i + 2] = int(round(out[i + 2] * ia + prop_tile[i + 2] * a))
            out[i + 3] = 255
    return out


def main():
    ap = argparse.ArgumentParser(description="Slice complete 0x2C exterior and 0x104 interior HD sheets into hd-pack")
    ap.add_argument("--meta", type=Path, default=DEFAULT_META_PATH)
    ap.add_argument("--assets", type=Path, default=DEFAULT_ASSETS_DAT)
    ap.add_argument("--yard-hd", type=Path, required=True, help="HD Link's House exterior (0x2C) image")
    ap.add_argument("--room-png", type=Path, required=True, help="896x704 HD Link's House interior (0x104) PNG")
    ap.add_argument("--props-png", type=Path, required=True, help="320x64 HD Link's House props PNG")
    args = ap.parse_args()

    meta = json.loads(args.meta.read_text())
    cols, rows = meta["cols"], meta["rows"]  # 22 x 18
    tw, th = cols * 64, rows * 64            # 1408 x 1152
    grid = meta["grid"]

    sw, sh, raw = pipe.load_image_any(args.yard_hd)
    hd_lin = pipe.resize_bilinear(raw, sw, sh, tw, th)

    # Piecewise-linear Y landmark snap (4:3 -> 22:18) verified pixel-locked in ow_0x2c_alignment_overlay.png
    dst_ys = [0.0, 256.0, 640.0, 864.0, 1088.0, 1152.0]
    src_ys = [0.0, 268.0, 662.0, 896.0, 1102.0, 1152.0]
    def map_y(y):
        for k in range(len(dst_ys) - 1):
            if y <= dst_ys[k + 1]:
                t = (y - dst_ys[k]) / max(1e-6, dst_ys[k + 1] - dst_ys[k])
                return src_ys[k] + t * (src_ys[k + 1] - src_ys[k])
        return float(th - 1)

    hd_buf = bytearray(tw * th * 4)
    for y in range(th):
        sy = max(0.0, min(th - 1.001, map_y(float(y))))
        y0 = int(sy); y1 = min(th - 1, y0 + 1); ty = sy - y0
        r0 = y0 * tw * 4; r1 = y1 * tw * 4; rd = y * tw * 4
        for x in range(tw * 4):
            hd_buf[rd + x] = int(round(hd_lin[r0 + x] * (1.0 - ty) + hd_lin[r1 + x] * ty))

    assets = ex.ZeldaAssets(args.assets.read_bytes())
    raw_m16 = assets.get_bytes(ex.ASSET_MAP16_TO_MAP8)
    m16_words = struct.unpack("<" + "H" * (len(raw_m16) // 2), raw_m16)

    # Pick the cleanest occurrence for each unique map16_id:
    # for repeating grass/dirt tiles, strongly prefer cells surrounded by identical neighbors
    # so zero house wall, fence, bush, or cliff edges ever bleed into plain grass/dirt!
    occ = {}
    for r in range(rows):
        for c in range(cols):
            m16 = grid[r][c]
            same_n = 0
            for dr, dc in ((-1, 0), (1, 0), (0, -1), (0, 1)):
                nr, nc = r + dr, c + dc
                if 0 <= nr < rows and 0 <= nc < cols and grid[nr][nc] == m16:
                    same_n += 1
            # Lower score is better: prioritize max identical neighbors (especially for grass 52 & dirt)
            score = (-same_n * 100.0) + abs(c - cols * 0.5) + abs(r - rows * 0.5)
            if m16 not in occ or score < occ[m16][0]:
                occ[m16] = (score, c, r)

    man_path = PACK / "manifest.json"
    man = json.loads(man_path.read_text())
    man["max_atlas_dimension"] = 2048
    man["max_total_decoded_bytes"] = 33554432  # 32 MB

    # Keep dungeon entries + animated ow_water / ow_water_shallow / ow_bush_cut + indoor dynamic props
    keep_ow_ids = {"ow_bush_cut", "ow_water", "ow_water_shallow"}
    keep_in_ids = {"in_pot", "in_pot_pedestal", "in_chest_closed", "in_chest_open", "in_torch_lit"}
    new_tiles = [
        t for t in man["terrain_tiles"]
        if (t.get("scene_group") == "dungeon")
        or (t.get("scene_group") == "overworld_lightworld" and t.get("id") in keep_ow_ids)
        or (t.get("scene_group") == "indoor_links_house" and t.get("id") in keep_in_ids)
    ]
    used_ow_m16 = set()
    for t in new_tiles:
        if t.get("scene_group") == "overworld_lightworld":
            used_ow_m16.update(t.get("map16_ids", []))

    ow_dir = PACK / "tiles/overworld"
    in_dir = PACK / "tiles/indoor"
    ow_dir.mkdir(parents=True, exist_ok=True)
    in_dir.mkdir(parents=True, exist_ok=True)

    # 1) Pack all 115 Overworld 0x2C tiles
    canonical_names = {52: "ow_grass", 54: "ow_bush", 198: "ow_dirt"}
    repeatable_m16 = {52, 137, 198, 214}
    flower_m16 = {225, 226}

    if 52 in occ:
        _, gc, gr = occ[52]
        plain_grass = pipe.make_tile_seamless(pipe.extract_tile(hd_buf, tw, gc, gr, 64), 64, band=4)
        cut_path = ow_dir / "ow_bush_cut.png"
        if cut_path.exists():
            _, _, old_cut = pipe.read_png(cut_path)
            new_cut = bytearray(plain_grass)
            for y in range(64):
                for x in range(64):
                    d = ((x - 31.5) ** 2 + (y - 33.0) ** 2) ** 0.5
                    if d < 18.0:
                        i = (y * 64 + x) * 4
                        r, g, b = old_cut[i], old_cut[i + 1], old_cut[i + 2]
                        if g < 130 or r < 70:
                            a = max(0.0, min(1.0, (18.0 - d) / 6.0))
                            new_cut[i]     = int(round(new_cut[i] * (1 - a) + r * a))
                            new_cut[i + 1] = int(round(new_cut[i + 1] * (1 - a) + g * a))
                            new_cut[i + 2] = int(round(new_cut[i + 2] * (1 - a) + b * a))
            pipe.write_png(cut_path, 64, 64, new_cut)

    ow_count = 0
    for m16 in sorted(occ.keys()):
        if m16 in used_ow_m16:
            continue
        _, c, r = occ[m16]
        tile = pipe.extract_tile(hd_buf, tw, c, r, 64)
        is_rep = m16 in repeatable_m16
        if is_rep:
            tile = pipe.make_tile_seamless(tile, 64, band=4)
        tid = canonical_names.get(m16, f"ow_m16_{m16:04d}")
        rel_file = f"tiles/overworld/{tid}.png"
        pipe.write_png(PACK / rel_file, 64, 64, tile)
        w0, w1, w2, w3 = m16_words[m16 * 4 : m16 * 4 + 4]
        entry = {
            "id": tid,
            "file": rel_file,
            "scene_group": "overworld_lightworld",
            "map16_ids": [m16],
            "map8_words": [f"0x{w0:04x}", f"0x{w1:04x}", f"0x{w2:04x}", f"0x{w3:04x}"],
            "repeatable": is_rep,
            "alpha_cutout": False,
        }
        if m16 in flower_m16:
            entry["anim_kind"] = "flower"
            entry["anim_period"] = 24
        new_tiles.append(entry)
        ow_count += 1

    # 2) Pack all 14x11 Link's House interior (0x104) tiles from verified room + props PNGs
    rw, rh, v5_room = pipe.read_png(args.room_png)
    pw, ph, v5_props = pipe.read_png(args.props_png)
    assert rw == 896 and rh == 704, f"Expected 896x704 v5_room, got {rw}x{rh}"
    assert pw == 320 and ph == 64, f"Expected 320x64 v5_props, got {pw}x{ph}"

    # Update dynamic prop tiles (in_pot, in_pot_pedestal, in_chest_closed, in_chest_open)
    # directly from v5_room + v5_props at exact pixel offsets (pots at x=96,y=96; chest at x=704,y=448)!
    def extract_rect(buf, bw, x0, y0, size=64):
        out = bytearray(size * size * 4)
        for y in range(size):
            si = ((y0 + y) * bw + x0) * 4
            out[y * size * 4:(y + 1) * size * 4] = buf[si:si + size * 4]
        return out

    pedestal_tile = extract_rect(v5_room, rw, 96, 96, 64)
    pot_overlay = pipe.extract_tile(v5_props, pw, 0, 0, 64)
    pot_on_ped = blend_prop_over_tile(pedestal_tile, pot_overlay)
    chest_bg = extract_rect(v5_room, rw, 704, 448, 64)
    chest_closed = blend_prop_over_tile(chest_bg, pipe.extract_tile(v5_props, pw, 3, 0, 64))
    chest_open = blend_prop_over_tile(chest_bg, pipe.extract_tile(v5_props, pw, 4, 0, 64))

    pipe.write_png(in_dir / "in_pot_pedestal.png", 64, 64, pedestal_tile)
    pipe.write_png(in_dir / "in_pot.png", 64, 64, pot_on_ped)
    pipe.write_png(in_dir / "in_chest_closed.png", 64, 64, chest_closed)
    pipe.write_png(in_dir / "in_chest_open.png", 64, 64, chest_open)

    # Slice all 14x11 static cells of v5_room.png mapped by deterministic room-cell ID (10000 + r*14 + c)
    # Note: pot cells (c=1, r=1..3 -> y=96..288 -> actually 96/64=1.5! Wait: 96/64 is 1.5!)
    # Check exact pixel offset: room 0x104 is 224x176 = 14x11 16x16 tiles starting at (tx=34, ty=40) -> (272, 320).
    # In v5_room.png (896x704): (0,0) = SNES (272,320) -> 64px tile (c,r) covers [c*64..(c+1)*64, r*64..(r+1)*64].
    in_count = 0
    for r in range(11):
        for c in range(14):
            tile = pipe.extract_tile(v5_room, rw, c, r, 64)
            rel_file = f"tiles/indoor/in_104_r{r:02d}_c{c:02d}.png"
            pipe.write_png(PACK / rel_file, 64, 64, tile)
            cell_id = 10000 + r * 14 + c
            new_tiles.append({
                "id": f"in_104_r{r:02d}_c{c:02d}",
                "file": rel_file,
                "scene_group": "indoor_links_house",
                "map16_ids": [cell_id],
                "map8_words": ["0x0000", "0x0000", "0x0000", "0x0000"],
                "repeatable": False,
                "alpha_cutout": False,
            })
            in_count += 1

    man["terrain_tiles"] = new_tiles
    man_path.write_text(json.dumps(man, indent=2) + "\n")
    print(f"Packed {ow_count} Overworld 0x2C tiles + {in_count} Indoor 0x104 tiles; total manifest terrain_tiles = {len(new_tiles)}")


if __name__ == "__main__":
    main()
