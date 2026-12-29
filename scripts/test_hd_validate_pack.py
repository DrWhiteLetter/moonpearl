#!/usr/bin/env python3
"""Unit tests for hd_validate_pack.py (pure Python 3 stdlib)."""

from __future__ import annotations

import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest
import zlib

SCRIPTS_DIR = Path(__file__).resolve().parent
if str(SCRIPTS_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPTS_DIR))

import hd_pack_shapes as packer
import hd_validate_pack as validator


def make_png(path: Path, w: int, h: int, rgba: bytes | bytearray, color_type: int = 6, bit_depth: int = 8) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    if color_type == 6:
        bpp = 4
        raw_rows = [b"\x00" + bytes(rgba[y * w * bpp:(y + 1) * w * bpp]) for y in range(h)]
    elif color_type == 2:
        bpp = 3
        raw_rows = [b"\x00" + bytes(rgba[y * w * bpp:(y + 1) * w * bpp]) for y in range(h)]
    else:
        raise ValueError(f"unsupported test color_type {color_type}")

    def chunk(tag: bytes, data: bytes) -> bytes:
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)

    ihdr = struct.pack(">IIBBBBB", w, h, bit_depth, color_type, 0, 0, 0)
    idat = zlib.compress(b"".join(raw_rows), 6)
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", ihdr) + chunk(b"IDAT", idat) + chunk(b"IEND", b""))


def make_solid_tile(r: int, g: int, b: int, a: int = 255, w: int = 64, h: int = 64) -> bytearray:
    return bytearray(bytes((r, g, b, a)) * (w * h))


def make_clean_cutout_sheet(w: int = 64, h: int = 64) -> bytearray:
    """Transparent sheet with a clean opaque center square and dark antialiased border (zero white halo)."""
    buf = bytearray(w * h * 4)
    for y in range(16, h - 16):
        for x in range(16, w - 16):
            i = (y * w + x) * 4
            if x in (16, w - 17) or y in (16, h - 17):
                buf[i:i + 4] = bytes((40, 60, 80, 128))
            else:
                buf[i:i + 4] = bytes((210, 170, 50, 255))
    return buf


def build_valid_pack(root: Path) -> dict:
    make_png(root / "hud/hud_items.png", 64, 64, make_clean_cutout_sheet(64, 64))
    make_png(root / "tiles/ow_grass.png", 64, 64, make_solid_tile(80, 160, 70, 255))
    manifest = {
        "schema_version": 1,
        "pack_id": "test-pack-4x",
        "name": "Test Pack",
        "scale": 4,
        "tile_size": 64,
        "subtile_size": 32,
        "max_atlas_dimension": 2048,
        "max_total_decoded_bytes": 1048576,
        "hud_sheets": [
            {
                "id": "hud_items",
                "file": "hud/hud_items.png",
                "scene_group": "hud",
                "cell_width": 64,
                "cell_height": 64,
                "columns": 1,
                "rows": 1,
                "alpha_cutout": True,
            }
        ],
        "terrain_tiles": [
            {
                "id": "ow_grass",
                "file": "tiles/ow_grass.png",
                "scene_group": "overworld_lightworld",
                "map16_ids": [52],
                "map8_words": ["0x08aa", "0x08aa", "0x08aa", "0x08aa"],
                "repeatable": True,
                "alpha_cutout": False,
            }
        ],
    }
    (root / "manifest.json").write_text(json.dumps(manifest, indent=2), encoding="utf-8")
    return manifest


class TestHdValidatePack(unittest.TestCase):
    def test_bundled_pilot_pack_passes(self) -> None:
        pack_dir = SCRIPTS_DIR.parent / "app/src/main/assets/hd-pack"
        res = validator.validate_pack(pack_dir)
        self.assertTrue(res.ok, f"Bundled pilot pack failed: {res.errors}")
        self.assertEqual(res.pack_id, "moonpearl-pilot-4x")
        self.assertEqual(res.hud_sheet_count, 1)
        self.assertEqual(res.terrain_tile_count, 4489)
        self.assertGreater(res.shape_keys["room_shapes"], 2000)
        self.assertGreater(res.shape_keys["sprite_shapes"], 5000)
        self.assertLessEqual(res.total_decoded_bytes, 48 * 1024 * 1024)
        self.assertEqual(res.alpha_metrics["hud_items"]["halo_pixels"], 0)

    def test_minimal_valid_pack_passes(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            build_valid_pack(root)
            res = validator.validate_pack(root)
            self.assertTrue(res.ok, f"Expected valid pack, got errors: {res.errors}")
            self.assertEqual(res.total_decoded_bytes, 64 * 64 * 4 + 66 * 66 * 4)

    def test_bad_schema_version_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            m = build_valid_pack(root)
            m["schema_version"] = 99
            (root / "manifest.json").write_text(json.dumps(m), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("schema_version" in e for e in res.errors))

    def test_wrong_scale_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            m = build_valid_pack(root)
            m["scale"] = 2
            (root / "manifest.json").write_text(json.dumps(m), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("scale" in e for e in res.errors))

    def test_missing_png_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            build_valid_pack(root)
            (root / "tiles/ow_grass.png").unlink()
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("missing PNG" in e for e in res.errors))

    def test_path_traversal_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            m = build_valid_pack(root)
            m["terrain_tiles"][0]["file"] = "../escape.png"
            (root / "manifest.json").write_text(json.dumps(m), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("unsafe" in e for e in res.errors))

    def test_invalid_tile_dimensions_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            build_valid_pack(root)
            make_png(root / "tiles/ow_grass.png", 48, 48, make_solid_tile(80, 160, 70, 255, 48, 48))
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("48x48" in e for e in res.errors))

    def test_non_rgba_png_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            build_valid_pack(root)
            rgb_bytes = bytes((80, 160, 70)) * (64 * 64)
            make_png(root / "tiles/ow_grass.png", 64, 64, rgb_bytes, color_type=2)
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("color_type=2" in e for e in res.errors))

    def test_duplicate_id_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            m = build_valid_pack(root)
            m["terrain_tiles"].append(dict(m["terrain_tiles"][0]))
            (root / "manifest.json").write_text(json.dumps(m), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("duplicate id" in e for e in res.errors))

    def test_bad_alpha_halo_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            build_valid_pack(root)
            buf = make_clean_cutout_sheet(64, 64)
            # Inject bright white semi-transparent halo pixels adjacent to transparency
            for x in range(16, 48):
                i = (16 * 64 + x) * 4
                buf[i:i + 4] = bytes((255, 255, 255, 110))
            make_png(root / "hud/hud_items.png", 64, 64, buf)
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("alpha halo" in e for e in res.errors))

    def test_bad_3x3_seam_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            build_valid_pack(root)
            # Left half bright green, right half dark brown -> large LR wrap seam
            buf = bytearray(64 * 64 * 4)
            for y in range(64):
                for x in range(64):
                    i = (y * 64 + x) * 4
                    if x < 32:
                        buf[i:i + 4] = bytes((200, 230, 120, 255))
                    else:
                        buf[i:i + 4] = bytes((40, 30, 20, 255))
            make_png(root / "tiles/ow_grass.png", 64, 64, buf)
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("3x3 wrap-seam" in e for e in res.errors))

    def test_memory_budget_exceeded_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            m = build_valid_pack(root)
            m["max_total_decoded_bytes"] = 1024
            (root / "manifest.json").write_text(json.dumps(m), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("max_total_decoded_bytes" in e for e in res.errors))

    def test_too_many_terrain_tiles_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            manifest = build_valid_pack(root)
            limit = validator.HARD_MAX_TERRAIN_TILES
            header = (SCRIPTS_DIR.parent / "app/src/main/cpp/hd_tile_layer.h").read_text(encoding="utf-8")
            self.assertIn(f"kHdTileMaxEntries = {limit},", header)
            # Invalid entries are cheap: only the count matters here.
            manifest["terrain_tiles"] = [None] * (limit + 1)
            (root / "manifest.json").write_text(json.dumps(manifest), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("exceed the limit of" in e for e in res.errors))

    def test_terrain_tile_limit_applies_per_group(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            manifest = build_valid_pack(root)
            limit = validator.HARD_MAX_TERRAIN_TILES
            dark = {"scene_group": "overworld_darkworld"}
            for dark_count, fails in ((limit, False), (limit + 1, True)):
                manifest["terrain_tiles"] = [None] * limit + [dark] * dark_count
                (root / "manifest.json").write_text(json.dumps(manifest), encoding="utf-8")
                res = validator.validate_pack(root)
                self.assertEqual(res.group_tiles, {"light": limit, "dark": dark_count})
                self.assertEqual(any("exceed the limit of" in e for e in res.errors), fails)

    def test_memory_budget_applies_per_group(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            manifest = build_valid_pack(root)
            light = manifest["terrain_tiles"][0]
            scenes = ["overworld_lightworld"] * 3 + ["dungeon"] + ["overworld_darkworld"] * 4
            manifest["terrain_tiles"] = [
                dict(light, id=f"tile_{i}", scene_group=scene) for i, scene in enumerate(scenes)
            ]
            total = 64 * 64 * 4 + 132 * 132 * 4
            # HUD plus the larger atlas, not the whole pack.
            manifest["max_total_decoded_bytes"] = total
            (root / "manifest.json").write_text(json.dumps(manifest), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertTrue(res.ok, res.errors)
            self.assertEqual(res.group_tiles, {"light": 4, "dark": 4})
            self.assertEqual(res.total_decoded_bytes, total)
            self.assertEqual(res.group_atlas_bytes, {"light": 132 * 132 * 4, "dark": 132 * 132 * 4})
            manifest["max_total_decoded_bytes"] = total - 1
            (root / "manifest.json").write_text(json.dumps(manifest), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertEqual(sum("max_total_decoded_bytes" in e for e in res.errors), 2)

    def test_shape_libraries(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            manifest = build_valid_pack(root)
            path = root / "s/shapes.bin"
            path.parent.mkdir()
            name = "sprite_shapes"

            def errors(data: bytes | None = None) -> list[str]:
                if data is not None:
                    path.write_bytes(data)
                (root / "manifest.json").write_text(json.dumps(manifest), encoding="utf-8")
                self.result = validator.validate_pack(root)
                return self.result.errors

            def tile(texel: bytes) -> bytes:
                return texel * 1024

            full, soft = tile(b"\x21\x40\x80\xff"), tile(b"\x21\x40\x80\x70")
            raised = tile(b"\xa9\x40\x80\xff")
            manifest[name] = {"file": "s/shapes.bin"}
            manifest["max_total_decoded_bytes"] = 8 << 20
            self.assertTrue(any("missing s/shapes.bin" in e for e in errors()))
            good = packer.pack({3: full, 7: soft, 1 << 63: raised})
            self.assertEqual(errors(good), [])
            # `raised` is `full` with 8 added to every index.
            self.assertEqual((self.result.shape_keys, self.result.shape_tiles), ({name: 3}, {name: 2}))

            # The cells count, not the library.
            total = 64 * 64 * 4 + 66 * 66 * 4 + 1024 * 4096
            self.assertEqual(self.result.total_decoded_bytes, total)
            manifest["max_total_decoded_bytes"] = total
            self.assertEqual(errors(), [])
            manifest["max_total_decoded_bytes"] = total - 1
            self.assertTrue(any("max_total_decoded_bytes" in e for e in errors()))
            manifest["max_total_decoded_bytes"] = 8 << 20

            # Rooms need hard edges. Above 128 the ground shows through furniture.
            manifest["room_shapes"] = {"file": "s/rooms.bin"}
            (root / "s/rooms.bin").write_bytes(packer.pack({3: full}))
            self.assertEqual(errors(), [])
            (root / "s/rooms.bin").write_bytes(packer.pack({3: soft}))
            self.assertTrue(any("0 or above 128" in e for e in errors()))
            (root / "s/rooms.bin").write_bytes(packer.pack({3: tile(b"\x21\x40\x80\x81"), 4: tile(b"\x21\x40\x80\xfe")}))
            self.assertEqual(errors(), [])
            (root / "s/rooms.bin").write_bytes(packer.pack({3: b"\0" * 4 + full[4:]}))
            self.assertEqual(errors(), [])  # a smooth outline may cut the corner of a pixel
            del manifest["room_shapes"]

            def library(keys: list[int], refs: list[int], tiles: list[bytes]) -> bytes:
                offsets = [sum(map(len, tiles[:n])) for n in range(len(tiles) + 1)]
                return (b"MPSL" + struct.pack("<III", 1, len(keys), len(tiles)) + struct.pack(f"<{len(keys)}Q", *keys)
                        + struct.pack(f"<{len(refs)}H", *refs) + struct.pack(f"<{len(offsets)}I", *offsets)
                        + b"".join(tiles) + bytes(4))

            def deflate(planes: bytes) -> bytes:
                c = zlib.compressobj(9, zlib.DEFLATED, -15)
                return c.compress(planes) + c.flush()

            planes = packer.to_planes(full)
            ok = deflate(planes)
            self.assertEqual(errors(library([1], [0], [ok])), [])
            for data, message in (
                (b"", "header"),
                (b"X" + good[1:], "header"),
                (good[:4] + b"\2" + good[5:], "version"),
                (good[:40], "truncated"),
                (good[:-1], "offsets"),
                (library([7, 3], [0, 0], [ok]), "ascending"),
                (library([3, 3], [0, 0], [ok]), "ascending"),
                (library([3], [1], [ok]), "missing tile"),
                (library([3], [0], [ok, b""]), "offsets"),
                (library([3], [0], [ok[:-3]]), "size"),
                (library([3], [0], [deflate(planes + b"x")]), "size"),
                (library([3], [0], [deflate(b"\x20" + planes[1:])]), "index 0"),
                (library([3], [0], [deflate(b"\x01" + planes[1:])]), "index 0"),
                (library([3], [0x8000], [deflate(b"\x18" + planes[1:])]), "above 15"),
            ):
                self.assertTrue(any(message in e for e in errors(data)), (message, self.result.errors))
            for entry in ("x", {}, {"file": "../a.bin"}):
                manifest[name] = entry
                self.assertTrue(any(e.startswith(name) for e in errors()))

    def test_shape_cells_match_renderer(self) -> None:
        header = (SCRIPTS_DIR.parent / "app/src/main/cpp/hd_shape_store.h").read_text(encoding="utf-8")
        self.assertIn(f"kHdRoomCells = {validator.SHAPE_CELLS['room_shapes']},", header)
        self.assertIn(f"kHdSpriteCells = {validator.SHAPE_CELLS['sprite_shapes']},", header)

    def test_packer(self) -> None:
        full = b"\x21\x40\x80\xff" * 1024
        other = b"\x31\x40\x80\xff" * 1024
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "a.bin").write_bytes(struct.pack("<Q", 5) + full + struct.pack("<Q", 2) + full)
            (root / "b.bin").write_bytes(struct.pack("<Q", 5) + other)
            script = SCRIPTS_DIR / "hd_pack_shapes.py"
            for order, tiles in ((("a", "b"), 2), (("b", "a"), 1)):  # the later file wins
                subprocess.run([sys.executable, str(script), "--out", str(root / "o.bin"),
                                *(str(root / f"{n}.bin") for n in order)], check=True, capture_output=True)
                keys, _, stored = validator.parse_shapes((root / "o.bin").read_bytes())
                self.assertEqual((keys, len(stored)), ((2, 5), tiles))
            # Texels without coverage are cleared; index 0 is an error.
            self.assertEqual(packer.to_planes(b"\x21\x40\x80\x00" * 1024), bytes(4096))
            with self.assertRaises(ValueError):
                packer.pack({1: b"\x20\x40\x80\xff" * 1024})

    def test_atlas_size_matches_renderer(self) -> None:
        self.assertEqual(validator.atlas_size(0, 4096), (0, 0))
        self.assertEqual(validator.atlas_size(1, 4096), (66, 66))
        self.assertEqual(validator.atlas_size(2313, 4096), (3234, 3168))
        self.assertEqual(validator.atlas_size(100, 66 * 4), (66 * 4, 66 * 25))

    def test_opaque_terrain_transparent_hole_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            build_valid_pack(root)
            buf = make_solid_tile(80, 160, 70, 255)
            buf[3] = 0  # transparent hole in non-cutout terrain tile
            make_png(root / "tiles/ow_grass.png", 64, 64, buf)
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("non-opaque" in e for e in res.errors))

    def test_valid_animated_tile_frames_pass(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            m = build_valid_pack(root)
            make_png(root / "tiles/ow_water_0.png", 64, 64, make_solid_tile(40, 120, 200, 255))
            make_png(root / "tiles/ow_water_1.png", 64, 64, make_solid_tile(44, 126, 206, 255))
            m["terrain_tiles"].append(
                {
                    "id": "ow_water",
                    "file": "tiles/ow_water_0.png",
                    "scene_group": "overworld_lightworld",
                    "map16_ids": [717],
                    "map8_words": ["0x1dfe", "0x1dfe", "0x1dfe", "0x1dfe"],
                    "repeatable": True,
                    "alpha_cutout": False,
                    "anim_kind": "water",
                    "anim_period": 16,
                    "frames": ["tiles/ow_water_0.png", "tiles/ow_water_1.png"],
                }
            )
            (root / "manifest.json").write_text(json.dumps(m), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertTrue(res.ok, f"Expected animated tile pack to pass: {res.errors}")
            self.assertEqual(res.terrain_tile_count, 2)
            # 1 HUD + 1 static tile + 2 animated frames = 4 images of 64x64 RGBA
            self.assertEqual(res.total_decoded_bytes, 64 * 64 * 4 + 132 * 132 * 4)

    def test_invalid_anim_kind_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            m = build_valid_pack(root)
            m["terrain_tiles"][0]["anim_kind"] = "lava_invalid"
            (root / "manifest.json").write_text(json.dumps(m), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("anim_kind" in e for e in res.errors))

    def test_invalid_anim_period_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            m = build_valid_pack(root)
            m["terrain_tiles"][0]["anim_period"] = 0
            (root / "manifest.json").write_text(json.dumps(m), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("anim_period" in e for e in res.errors))

    def test_missing_anim_frame_png_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            m = build_valid_pack(root)
            m["terrain_tiles"][0]["anim_kind"] = "flower"
            m["terrain_tiles"][0]["frames"] = ["tiles/ow_grass.png", "tiles/missing_f1.png"]
            (root / "manifest.json").write_text(json.dumps(m), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("missing PNG" in e for e in res.errors))


if __name__ == "__main__":
    unittest.main()
