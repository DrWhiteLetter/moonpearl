#!/usr/bin/env python3
"""Unit and integration tests for `hd_export_assets.py`."""

from __future__ import annotations

import json
import re
import struct
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import hd_export_assets as exp


def _build_synthetic_assets(slices_by_idx: dict[int, bytes] | None = None) -> bytes:
    slices = [b""] * exp.NUM_ASSETS
    if slices_by_idx:
        for idx, payload in slices_by_idx.items():
            slices[idx] = payload
    header = bytearray(88 + exp.NUM_ASSETS * 4)
    header[0:48] = exp.ASSETS_SIG
    struct.pack_into("<II", header, 80, exp.NUM_ASSETS, 0)
    body = bytearray()
    for i, payload in enumerate(slices):
        struct.pack_into("<I", header, 88 + i * 4, len(payload))
        while len(body) % 4 != 0:
            body.append(0)
        body.extend(payload)
    return bytes(header) + bytes(body)


def _pack_memblk_16(items: list[bytes]) -> bytes:
    offs = []
    cur = 0
    for item in items[:-1]:
        cur += len(item)
        offs.append(cur)
    return b"".join(struct.pack("<H", o) for o in offs) + b"".join(items) + struct.pack("<H", len(items) - 1)


def _pack_memblk_32(items: list[bytes]) -> bytes:
    offs = []
    cur = 0
    for item in items[:-1]:
        cur += len(item)
        offs.append(cur)
    return b"".join(struct.pack("<I", o) for o in offs) + b"".join(items) + struct.pack("<H", 8192 + len(items) - 1)


class HdExportAssetsUnitTests(unittest.TestCase):
    def test_overworld_theme_indices_match_engine(self) -> None:
        source = Path(__file__).resolve().parents[1] / "external/zelda3/src/load_gfx.c"
        if not source.is_file():
            self.skipTest("zelda3 submodule unavailable")
        table = source.read_text().split("kAuxTilesets[", 1)[1].split("};", 1)[0]
        rows = re.findall(r"\{([^{}]+)\}", table)
        for index, packs in exp.K_AUX_TILESETS.items():
            with self.subTest(index=index):
                self.assertEqual(packs, tuple(map(int, re.findall(r"\d+", rows[index]))))

    def test_asset_header_and_memblk_parsing(self) -> None:
        m16 = _pack_memblk_16([b"alpha", b"beta", b"gamma"])
        m32 = _pack_memblk_32([b"one", b"two", b"three", b"four"])
        raw = _build_synthetic_assets({0: m16, 1: m32})
        assets = exp.ZeldaAssets(raw)
        self.assertEqual(assets.find_in_asset(0, 0), b"alpha")
        self.assertEqual(assets.find_in_asset(0, 2), b"gamma")
        self.assertEqual(assets.find_in_asset(1, 0), b"one")
        self.assertEqual(assets.find_in_asset(1, 3), b"four")
        self.assertEqual(exp.count_memblk_entries(m16), 3)
        self.assertEqual(exp.count_memblk_entries(m32), 4)

        bad = bytearray(raw)
        bad[0] = ord("X")
        with self.assertRaises(ValueError):
            exp.ZeldaAssets(bytes(bad))

    def test_snes_decompression_all_ops(self) -> None:
        # literal(3): [0x02, 10, 20, 30]
        # memset(4): [0x23, 0xAA]
        # memset16(5): [0x44, 0x11, 0x22] -> 11,22,11,22,11
        # incr(3): [0x62, 0xFE] -> FE, FF, 00
        # copy LE(3 from offs 0): [0x82, 0x00, 0x00] -> 10, 20, 30
        # extended literal(2): [0xE0, 0x01, 0x77, 0x88]
        # end: [0xFF]
        stream = bytes([
            0x02, 10, 20, 30,
            0x23, 0xAA,
            0x44, 0x11, 0x22,
            0x62, 0xFE,
            0x82, 0x00, 0x00,
            0xE0, 0x01, 0x77, 0x88,
            0xFF,
        ])
        expected = bytes([
            10, 20, 30,
            0xAA, 0xAA, 0xAA, 0xAA,
            0x11, 0x22, 0x11, 0x22, 0x11,
            0xFE, 0xFF, 0x00,
            10, 20, 30,
            0x77, 0x88,
        ])
        self.assertEqual(exp.decompress_snes(stream, offset_is_be=False), expected)

        # Big-endian copy offset test: copy 3 from offset 1 (0x0001 BE)
        stream_be = bytes([0x02, 1, 2, 3, 0x82, 0x00, 0x01, 0xFF])
        self.assertEqual(exp.decompress_snes(stream_be, offset_is_be=True), bytes([1, 2, 3, 2, 3, 2]))

    def test_planar_tile_decoding_2bpp_3bpp_4bpp(self) -> None:
        # 2bpp row 0: px 0..7 = 0,1,2,3,0,1,2,3 -> d0=0x55 (01010101), d1=0x33 (00110011)
        tile_2bpp = bytes([0x55, 0x33] + [0] * 14)
        px2 = exp.decode_tile_2bpp(tile_2bpp, 0)
        self.assertEqual(px2[:8], [0, 1, 2, 3, 0, 1, 2, 3])
        self.assertEqual(px2[8:], [0] * 56)

        # 3bpp row 0: px 0..7 = 0..7 -> bit0=0x55, bit1=0x33, bit2=0x0F
        tile_3bpp = bytearray(24)
        tile_3bpp[0] = 0x55
        tile_3bpp[1] = 0x33
        tile_3bpp[16] = 0x0F
        px3 = exp.decode_tile_3bpp(bytes(tile_3bpp), 0)
        self.assertEqual(px3[:8], [0, 1, 2, 3, 4, 5, 6, 7])

        # 4bpp row 0: px 0..7 = 8..15 -> bit0=0x55, bit1=0x33, bit2=0x0F, bit3=0xFF
        tile_4bpp = bytearray(32)
        tile_4bpp[0] = 0x55
        tile_4bpp[1] = 0x33
        tile_4bpp[16] = 0x0F
        tile_4bpp[17] = 0xFF
        px4 = exp.decode_tile_4bpp(bytes(tile_4bpp), 0)
        self.assertEqual(px4[:8], [8, 9, 10, 11, 12, 13, 14, 15])

    def test_bgr555_conversion(self) -> None:
        self.assertEqual(exp.bgr555_to_rgb(0x0000), (0, 0, 0))
        self.assertEqual(exp.bgr555_to_rgb(0x7FFF), (255, 255, 255))
        self.assertEqual(exp.bgr555_to_rgb(0x001F), (255, 0, 0))
        self.assertEqual(exp.bgr555_to_rgb(0x03E0), (0, 255, 0))
        self.assertEqual(exp.bgr555_to_rgb(0x7C00), (0, 0, 255))

    def test_scale_4x_and_png_roundtrip(self) -> None:
        rgba = bytes([
            255, 0, 0, 255,   0, 255, 0, 128,
            0, 0, 255, 255,   0, 0, 0, 0,
        ])
        sw, sh, scaled = exp.scale_rgba_nearest(2, 2, rgba, 4)
        self.assertEqual((sw, sh), (8, 8))
        self.assertEqual(len(scaled), 8 * 8 * 4)
        # Top-left 4x4 block must all be red
        for y in range(4):
            for x in range(4):
                off = (y * 8 + x) * 4
                self.assertEqual(tuple(scaled[off : off + 4]), (255, 0, 0, 255))
        # Bottom-right 4x4 block must all be transparent
        for y in range(4, 8):
            for x in range(4, 8):
                off = (y * 8 + x) * 4
                self.assertEqual(tuple(scaled[off : off + 4]), (0, 0, 0, 0))

        png_bytes = exp.encode_rgba_png(sw, sh, scaled)
        rw, rh, r_rgba = exp.decode_rgba_png(png_bytes)
        self.assertEqual((rw, rh), (8, 8))
        self.assertEqual(r_rgba, scaled)


class HdExportAssetsIntegrationTests(unittest.TestCase):
    def test_smoke_export_real_assets(self) -> None:
        repo_assets = Path(__file__).resolve().parents[2] / "zelda3_assets.dat"
        if not repo_assets.is_file():
            self.skipTest(f"Missing {repo_assets}")

        with tempfile.TemporaryDirectory() as tmpdir:
            out_dir = Path(tmpdir) / "export"
            catalog = exp.export_all(repo_assets, out_dir, scales=(1, 4))
            self.assertGreaterEqual(catalog["entry_count"], 140)
            cat_file = out_dir / "catalog.json"
            self.assertTrue(cat_file.is_file())
            parsed = json.loads(cat_file.read_text(encoding="utf-8"))
            self.assertEqual(parsed["entry_count"], catalog["entry_count"])

            categories = {e["category"] for e in parsed["entries"]}
            for expected_cat in (
                "bg-tilesets/raw",
                "bg-tilesets/scenes",
                "map16-samples",
                "sprites/link",
                "sprites/common",
                "hud",
            ):
                self.assertIn(expected_cat, categories)

            # Verify key files exist in both 1x and 4x and pass PNG decode + scale checks
            key_checks = [
                ("sprites/link/link_green_tunic.png", (128, 448), True),
                ("hud/hud_icons.png", (128, 192), True),
                ("hud/font_de.png", (128, 128), True),
                ("hud/font_en.png", (128, 128), True),
                ("map16-samples/overworld_grass_path_trees.png", (256, 256), False),
                ("map16-samples/links_house_indoor.png", (128, 64), False),
                ("map16-samples/dungeon_walls_floor.png", (128, 64), False),
            ]
            for rel, (w1, h1), expect_transparent in key_checks:
                p1 = out_dir / "1x" / rel
                p4 = out_dir / "4x" / rel
                self.assertTrue(p1.is_file(), f"Missing {p1}")
                self.assertTrue(p4.is_file(), f"Missing {p4}")
                rw1, rh1, px1 = exp.decode_rgba_png(p1.read_bytes())
                rw4, rh4, px4 = exp.decode_rgba_png(p4.read_bytes())
                self.assertEqual((rw1, rh1), (w1, h1))
                self.assertEqual((rw4, rh4), (w1 * 4, h1 * 4))
                alphas = px1[3::4]
                self.assertTrue(any(a == 255 for a in alphas), f"No opaque pixels in {rel}")
                if expect_transparent:
                    self.assertTrue(any(a == 0 for a in alphas), f"Expected transparent alpha in {rel}")


if __name__ == "__main__":
    unittest.main(verbosity=2)
