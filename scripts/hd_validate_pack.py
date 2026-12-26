#!/usr/bin/env python3
"""
Automated HD Pack Validator for Moon Pearl (4x RGBA-PNG + JSON Manifest).

Pure Python 3 standard library (zero pip dependencies). Validates:
  1. manifest.json schema, scale (4x), tile/subtile raster (64x64 / 32x32), budgets
  2. Unique asset IDs and safe relative paths (no traversal / missing files)
  3. PNG format (8-bit RGBA, non-interlaced), exact raster dimensions, atlas & memory budgets
  4. Alpha-halo check on alpha_cutout sheets/tiles (no bright fringe on semi-transparent edges)
  5. 3x3 wrap-seam RGB delta check on repeatable tiles (left/right and top/bottom borders)
  6. Shape library of the rooms (room_shapes): keys, size, palette indices, memory next to each group
"""

from __future__ import annotations

import argparse
from dataclasses import dataclass, field
import json
import math
from pathlib import Path
import struct
import sys
import zlib

PNG_SIGNATURE = b"\x89PNG\r\n\x1a\n"
SUPPORTED_SCHEMA_VERSION = 1
REQUIRED_SCALE = 4
REQUIRED_TILE_SIZE = 64
REQUIRED_SUBTILE_SIZE = 32
HARD_MAX_ATLAS_DIMENSION = 4096
HARD_MAX_DECODED_BYTES = 64 * 1024 * 1024  # 64 MiB safety ceiling
HARD_MAX_TERRAIN_TILES = 3072  # per group; kHdTileMaxEntries in hd_tile_layer.h
ATLAS_STRIDE = 66  # kHdTileAtlasStride: tile plus gutter
# The game keeps one group of tiles loaded at a time (HdTile_GroupOfScene), so
# the byte and entry limits apply to each group.
TILE_GROUPS = ("light", "dark")
ROOM_SHAPE_SIZE = 32
MAX_ROOM_SHAPES = 4095  # kHdRoomMaxShapes: 12 bits in the provenance

DEFAULT_MAX_SEAM_DELTA = 12.0
DEFAULT_MAX_HALO_PIXELS = 0
VALID_ANIM_KINDS = ("none", "water", "flower", "torch")
MAX_ANIM_FRAMES = 8
MAX_ANIM_PERIOD = 255


@dataclass
class ValidationResult:
    ok: bool
    pack_dir: str
    pack_id: str | None = None
    hud_sheet_count: int = 0
    terrain_tile_count: int = 0
    sprite_sheet_count: int = 0
    total_decoded_bytes: int = 0  # HUD, sprites and the largest tile group
    group_tiles: dict[str, int] = field(default_factory=dict)
    group_atlas_bytes: dict[str, int] = field(default_factory=dict)
    room_shape_count: int = 0
    room_shape_bytes: int = 0  # resident next to either group, not in total_decoded_bytes
    max_total_decoded_bytes: int = 0
    errors: list[str] = field(default_factory=list)
    seam_metrics: dict[str, dict[str, float]] = field(default_factory=dict)
    alpha_metrics: dict[str, dict[str, int]] = field(default_factory=dict)

    def to_dict(self) -> dict:
        return {
            "ok": self.ok,
            "pack_dir": self.pack_dir,
            "pack_id": self.pack_id,
            "hud_sheet_count": self.hud_sheet_count,
            "terrain_tile_count": self.terrain_tile_count,
            "sprite_sheet_count": self.sprite_sheet_count,
            "total_decoded_bytes": self.total_decoded_bytes,
            "group_tiles": self.group_tiles,
            "group_atlas_bytes": self.group_atlas_bytes,
            "room_shape_count": self.room_shape_count,
            "room_shape_bytes": self.room_shape_bytes,
            "max_total_decoded_bytes": self.max_total_decoded_bytes,
            "errors": self.errors,
            "seam_metrics": self.seam_metrics,
            "alpha_metrics": self.alpha_metrics,
        }


def is_safe_rel_path(rel: str) -> bool:
    if not isinstance(rel, str) or not rel or rel.strip() != rel:
        return False
    if rel.startswith("/") or "\\" in rel:
        return False
    parts = rel.split("/")
    return all(part not in ("", ".", "..") for part in parts)


def decode_rgba_png(path: Path) -> tuple[int, int, bytearray]:
    """Strictly decode an 8-bit non-interlaced RGBA PNG using stdlib only."""
    data = path.read_bytes()
    if len(data) < 33 or data[:8] != PNG_SIGNATURE:
        raise ValueError("invalid PNG signature")

    pos = 8
    w = h = bd = ct = comp = filt = interlace = -1
    ihdr_seen = False
    iend_seen = False
    idat = bytearray()

    while pos + 12 <= len(data):
        ln = struct.unpack(">I", data[pos:pos + 4])[0]
        tag = data[pos + 4:pos + 8]
        chunk_start = pos + 8
        chunk_end = chunk_start + ln
        crc_end = chunk_end + 4
        if crc_end > len(data):
            raise ValueError("truncated PNG chunk")
        chunk = data[chunk_start:chunk_end]
        expected_crc = struct.unpack(">I", data[chunk_end:crc_end])[0]
        actual_crc = zlib.crc32(tag + chunk) & 0xFFFFFFFF
        if expected_crc != actual_crc:
            raise ValueError(f"CRC mismatch in chunk {tag!r}")
        pos = crc_end

        if tag == b"IHDR":
            if ihdr_seen or ln != 13:
                raise ValueError("invalid IHDR chunk")
            w, h, bd, ct, comp, filt, interlace = struct.unpack(">IIBBBBB", chunk)
            ihdr_seen = True
        elif tag == b"IDAT":
            if not ihdr_seen:
                raise ValueError("IDAT before IHDR")
            idat.extend(chunk)
        elif tag == b"IEND":
            iend_seen = True
            break

    if not ihdr_seen or not iend_seen:
        raise ValueError("missing IHDR or IEND chunk")
    if w <= 0 or h <= 0:
        raise ValueError(f"invalid dimensions {w}x{h}")
    if bd != 8:
        raise ValueError(f"expected 8-bit PNG, got {bd}-bit")
    if ct != 6:
        raise ValueError(f"expected RGBA PNG (color_type=6), got color_type={ct}")
    if comp != 0 or filt != 0 or interlace != 0:
        raise ValueError(f"unsupported PNG flags comp={comp} filt={filt} interlace={interlace}")

    try:
        raw = zlib.decompress(bytes(idat))
    except zlib.error as exc:
        raise ValueError(f"corrupt IDAT zlib stream: {exc}") from exc

    bpp = 4
    stride = w * bpp + 1
    if len(raw) != h * stride:
        raise ValueError(f"unexpected decompressed byte count {len(raw)} != {h * stride}")

    pix = bytearray(w * h * 4)
    prev = bytearray(w * bpp)
    for y in range(h):
        row_start = y * stride
        ft = raw[row_start]
        row = bytearray(raw[row_start + 1:row_start + stride])
        if ft == 0:
            pass
        elif ft == 1:
            for i in range(bpp, len(row)):
                row[i] = (row[i] + row[i - bpp]) & 0xFF
        elif ft == 2:
            for i in range(len(row)):
                row[i] = (row[i] + prev[i]) & 0xFF
        elif ft == 3:
            for i in range(len(row)):
                a = row[i - bpp] if i >= bpp else 0
                b = prev[i]
                row[i] = (row[i] + ((a + b) >> 1)) & 0xFF
        elif ft == 4:
            for i in range(len(row)):
                a = row[i - bpp] if i >= bpp else 0
                b = prev[i]
                c = prev[i - bpp] if i >= bpp else 0
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                pr = a if (pa <= pb and pa <= pc) else (b if pb <= pc else c)
                row[i] = (row[i] + pr) & 0xFF
        else:
            raise ValueError(f"invalid PNG filter type {ft}")
        prev = row
        dst = y * w * 4
        pix[dst:dst + w * 4] = row

    return w, h, pix


def measure_alpha_halo(w: int, h: int, pix: bytearray) -> dict[str, int]:
    """
    Inspect semi-transparent fringe pixels adjacent to transparency for bright white halos.
    Also counts fully transparent and opaque pixels to ensure cutout sheets actually use alpha.
    """
    halo_pixels = 0
    transparent_pixels = 0
    opaque_pixels = 0
    semitransparent_pixels = 0

    for y in range(h):
        for x in range(w):
            i = (y * w + x) * 4
            r, g, b, a = pix[i], pix[i + 1], pix[i + 2], pix[i + 3]
            if a <= 10:
                transparent_pixels += 1
            elif a >= 245:
                opaque_pixels += 1
            else:
                semitransparent_pixels += 1
                if 20 < a < 200 and r > 240 and g > 240 and b > 240:
                    # Check if this bright semi-transparent pixel borders transparency
                    adj_transparent = False
                    for dx, dy in ((-1, 0), (1, 0), (0, -1), (0, 1)):
                        nx, ny = x + dx, y + dy
                        if 0 <= nx < w and 0 <= ny < h:
                            if pix[(ny * w + nx) * 4 + 3] <= 10:
                                adj_transparent = True
                                break
                    if adj_transparent:
                        halo_pixels += 1

    return {
        "halo_pixels": halo_pixels,
        "transparent_pixels": transparent_pixels,
        "opaque_pixels": opaque_pixels,
        "semitransparent_pixels": semitransparent_pixels,
    }


def measure_3x3_wrap_seam(w: int, h: int, pix: bytearray) -> dict[str, float]:
    """
    Verify 3x3 tiling continuity by comparing opposite borders (left<->right and top<->bottom),
    which are the exact pixel seams formed when tiling the image in a 3x3 grid.
    """
    diff_lr = 0.0
    for y in range(h):
        il = (y * w + 0) * 4
        ir = (y * w + (w - 1)) * 4
        diff_lr += (abs(pix[il] - pix[ir]) + abs(pix[il + 1] - pix[ir + 1]) + abs(pix[il + 2] - pix[ir + 2])) / 3.0
    mean_lr = round(diff_lr / h, 2)

    diff_tb = 0.0
    for x in range(w):
        it = (0 * w + x) * 4
        ib = ((h - 1) * w + x) * 4
        diff_tb += (abs(pix[it] - pix[ib]) + abs(pix[it + 1] - pix[ib + 1]) + abs(pix[it + 2] - pix[ib + 2])) / 3.0
    mean_tb = round(diff_tb / w, 2)

    return {
        "seam_lr": mean_lr,
        "seam_tb": mean_tb,
        "seam_max": max(mean_lr, mean_tb),
    }


def count_non_opaque_pixels(w: int, h: int, pix: bytearray) -> int:
    count = 0
    for i in range(3, w * h * 4, 4):
        if pix[i] != 255:
            count += 1
    return count


def tile_group(entry: object) -> str:
    dark = isinstance(entry, dict) and entry.get("scene_group") == "overworld_darkworld"
    return "dark" if dark else "light"


def atlas_size(slots: int, max_dim: int) -> tuple[int, int]:
    """Same layout as HdTile_ComputeAtlasDims."""
    if slots <= 0:
        return 0, 0
    cols = min(math.ceil(math.sqrt(slots)), max(1, max_dim // ATLAS_STRIDE))
    return cols * ATLAS_STRIDE, -(-slots // cols) * ATLAS_STRIDE


def parse_room_keys(data: bytes) -> tuple[int, int]:
    """Count and columns of a .keys file. Raises ValueError."""
    if len(data) < 16 or data[:4] != b"MPRS":
        raise ValueError("invalid header")
    version, count, columns = struct.unpack_from("<III", data, 4)
    if version != 1:
        raise ValueError(f"unsupported version {version}")
    if not 1 <= count <= MAX_ROOM_SHAPES:
        raise ValueError(f"{count} shapes (expected 1..{MAX_ROOM_SHAPES})")
    if not 1 <= columns <= HARD_MAX_ATLAS_DIMENSION // ROOM_SHAPE_SIZE:
        raise ValueError(f"{columns} columns")
    if len(data) != 16 + count * 8:
        raise ValueError(f"{len(data)} bytes for {count} shapes")
    keys = struct.unpack_from(f"<{count}Q", data, 16)
    if any(a >= b for a, b in zip(keys, keys[1:])):
        raise ValueError("keys are not strictly ascending")
    return count, columns


def check_room_texels(w: int, h: int, pix: bytearray, count: int, columns: int) -> str | None:
    """Texels are (A | B << 4, mix, shade, 255) with palette indices 1..15, or all zero.

    Whether a texel is visible is decided per SNES pixel, so 4x4 blocks are uniform.
    """
    red, alpha = pix[0::4], pix[3::4]
    if len(alpha) != alpha.count(0) + alpha.count(255):
        return "alpha must be 0 or 255"
    if any(texel and texel < 1 << 24 for (texel,) in struct.iter_unpack("<I", pix)):
        return "transparent texels must be zero"
    bad = bytes(0 if v & 15 and v >> 4 else 1 for v in range(256))
    for y in range(h):
        row, cover = red[y * w:(y + 1) * w], alpha[y * w:(y + 1) * w]
        if y % 4 == 0:
            if any(cover[x::4] != cover[0::4] for x in range(1, 4)):
                return f"coverage is not uniform in 4x4 blocks (row {y})"
            block = cover
        elif cover != block:
            return f"coverage is not uniform in 4x4 blocks (row {y})"
        if row.translate(bad).count(1) != cover.count(0):
            return f"palette index 0 in a visible texel (row {y})"
    used = count % columns * ROOM_SHAPE_SIZE
    if used and any(alpha[y * w + used:(y + 1) * w].count(255) for y in range(h - ROOM_SHAPE_SIZE, h)):
        return "texels behind the last shape"
    return None


def validate_room_shapes(pack_path: Path, entry: object, max_atlas_dim: int, result: ValidationResult) -> None:
    if not isinstance(entry, dict):
        result.errors.append("room_shapes: must be an object")
        return
    for key in ("file", "keys"):
        rel = entry.get(key)
        if not is_safe_rel_path(rel):
            result.errors.append(f"room_shapes: unsafe or invalid {key} path {rel!r}")
            return
        if not (pack_path / rel).is_file():
            result.errors.append(f"room_shapes: missing {rel}")
            return
    try:
        count, columns = parse_room_keys((pack_path / entry["keys"]).read_bytes())
    except ValueError as exc:
        result.errors.append(f"room_shapes: invalid keys {entry['keys']}: {exc}")
        return
    try:
        w, h, pix = decode_rgba_png(pack_path / entry["file"])
    except ValueError as exc:
        result.errors.append(f"room_shapes: invalid PNG {entry['file']}: {exc}")
        return
    exp_w, exp_h = columns * ROOM_SHAPE_SIZE, -(-count // columns) * ROOM_SHAPE_SIZE
    if (w, h) != (exp_w, exp_h):
        result.errors.append(f"room_shapes: dimensions {w}x{h} != expected {exp_w}x{exp_h}")
        return
    if w > max_atlas_dim or h > max_atlas_dim:
        result.errors.append(f"room_shapes: dimensions {w}x{h} exceed max_atlas_dimension {max_atlas_dim}")
    problem = check_room_texels(w, h, pix, count, columns)
    if problem:
        result.errors.append(f"room_shapes: {problem}")
    result.room_shape_count = count
    result.room_shape_bytes = w * h * 4


def validate_pack(
    pack_dir: Path | str,
    max_seam_delta: float = DEFAULT_MAX_SEAM_DELTA,
    max_halo_pixels: int = DEFAULT_MAX_HALO_PIXELS,
) -> ValidationResult:
    pack_path = Path(pack_dir)
    result = ValidationResult(ok=False, pack_dir=str(pack_path))

    manifest_path = pack_path / "manifest.json"
    if not manifest_path.is_file():
        result.errors.append(f"missing manifest.json in {pack_path}")
        return result

    try:
        manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        result.errors.append(f"malformed manifest.json: {exc}")
        return result

    if not isinstance(manifest, dict):
        result.errors.append("manifest root must be a JSON object")
        return result

    # 1. Core header fields
    schema_version = manifest.get("schema_version")
    if type(schema_version) is not int or schema_version != SUPPORTED_SCHEMA_VERSION:
        result.errors.append(f"unsupported schema_version: {schema_version!r} (expected {SUPPORTED_SCHEMA_VERSION})")

    pack_id = manifest.get("pack_id")
    if not isinstance(pack_id, str) or not pack_id.strip():
        result.errors.append("pack_id must be a non-empty string")
    else:
        result.pack_id = pack_id

    scale = manifest.get("scale")
    if type(scale) is not int or scale != REQUIRED_SCALE:
        result.errors.append(f"invalid scale: {scale!r} (expected {REQUIRED_SCALE})")

    tile_size = manifest.get("tile_size")
    if type(tile_size) is not int or tile_size != REQUIRED_TILE_SIZE:
        result.errors.append(f"invalid tile_size: {tile_size!r} (expected {REQUIRED_TILE_SIZE})")

    subtile_size = manifest.get("subtile_size")
    if type(subtile_size) is not int or subtile_size != REQUIRED_SUBTILE_SIZE:
        result.errors.append(f"invalid subtile_size: {subtile_size!r} (expected {REQUIRED_SUBTILE_SIZE})")

    max_atlas_dim = manifest.get("max_atlas_dimension")
    if type(max_atlas_dim) is not int or not (REQUIRED_TILE_SIZE <= max_atlas_dim <= HARD_MAX_ATLAS_DIMENSION):
        result.errors.append(
            f"invalid max_atlas_dimension: {max_atlas_dim!r} (expected {REQUIRED_TILE_SIZE}..{HARD_MAX_ATLAS_DIMENSION})"
        )
        max_atlas_dim = HARD_MAX_ATLAS_DIMENSION

    max_decoded_bytes = manifest.get("max_total_decoded_bytes")
    if type(max_decoded_bytes) is not int or not (1 <= max_decoded_bytes <= HARD_MAX_DECODED_BYTES):
        result.errors.append(
            f"invalid max_total_decoded_bytes: {max_decoded_bytes!r} (expected 1..{HARD_MAX_DECODED_BYTES})"
        )
        max_decoded_bytes = HARD_MAX_DECODED_BYTES
    result.max_total_decoded_bytes = max_decoded_bytes

    hud_sheets = manifest.get("hud_sheets", [])
    terrain_tiles = manifest.get("terrain_tiles", [])
    sprites = manifest.get("sprites", [])
    if not isinstance(hud_sheets, list):
        result.errors.append("hud_sheets must be a JSON array")
        hud_sheets = []
    if not isinstance(terrain_tiles, list):
        result.errors.append("terrain_tiles must be a JSON array")
        terrain_tiles = []
    result.group_tiles = {g: 0 for g in TILE_GROUPS}
    for entry in terrain_tiles:
        result.group_tiles[tile_group(entry)] += 1
    for group, count in result.group_tiles.items():
        if count > HARD_MAX_TERRAIN_TILES:
            result.errors.append(
                f"{count} terrain_tiles of group {group} exceed the limit of {HARD_MAX_TERRAIN_TILES}"
            )
    if not isinstance(sprites, list):
        result.errors.append("sprites must be a JSON array")
        sprites = []

    if len(hud_sheets) + len(terrain_tiles) + len(sprites) == 0:
        result.errors.append("pack must declare at least one HUD sheet, terrain tile, or sprite sheet")

    seen_ids: set[str] = set()
    total_bytes = 0
    group_bytes = {g: 0 for g in TILE_GROUPS}
    group_slots = {g: 0 for g in TILE_GROUPS}

    # 2. Validate HUD sheets
    for idx, entry in enumerate(hud_sheets):
        ctx = f"hud_sheets[{idx}]"
        if not isinstance(entry, dict):
            result.errors.append(f"{ctx}: must be an object")
            continue

        entry_id = entry.get("id")
        if not isinstance(entry_id, str) or not entry_id.strip():
            result.errors.append(f"{ctx}: id must be a non-empty string")
            continue
        if entry_id in seen_ids:
            result.errors.append(f"{ctx}: duplicate id {entry_id!r}")
            continue
        seen_ids.add(entry_id)

        rel_file = entry.get("file")
        if not is_safe_rel_path(rel_file):
            result.errors.append(f"{ctx} ({entry_id}): unsafe or invalid file path {rel_file!r}")
            continue

        scene_group = entry.get("scene_group")
        if not isinstance(scene_group, str) or not scene_group.strip():
            result.errors.append(f"{ctx} ({entry_id}): scene_group must be a non-empty string")

        cw = entry.get("cell_width")
        ch = entry.get("cell_height")
        cols = entry.get("columns")
        rows = entry.get("rows")
        alpha_cutout = entry.get("alpha_cutout")

        if (
            type(cw) is not int or type(ch) is not int
            or cw <= 0 or ch <= 0
            or cw % REQUIRED_SUBTILE_SIZE != 0 or ch % REQUIRED_SUBTILE_SIZE != 0
        ):
            result.errors.append(
                f"{ctx} ({entry_id}): cell_width/cell_height must be positive multiples of {REQUIRED_SUBTILE_SIZE}"
            )
            continue
        if type(cols) is not int or type(rows) is not int or cols <= 0 or rows <= 0:
            result.errors.append(f"{ctx} ({entry_id}): columns and rows must be positive integers")
            continue
        if type(alpha_cutout) is not bool:
            result.errors.append(f"{ctx} ({entry_id}): alpha_cutout must be a boolean")
            continue

        img_path = pack_path / rel_file
        if not img_path.is_file():
            result.errors.append(f"{ctx} ({entry_id}): missing PNG {rel_file}")
            continue

        try:
            w, h, pix = decode_rgba_png(img_path)
        except ValueError as exc:
            result.errors.append(f"{ctx} ({entry_id}): invalid PNG {rel_file}: {exc}")
            continue

        exp_w, exp_h = cols * cw, rows * ch
        if w != exp_w or h != exp_h:
            result.errors.append(
                f"{ctx} ({entry_id}): dimensions {w}x{h} != expected grid {exp_w}x{exp_h} ({cols}x{rows} of {cw}x{ch})"
            )
        if w > max_atlas_dim or h > max_atlas_dim:
            result.errors.append(
                f"{ctx} ({entry_id}): dimensions {w}x{h} exceed max_atlas_dimension {max_atlas_dim}"
            )

        total_bytes += w * h * 4
        result.hud_sheet_count += 1

        if alpha_cutout:
            metrics = measure_alpha_halo(w, h, pix)
            result.alpha_metrics[entry_id] = metrics
            if metrics["halo_pixels"] > max_halo_pixels:
                result.errors.append(
                    f"{ctx} ({entry_id}): alpha halo check failed ({metrics['halo_pixels']} bright fringe pixels > {max_halo_pixels})"
                )
            if metrics["transparent_pixels"] == 0 or metrics["opaque_pixels"] == 0:
                result.errors.append(
                    f"{ctx} ({entry_id}): alpha_cutout sheet must contain both transparent and opaque pixels"
                )

    # 3. Validate terrain tiles
    for idx, entry in enumerate(terrain_tiles):
        ctx = f"terrain_tiles[{idx}]"
        if not isinstance(entry, dict):
            result.errors.append(f"{ctx}: must be an object")
            continue

        entry_id = entry.get("id")
        if not isinstance(entry_id, str) or not entry_id.strip():
            result.errors.append(f"{ctx}: id must be a non-empty string")
            continue
        if entry_id in seen_ids:
            result.errors.append(f"{ctx}: duplicate id {entry_id!r}")
            continue
        seen_ids.add(entry_id)

        rel_file = entry.get("file")
        if not is_safe_rel_path(rel_file):
            result.errors.append(f"{ctx} ({entry_id}): unsafe or invalid file path {rel_file!r}")
            continue

        scene_group = entry.get("scene_group")
        if not isinstance(scene_group, str) or not scene_group.strip():
            result.errors.append(f"{ctx} ({entry_id}): scene_group must be a non-empty string")

        map16_ids = entry.get("map16_ids")
        map8_words = entry.get("map8_words")
        if not isinstance(map16_ids, list) or not all(type(v) is int and v >= 0 for v in map16_ids):
            result.errors.append(f"{ctx} ({entry_id}): map16_ids must be a list of non-negative integers")
        if not isinstance(map8_words, list) or len(map8_words) != 4 or not all(isinstance(v, str) and v for v in map8_words):
            result.errors.append(f"{ctx} ({entry_id}): map8_words must be a list of 4 hex strings")

        repeatable = entry.get("repeatable")
        alpha_cutout = entry.get("alpha_cutout")
        if type(repeatable) is not bool:
            result.errors.append(f"{ctx} ({entry_id}): repeatable must be a boolean")
            continue
        if type(alpha_cutout) is not bool:
            result.errors.append(f"{ctx} ({entry_id}): alpha_cutout must be a boolean")
            continue

        anim_kind = entry.get("anim_kind", "none")
        if not isinstance(anim_kind, str) or anim_kind not in VALID_ANIM_KINDS:
            result.errors.append(
                f"{ctx} ({entry_id}): invalid anim_kind {anim_kind!r} (expected one of {VALID_ANIM_KINDS})"
            )
            continue

        anim_period = entry.get("anim_period")
        if anim_period is not None:
            if type(anim_period) is not int or not (1 <= anim_period <= MAX_ANIM_PERIOD):
                result.errors.append(
                    f"{ctx} ({entry_id}): invalid anim_period {anim_period!r} (expected 1..{MAX_ANIM_PERIOD})"
                )
                continue

        raw_frames = entry.get("frames")
        if raw_frames is None:
            frame_files = [rel_file]
        else:
            if not isinstance(raw_frames, list) or not (1 <= len(raw_frames) <= MAX_ANIM_FRAMES):
                result.errors.append(
                    f"{ctx} ({entry_id}): frames must be a list of 1..{MAX_ANIM_FRAMES} relative paths"
                )
                continue
            bad_frame = False
            frame_files = []
            for fidx, frel in enumerate(raw_frames):
                if not is_safe_rel_path(frel):
                    result.errors.append(
                        f"{ctx} ({entry_id}): unsafe or invalid frames[{fidx}] path {frel!r}"
                    )
                    bad_frame = True
                    break
                frame_files.append(frel)
            if bad_frame:
                continue

        entry_ok = True
        for fidx, frel in enumerate(frame_files):
            img_path = pack_path / frel
            if not img_path.is_file():
                result.errors.append(f"{ctx} ({entry_id}): missing PNG {frel}")
                entry_ok = False
                continue

            try:
                w, h, pix = decode_rgba_png(img_path)
            except ValueError as exc:
                result.errors.append(f"{ctx} ({entry_id}): invalid PNG {frel}: {exc}")
                entry_ok = False
                continue

            if w != REQUIRED_TILE_SIZE or h != REQUIRED_TILE_SIZE:
                result.errors.append(
                    f"{ctx} ({entry_id}): tile dimensions {w}x{h} != expected {REQUIRED_TILE_SIZE}x{REQUIRED_TILE_SIZE} ({frel})"
                )
            if w > max_atlas_dim or h > max_atlas_dim:
                result.errors.append(
                    f"{ctx} ({entry_id}): dimensions {w}x{h} exceed max_atlas_dimension {max_atlas_dim} ({frel})"
                )

            group_bytes[tile_group(entry)] += w * h * 4
            group_slots[tile_group(entry)] += 1

            if alpha_cutout:
                metrics = measure_alpha_halo(w, h, pix)
                if fidx == 0:
                    result.alpha_metrics[entry_id] = metrics
                if metrics["halo_pixels"] > max_halo_pixels:
                    result.errors.append(
                        f"{ctx} ({entry_id}): alpha halo check failed on {frel} ({metrics['halo_pixels']} > {max_halo_pixels})"
                    )
            else:
                non_opaque = count_non_opaque_pixels(w, h, pix)
                if non_opaque > 0:
                    result.errors.append(
                        f"{ctx} ({entry_id}): opaque terrain tile {frel} has {non_opaque} non-opaque pixel(s)"
                    )

            if repeatable:
                seam = measure_3x3_wrap_seam(w, h, pix)
                if fidx == 0:
                    result.seam_metrics[entry_id] = seam
                if seam["seam_max"] > max_seam_delta:
                    result.errors.append(
                        f"{ctx} ({entry_id}): 3x3 wrap-seam delta {seam['seam_max']} on {frel} "
                        f"(LR={seam['seam_lr']}, TB={seam['seam_tb']}) exceeds limit {max_seam_delta}"
                    )

        if entry_ok:
            result.terrain_tile_count += 1

    # 4. Validate sprite sheets
    seen_spr_gfx_ids: set[int] = set()
    for idx, entry in enumerate(sprites):
        ctx = f"sprites[{idx}]"
        if not isinstance(entry, dict):
            result.errors.append(f"{ctx}: must be an object")
            continue

        entry_id = entry.get("id")
        if not isinstance(entry_id, str) or not entry_id.strip():
            result.errors.append(f"{ctx}: id must be a non-empty string")
            continue
        if entry_id in seen_ids:
            result.errors.append(f"{ctx}: duplicate id {entry_id!r}")
            continue
        seen_ids.add(entry_id)

        rel_path = entry.get("path")
        if not is_safe_rel_path(rel_path):
            result.errors.append(f"{ctx} ({entry_id}): unsafe or invalid path {rel_path!r}")
            continue

        cols = entry.get("cols")
        rows = entry.get("rows")
        cell_size = entry.get("cell_size")
        alpha_cutout = entry.get("alpha_cutout")

        if type(cols) is not int or type(rows) is not int or cols <= 0 or rows <= 0:
            result.errors.append(f"{ctx} ({entry_id}): cols and rows must be positive integers")
            continue
        if (
            not isinstance(cell_size, list)
            or len(cell_size) != 2
            or type(cell_size[0]) is not int
            or type(cell_size[1]) is not int
            or cell_size[0] <= 0
            or cell_size[1] <= 0
            or cell_size[0] % REQUIRED_SUBTILE_SIZE != 0
            or cell_size[1] % REQUIRED_SUBTILE_SIZE != 0
        ):
            result.errors.append(
                f"{ctx} ({entry_id}): cell_size must be [w, h] positive multiples of {REQUIRED_SUBTILE_SIZE}"
            )
            continue
        if type(alpha_cutout) is not bool:
            result.errors.append(f"{ctx} ({entry_id}): alpha_cutout must be a boolean")
            continue

        spr_gfx_id = entry.get("spr_gfx_id")
        if spr_gfx_id is not None:
            if type(spr_gfx_id) is not int or not (0 <= spr_gfx_id <= 255):
                result.errors.append(f"{ctx} ({entry_id}): spr_gfx_id must be an integer in 0..255")
                continue
            if spr_gfx_id in seen_spr_gfx_ids:
                result.errors.append(f"{ctx} ({entry_id}): duplicate spr_gfx_id {spr_gfx_id}")
                continue
            seen_spr_gfx_ids.add(spr_gfx_id)

        high_3bit = entry.get("high_3bit")
        if high_3bit is not None and type(high_3bit) is not bool:
            result.errors.append(f"{ctx} ({entry_id}): high_3bit must be a boolean")
            continue

        cw, ch = cell_size[0], cell_size[1]
        img_path = pack_path / rel_path
        if not img_path.is_file():
            result.errors.append(f"{ctx} ({entry_id}): missing PNG {rel_path}")
            continue

        try:
            w, h, pix = decode_rgba_png(img_path)
        except ValueError as exc:
            result.errors.append(f"{ctx} ({entry_id}): invalid PNG {rel_path}: {exc}")
            continue

        exp_w, exp_h = cols * cw, rows * ch
        if w != exp_w or h != exp_h:
            result.errors.append(
                f"{ctx} ({entry_id}): dimensions {w}x{h} != expected grid {exp_w}x{exp_h} ({cols}x{rows} of {cw}x{ch})"
            )
        if w > max_atlas_dim or h > max_atlas_dim:
            result.errors.append(
                f"{ctx} ({entry_id}): dimensions {w}x{h} exceed max_atlas_dimension {max_atlas_dim}"
            )

        total_bytes += w * h * 4
        result.sprite_sheet_count += 1

        if alpha_cutout:
            metrics = measure_alpha_halo(w, h, pix)
            result.alpha_metrics[entry_id] = metrics
            if metrics["halo_pixels"] > max_halo_pixels:
                result.errors.append(
                    f"{ctx} ({entry_id}): alpha halo check failed ({metrics['halo_pixels']} bright fringe pixels > {max_halo_pixels})"
                )
            if metrics["transparent_pixels"] == 0 or metrics["opaque_pixels"] == 0:
                result.errors.append(
                    f"{ctx} ({entry_id}): alpha_cutout sprite sheet must contain both transparent and opaque pixels"
                )

    if manifest.get("room_shapes") is not None:
        validate_room_shapes(pack_path, manifest["room_shapes"], max_atlas_dim, result)

    # HUD and sprite sheets stay loaded next to either group.
    result.total_decoded_bytes = total_bytes + max(group_bytes.values())
    for group in TILE_GROUPS:
        group_total = total_bytes + group_bytes[group]
        if group_total > max_decoded_bytes:
            result.errors.append(
                f"decoded RGBA bytes {group_total} with group {group} exceed "
                f"max_total_decoded_bytes {max_decoded_bytes}"
            )
        atlas_w, atlas_h = atlas_size(group_slots[group], max_atlas_dim)
        result.group_atlas_bytes[group] = atlas_w * atlas_h * 4
        if atlas_w > max_atlas_dim or atlas_h > max_atlas_dim:
            result.errors.append(
                f"atlas {atlas_w}x{atlas_h} of group {group} exceeds max_atlas_dimension {max_atlas_dim}"
            )
        # The shape library of the rooms is a texture next to the atlas of the group.
        texture_bytes = result.group_atlas_bytes[group] + result.room_shape_bytes
        if texture_bytes > max_decoded_bytes:
            shapes = " with room_shapes" if result.room_shape_bytes else ""
            result.errors.append(
                f"atlas bytes {texture_bytes} of group {group}{shapes} exceed "
                f"max_total_decoded_bytes {max_decoded_bytes}"
            )

    result.ok = len(result.errors) == 0
    return result


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Validate a Moon Pearl 4x HD asset pack.")
    parser.add_argument(
        "--pack",
        type=Path,
        default=Path(__file__).resolve().parents[1] / "app/src/main/assets/hd-pack",
        help="Path to the HD pack directory containing manifest.json",
    )
    parser.add_argument(
        "--max-seam-delta",
        type=float,
        default=DEFAULT_MAX_SEAM_DELTA,
        help=f"Maximum allowed mean RGB wrap-seam delta for repeatable tiles (default: {DEFAULT_MAX_SEAM_DELTA})",
    )
    parser.add_argument(
        "--max-halo-pixels",
        type=int,
        default=DEFAULT_MAX_HALO_PIXELS,
        help=f"Maximum allowed bright alpha-halo edge pixels on cutout sheets (default: {DEFAULT_MAX_HALO_PIXELS})",
    )
    parser.add_argument(
        "--json-out",
        type=Path,
        default=None,
        help="Optional path to write full validation JSON report",
    )
    args = parser.parse_args(argv)

    res = validate_pack(args.pack, max_seam_delta=args.max_seam_delta, max_halo_pixels=args.max_halo_pixels)
    if args.json_out is not None:
        args.json_out.parent.mkdir(parents=True, exist_ok=True)
        args.json_out.write_text(json.dumps(res.to_dict(), indent=2) + "\n", encoding="utf-8")

    status = "PASS" if res.ok else "FAIL"
    print(f"[{status}] HD Pack Validation: {res.pack_dir}")
    print(
        f"  pack_id={res.pack_id} hud_sheets={res.hud_sheet_count} "
        f"terrain_tiles={res.terrain_tile_count} "
        f"sprites={res.sprite_sheet_count} "
        f"decoded_bytes={res.total_decoded_bytes}/{res.max_total_decoded_bytes}"
    )
    for group, count in res.group_tiles.items():
        print(
            f"  group[{group}]: tiles={count}/{HARD_MAX_TERRAIN_TILES} "
            f"atlas_bytes={res.group_atlas_bytes.get(group, 0)}/{res.max_total_decoded_bytes}"
        )
    if res.room_shape_count:
        largest = max(res.group_atlas_bytes.values(), default=0)
        print(
            f"  room_shapes: shapes={res.room_shape_count}/{MAX_ROOM_SHAPES} bytes={res.room_shape_bytes} "
            f"with_largest_atlas={largest + res.room_shape_bytes}/{res.max_total_decoded_bytes}"
        )
    for asset_id, m in sorted(res.alpha_metrics.items()):
        print(
            f"  alpha[{asset_id}]: halo_pixels={m['halo_pixels']} "
            f"opaque={m['opaque_pixels']} transparent={m['transparent_pixels']}"
        )
    for asset_id, m in sorted(res.seam_metrics.items()):
        print(
            f"  seam3x3[{asset_id}]: LR={m['seam_lr']:.2f} TB={m['seam_tb']:.2f} max={m['seam_max']:.2f}"
        )
    if res.errors:
        print("  Errors:")
        for err in res.errors:
            print(f"    - {err}")
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
