#!/usr/bin/env python3
"""Unit tests for hd_validate_pack.py (pure Python 3 stdlib)."""

from __future__ import annotations

import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest
import zlib

SCRIPTS_DIR = Path(__file__).resolve().parent
if str(SCRIPTS_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPTS_DIR))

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
        self.assertEqual(res.terrain_tile_count, 4351)
        self.assertGreater(res.room_shape_count, 2000)
        self.assertEqual(res.sprite_sheet_count, 13)
        self.assertEqual(res.alpha_metrics["hud_items"]["halo_pixels"], 0)
        self.assertEqual(res.alpha_metrics["link_core"]["halo_pixels"], 0)
        for spr_id in (
            "spr_000_items_weapons",
            "spr_001_ow_drops_bushes_lw",
            "spr_006_drops_bushes_a",
            "spr_007_drops_bushes_b",
            "spr_019_green_knife_guard",
            "spr_070_red_knight",
            "spr_071_uncle_priest_knights",
            "spr_072_palace_guard",
            "spr_073_soldier_bodies",
            "spr_074_villagers_kakariko",
            "spr_080_old_woman_villagers",
            "spr_081_uncle_house",
        ):
            self.assertEqual(res.alpha_metrics[spr_id]["halo_pixels"], 0, f"{spr_id} halo")
        self.assertIn("ow_grass", res.seam_metrics)
        self.assertIn("ow_water", res.seam_metrics)
        self.assertIn("ow_water_shallow", res.seam_metrics)
        self.assertIn("ow_dirt", res.seam_metrics)
        self.assertIn("ow_dirt", res.seam_metrics)
        for tile_id, metrics in res.seam_metrics.items():
            self.assertLessEqual(metrics["seam_max"], 12.0, f"{tile_id} seam too high")

    def test_minimal_valid_pack_passes(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            build_valid_pack(root)
            res = validator.validate_pack(root)
            self.assertTrue(res.ok, f"Expected valid pack, got errors: {res.errors}")
            self.assertEqual(res.total_decoded_bytes, 64 * 64 * 4 * 2)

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
            tile = 64 * 64 * 4
            # HUD plus the larger group, not the whole pack.
            manifest["max_total_decoded_bytes"] = 5 * tile
            (root / "manifest.json").write_text(json.dumps(manifest), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertTrue(res.ok, res.errors)
            self.assertEqual(res.group_tiles, {"light": 4, "dark": 4})
            self.assertEqual(res.total_decoded_bytes, 5 * tile)
            self.assertEqual(res.group_atlas_bytes, {"light": 132 * 132 * 4, "dark": 132 * 132 * 4})
            manifest["max_total_decoded_bytes"] = 5 * tile - 1
            (root / "manifest.json").write_text(json.dumps(manifest), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertEqual(sum("max_total_decoded_bytes" in e for e in res.errors), 2)

    @staticmethod
    def write_room_shapes(root: Path, keys: list[int], columns: int, texel: bytes = b"\x21\x40\x80\xff") -> bytearray:
        w, h = columns * 32, -(-len(keys) // columns) * 32
        pix = bytearray(w * h * 4)
        for n in range(len(keys)):
            for y in range(32):
                o = ((n // columns * 32 + y) * w + n % columns * 32) * 4
                pix[o:o + 128] = texel * 32
        make_png(root / "rooms/shapes.png", w, h, pix)
        (root / "rooms/shapes.keys").write_bytes(
            b"MPRS" + struct.pack("<III", 1, len(keys), columns) + struct.pack(f"<{len(keys)}Q", *keys)
        )
        return pix

    def test_room_shapes(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            manifest = build_valid_pack(root)
            manifest["room_shapes"] = {"file": "rooms/shapes.png", "keys": "rooms/shapes.keys"}

            def errors() -> list[str]:
                (root / "manifest.json").write_text(json.dumps(manifest), encoding="utf-8")
                self.result = validator.validate_pack(root)
                return self.result.errors

            self.assertTrue(any("missing rooms/shapes.png" in e for e in errors()))
            keys = [3, 7, 1 << 63]
            pix = self.write_room_shapes(root, keys, 2)
            self.assertEqual(errors(), [])
            self.assertEqual((self.result.room_shape_count, self.result.room_shape_bytes), (3, 64 * 64 * 4))

            # The library is resident next to the atlas of either group.
            atlas = 66 * 66 * 4
            manifest["max_total_decoded_bytes"] = max(2 * 64 * 64 * 4, atlas + 64 * 64 * 4)
            self.assertEqual(errors(), [])
            manifest["max_total_decoded_bytes"] = atlas + 64 * 64 * 4 - 1
            self.assertTrue(any("with room_shapes exceed" in e for e in errors()))
            manifest["max_total_decoded_bytes"] = 1 << 20

            for offset, value, message in (
                (0, 0x20, "palette index 0"),
                (0, 0x01, "palette index 0"),
                (3, 128, "alpha must be"),
                (3, 0, "transparent texels must be zero"),
            ):
                bad = bytearray(pix)
                bad[offset] = value
                make_png(root / "rooms/shapes.png", 64, 64, bad)
                self.assertTrue(any(message in e for e in errors()), (message, self.result.errors))
            bad = bytearray(pix)
            bad[0:4] = bytes(4)
            make_png(root / "rooms/shapes.png", 64, 64, bad)
            self.assertTrue(any("4x4 blocks" in e for e in errors()))
            bad = bytearray(pix)
            bad[-4:] = b"\x11\x00\x80\xff"
            make_png(root / "rooms/shapes.png", 64, 64, bad)
            self.assertTrue(errors())
            make_png(root / "rooms/shapes.png", 64, 32, pix[:64 * 32 * 4])
            self.assertTrue(any("dimensions 64x32" in e for e in errors()))

            for broken in ([7, 3], [3, 3]):
                self.write_room_shapes(root, broken, 2)
                self.assertTrue(any("ascending" in e for e in errors()))
            self.write_room_shapes(root, keys, 2)
            path = root / "rooms/shapes.keys"
            path.write_bytes(path.read_bytes()[:-1])
            self.assertTrue(any("invalid keys" in e for e in errors()))
            for entry in ("x", {}, {"file": "../a.png", "keys": "rooms/shapes.keys"}):
                manifest["room_shapes"] = entry
                self.assertTrue(any(e.startswith("room_shapes") for e in errors()))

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
            self.assertEqual(res.total_decoded_bytes, 64 * 64 * 4 * 4)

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

    def test_valid_sprite_sheet_passes(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            m = build_valid_pack(root)
            make_png(root / "sprites/link_core.png", 512, 384, make_clean_cutout_sheet(512, 384))
            m["sprites"] = [
                {
                    "id": "link_core",
                    "path": "sprites/link_core.png",
                    "cols": 4,
                    "rows": 3,
                    "cell_size": [128, 128],
                    "alpha_cutout": True,
                }
            ]
            m["max_total_decoded_bytes"] = 2 * 1024 * 1024
            (root / "manifest.json").write_text(json.dumps(m), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertTrue(res.ok, f"Expected valid sprite sheet pack: {res.errors}")
            self.assertEqual(res.sprite_sheet_count, 1)
            self.assertEqual(res.total_decoded_bytes, 64 * 64 * 4 * 2 + 512 * 384 * 4)
            self.assertEqual(res.alpha_metrics["link_core"]["halo_pixels"], 0)

    def test_sprite_sheet_wrong_dims_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            m = build_valid_pack(root)
            make_png(root / "sprites/link_core.png", 256, 192, make_clean_cutout_sheet(256, 192))
            m["sprites"] = [
                {
                    "id": "link_core",
                    "path": "sprites/link_core.png",
                    "cols": 4,
                    "rows": 3,
                    "cell_size": [128, 128],
                    "alpha_cutout": True,
                }
            ]
            (root / "manifest.json").write_text(json.dumps(m), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("512x384" in e for e in res.errors))

    def test_sprite_sheet_alpha_halo_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            m = build_valid_pack(root)
            buf = make_clean_cutout_sheet(128, 128)
            for x in range(16, 112):
                i = (16 * 128 + x) * 4
                buf[i:i + 4] = bytes((255, 255, 255, 110))
            make_png(root / "sprites/link_core.png", 128, 128, buf)
            m["sprites"] = [
                {
                    "id": "link_core",
                    "path": "sprites/link_core.png",
                    "cols": 1,
                    "rows": 1,
                    "cell_size": [128, 128],
                    "alpha_cutout": True,
                }
            ]
            (root / "manifest.json").write_text(json.dumps(m), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("alpha halo" in e for e in res.errors))

    def test_sprite_sheet_budget_exceeded_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            m = build_valid_pack(root)
            make_png(root / "sprites/link_core.png", 512, 384, make_clean_cutout_sheet(512, 384))
            m["sprites"] = [
                {
                    "id": "link_core",
                    "path": "sprites/link_core.png",
                    "cols": 4,
                    "rows": 3,
                    "cell_size": [128, 128],
                    "alpha_cutout": True,
                }
            ]
            m["max_total_decoded_bytes"] = 65536
            (root / "manifest.json").write_text(json.dumps(m), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("max_total_decoded_bytes" in e for e in res.errors))

    def test_sprite_sheet_duplicate_spr_gfx_id_fails(self) -> None:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            m = build_valid_pack(root)
            make_png(root / "sprites/common/a.png", 512, 128, make_clean_cutout_sheet(512, 128))
            make_png(root / "sprites/common/b.png", 512, 128, make_clean_cutout_sheet(512, 128))
            m["sprites"] = [
                {
                    "id": "spr_a",
                    "path": "sprites/common/a.png",
                    "spr_gfx_id": 73,
                    "high_3bit": False,
                    "cols": 16,
                    "rows": 4,
                    "cell_size": [32, 32],
                    "alpha_cutout": True,
                },
                {
                    "id": "spr_b",
                    "path": "sprites/common/b.png",
                    "spr_gfx_id": 73,
                    "high_3bit": False,
                    "cols": 16,
                    "rows": 4,
                    "cell_size": [32, 32],
                    "alpha_cutout": True,
                },
            ]
            m["max_total_decoded_bytes"] = 4 * 1024 * 1024
            (root / "manifest.json").write_text(json.dumps(m), encoding="utf-8")
            res = validator.validate_pack(root)
            self.assertFalse(res.ok)
            self.assertTrue(any("duplicate spr_gfx_id" in e for e in res.errors))


if __name__ == "__main__":
    unittest.main()
