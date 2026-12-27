#!/usr/bin/env python3
"""Reproducible pure-Python exporter for Zelda3 assets (`zelda3_assets.dat`).

Exports background tilesets (`kBgGfx`), representative `16x16` Map16/room tile
sheets (`kMap16ToMap8` & `kPredefinedTileData`), Link's 4bpp sprite sheet
(`kLinkGraphics`), key enemy/prop/NPC sprite sheets (`kSprGfx`), HUD icons, and
German/English dialogue fonts (`kDialogueFont`) in both `1x/` and nearest-neighbor
`4x/` RGBA PNGs alongside `catalog.json`.

Uses only the Python 3 standard library (`argparse`, `hashlib`, `json`,
`pathlib`, `struct`, `zlib`) with zero third-party dependencies.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import struct
import zlib
from pathlib import Path
from typing import Any, Iterable, Sequence

# Exact 48-byte signature from moonpearl/external/zelda3/src/assets.h (`kAssets_Sig`)
ASSETS_SIG = bytes([
    90, 101, 108, 100, 97, 51, 95, 118, 48, 32, 32, 32, 32, 32, 10, 0,
    27, 174, 233, 45, 74, 174, 252, 50, 49, 27, 153, 197, 27, 43, 216, 197,
    132, 101, 173, 169, 36, 108, 15, 155, 176, 169, 57, 131, 174, 101, 51, 207,
])
NUM_ASSETS = 165

# Asset indices from moonpearl/external/zelda3/src/assets.h
ASSET_DUNGEON_ROOM_HEADERS = 6
ASSET_DUNGEON_ROOM_HEADERS_OFFS = 7
ASSET_LINK_GRAPHICS = 57
ASSET_MAP32_TO_MAP16_0 = 60
ASSET_SPR_GFX = 64
ASSET_BG_GFX = 65
ASSET_PREDEFINED_TILE_DATA = 69
ASSET_MAP16_TO_MAP8 = 70
ASSET_PALETTE_DUNG_BG_MAIN = 79
ASSET_PALETTE_MAIN_SPR = 80
ASSET_PALETTE_ARMOR_AND_GLOVES = 81
ASSET_PALETTE_SPRITE_AUX3 = 84
ASSET_PALETTE_MISC_SPRITE_INDOORS = 85
ASSET_PALETTE_SPRITE_AUX1 = 86
ASSET_PALETTE_OVERWORLD_BG_MAIN = 87
ASSET_PALETTE_OVERWORLD_BG_AUX12 = 88
ASSET_PALETTE_OVERWORLD_BG_AUX3 = 89
ASSET_HUD_PAL_DATA = 92
ASSET_DIALOGUE_FONT = 95
ASSET_DIALOGUE_MAP = 96
ASSET_OVERWORLD_HIBYTES_COMP = 105
ASSET_OVERWORLD_LOBYTES_COMP = 106
ASSET_OVERWORLD_AUX_TILE_THEMES = 108
ASSET_OVERWORLD_BG_PALETTES = 109

# Tables from moonpearl/external/zelda3/src/load_gfx.c & dungeon.c
K_MAIN_TILESETS: dict[int, tuple[int, ...]] = {
    3:  (0, 1, 19, 7, 14, 35, 28, 15),   # Link's House / indoor
    4:  (0, 1, 16, 7, 14, 33, 24, 15),   # Hyrule Castle
    5:  (0, 1, 16, 9, 14, 32, 25, 15),   # Eastern Palace
    32: (58, 59, 60, 61, 83, 77, 62, 91), # Light World Overworld
    33: (66, 67, 68, 69, 32, 43, 63, 89), # Dark World Overworld
}

K_AUX_TILESETS: dict[int, tuple[int, int, int, int]] = {
    3:  (7, 0, 35, 28),
    4:  (7, 0, 33, 24),
    5:  (9, 0, 32, 25),
    32: (0, 0, 0, 0),
    36: (0, 82, 73, 0),
    37: (0, 85, 74, 0),
    39: (0, 81, 78, 0),
    41: (0, 80, 75, 0),
    42: (0, 83, 77, 0),
    62: (0, 45, 46, 0),
}

K_OW_BG_PAL_INFO: list[tuple[int, int, int]] = [
    (0, -1, 7), (0, 1, 7), (0, 2, 7), (0, 3, 7), (0, 4, 7), (0, 5, 7), (0, 6, 7), (7, 6, 5),
    (0, 8, 7), (0, 9, 7), (0, 10, 7), (0, 11, 7), (0, -1, 7), (0, -1, 7), (3, 4, 7), (4, 4, 3),
    (16, -1, 6), (16, 1, 6), (16, 17, 6), (16, 3, 6), (16, 4, 6), (16, 5, 6), (16, 6, 6), (18, 19, 4),
    (18, 5, 4), (16, 9, 6), (16, 11, 6), (16, 12, 6), (16, 13, 6), (16, 14, 6), (16, 15, 6),
]

# DungPalInfo[idx] = (pal0, pal1, pal2, pal3) from dungeon.c
K_DUNG_PAL_INFOS: dict[int, tuple[int, int, int, int]] = {
    11: (6, 0, 6, 7),   # Eastern Palace
    21: (4, 0, 3, 1),   # Link's House
    29: (28, 0, 3, 1),  # Hyrule Castle
}

HIGH_3BIT_SPRITE_SHEETS = frozenset({0x52, 0x53, 0x5a, 0x5b, 0x5c, 0x5e, 0x5f})

# Per-tile HUD palette index (0..7) for the 384 tiles in kSprGfx [106, 107, 105],
# matching moonpearl/external/zelda3/assets/palette_usage.bin and hud.c.
HUD_TILE_PALETTES_384 = (
    # Slot 0: kSprGfx[106] (128 tiles)
    "11111111110000000000000000000000"
    "00000000000000000000000000000000"
    "00000000000000000000000000000000"
    "00000000000000000000000000000000"
    # Slot 1: kSprGfx[107] (128 tiles)
    "22111111331212221111111111330335"
    "22120000105511002311000033223322"
    "22000000022222222222200022220000"
    "33222222330033111111111100110000"
    # Slot 2: kSprGfx[105] (128 tiles)
    "55540000100000005555000010000010"
    "55000000000000000000111111111110"
    "00000000000000000000000000000000"
    "00000000000000000000000000000000"
)

# Representative 2x2 (16x16) blocks from kPredefinedTileData (word-indexed via byte_off // 2).
# Different dungeon objects store tiles in different orders (see dungeon.c):
# - "floor_a" / "floor_b": RoomDraw_A_Many32x32Blocks (row-major 4x2)
# - "2x2": RoomDraw_Rightwards2x2 (col-major 2x2: [TL, BL, TR, BR])
# - "nx4_top" / "nx4_bot": RoomDraw_Object_Nx4 (col-major Nx4: top/bot 2 rows of 2 cols)
# - "4x2_l" / "4x2_r": RoomDraw_Downwards4x2 (row-major 4x2: left/right 16x16)
# - "row4_tl" / "row4_tr" / "row4_bl" / "row4_br": row-major 4-wide (e.g. Object_Draw_5x4 bed)
# - "door4x3_tl" / "door4x3_tr": Object_Draw_DoorUp_4x3 (col-major 4x3)
INDOOR_LINKS_HOUSE_BLOCKS: list[tuple[str, int, str]] = [
    ("floor_wood_a", 0x30, "floor_a"),
    ("floor_wood_b", 0x30, "floor_b"),
    ("floor_carpet_a", 0x10, "floor_a"),
    ("floor_void", 0xE0, "floor_a"),
    ("wall_horz_top", 0x2E8, "nx4_top"),
    ("wall_horz_bot", 0x2E8, "nx4_bot"),
    ("wall_vert_left", 0x378, "4x2_l"),
    ("wall_vert_right", 0x378, "4x2_r"),
    ("corner_nw_tl", 0xB66, "nx4_top"),
    ("corner_nw_tr", 0xB66 + 16, "nx4_top"),
    ("corner_nw_bl", 0xB66, "nx4_bot"),
    ("corner_nw_br", 0xB66 + 16, "nx4_bot"),
    ("bed_tl", 0xEF6, "row4_tl"),
    ("bed_tr", 0xEF6, "row4_tr"),
    ("table_tl", 0xEDE, "row4_tl"),
    ("table_tr", 0xEDE, "row4_tr"),
    ("table_bl", 0xEDE, "row4_bl"),
    ("table_br", 0xEDE, "row4_br"),
    ("chair", 0xF6A, "2x2"),
    ("plate_on_table", 0xFA2, "2x2"),
    ("pot", 0xE82, "2x2"),
    ("torch_lit", 0xECA, "2x2"),
    ("chest_closed", 0x149C, "2x2"),
    ("chest_open", 0x14A4, "2x2"),
    ("door_north_tl", 0x2716, "door4x3_tl"),
    ("door_north_tr", 0x2716, "door4x3_tr"),
    ("pillar_top", 0x9B8, "nx4_top"),
    ("pillar_bot", 0x9B8, "nx4_bot"),
    ("stairs_up_tl", 0x1088, "nx4_top"),
    ("stairs_up_tr", 0x1088 + 16, "nx4_top"),
    ("stairs_up_bl", 0x1088, "nx4_bot"),
    ("stairs_up_br", 0x1088 + 16, "nx4_bot"),
]

DUNGEON_SAMPLE_BLOCKS: list[tuple[str, int, str]] = [
    ("castle_floor_a", 0x70, "floor_a"),
    ("castle_floor_b", 0x70, "floor_b"),
    ("palace_floor_a", 0x10, "floor_a"),
    ("palace_floor_b", 0x10, "floor_b"),
    ("floor_checkered_a", 0x20, "floor_a"),
    ("floor_stone_a", 0x50, "floor_a"),
    ("floor_spike_pit", 0x5AA, "2x2"),
    ("floor_void", 0xE0, "floor_a"),
    ("wall_horz_top", 0x2E8, "nx4_top"),
    ("wall_horz_bot", 0x2E8, "nx4_bot"),
    ("wall_horz_alt_top", 0x2F8, "nx4_top"),
    ("wall_horz_alt_bot", 0x2F8, "nx4_bot"),
    ("wall_vert_left", 0x378, "4x2_l"),
    ("wall_vert_right", 0x378, "4x2_r"),
    ("pillar_top", 0x9B8, "nx4_top"),
    ("pillar_bot", 0x9B8, "nx4_bot"),
    ("torch_lit", 0xECA, "2x2"),
    ("pot", 0xE82, "2x2"),
    ("block_push", 0x1488, "2x2"),
    ("chest_closed", 0x149C, "2x2"),
    ("chest_open", 0x14A4, "2x2"),
    ("star_tile_off", 0xEA2, "2x2"),
    ("star_tile_on", 0xE9A, "2x2"),
    ("floor_switch", 0xEAA, "2x2"),
    ("peg_blue", 0x1F52, "2x2"),
    ("peg_red", 0x1F5A, "2x2"),
    ("stairs_up_tl", 0x1088, "nx4_top"),
    ("stairs_up_tr", 0x1088 + 16, "nx4_top"),
    ("stairs_up_bl", 0x1088, "nx4_bot"),
    ("stairs_up_br", 0x1088 + 16, "nx4_bot"),
    ("door_north_tl", 0x2716, "door4x3_tl"),
    ("door_north_tr", 0x2716, "door4x3_tr"),
]

# Key HUD items assembled from hud.c (tile words are [TL, TR, BL, BR])
HUD_ASSEMBLED_ITEMS: list[tuple[str, tuple[int, int, int, int]]] = [
    ("bow", (0x28ba, 0x28e9, 0x28e8, 0x28cb)),
    ("silver_bow", (0x28ba, 0x28bb, 0x24ca, 0x28cb)),
    ("boomerang_blue", (0x2cb8, 0x2cb9, 0x2cf5, 0x2cc9)),
    ("boomerang_red", (0x24b8, 0x24b9, 0x24f5, 0x24c9)),
    ("hookshot", (0x24f5, 0x24f6, 0x24c0, 0x24f5)),
    ("bombs", (0x2cb2, 0x2cb3, 0x2cc2, 0x6cc2)),
    ("mushroom", (0x2444, 0x2445, 0x2446, 0x2447)),
    ("magic_powder", (0x203b, 0x203c, 0x203d, 0x203e)),
    ("fire_rod", (0x24b0, 0x24b1, 0x24c0, 0x24c1)),
    ("ice_rod", (0x2cb0, 0x2cbe, 0x2cc0, 0x2cc1)),
    ("bombos", (0x287d, 0x287e, 0xe87e, 0xe87d)),
    ("ether", (0x2876, 0x2877, 0xe877, 0xe876)),
    ("quake", (0x2866, 0x2867, 0xe867, 0xe866)),
    ("lamp", (0x24bc, 0x24bd, 0x24cc, 0x24cd)),
    ("hammer", (0x20b6, 0x20b7, 0x20c6, 0x20c7)),
    ("flute", (0x2cd4, 0x2cd5, 0x2ce4, 0x2ce5)),
    ("bug_net", (0x3c40, 0x3c41, 0x2842, 0x3c43)),
    ("book_mudora", (0x3ca5, 0x3ca6, 0x3cd8, 0x3cd9)),
    ("bottle_empty", (0x2837, 0x2838, 0x2cc3, 0x2cd3)),
    ("bottle_red", (0x24d2, 0x64d2, 0x24e2, 0x24e3)),
    ("bottle_green", (0x3cd2, 0x7cd2, 0x3ce2, 0x3ce3)),
    ("bottle_blue", (0x2cd2, 0x6cd2, 0x2ce2, 0x2ce3)),
    ("cane_somaria", (0x24dc, 0x24dd, 0x24ec, 0x24ed)),
    ("cane_byrna", (0x2cdc, 0x2cdd, 0x2cec, 0x2ced)),
    ("magic_cape", (0x24b4, 0x24b5, 0x24c4, 0x24c5)),
    ("magic_mirror", (0x28de, 0x28df, 0x28ee, 0x28ef)),
    ("power_glove", (0x2130, 0x2131, 0x2140, 0x2141)),
    ("titans_mitt", (0x28da, 0x28db, 0x28ea, 0x28eb)),
    ("pegasus_boots", (0x3429, 0x342a, 0x342b, 0x342c)),
    ("zoras_flippers", (0x2c9a, 0x2c9b, 0x2c9d, 0x2c9e)),
    ("moon_pearl", (0x2433, 0x2434, 0x2435, 0x2436)),
    ("pendant_courage", (0x252b, 0x252c, 0x252d, 0x252e)),
    ("pendant_power", (0x2d2b, 0x2d2c, 0x2d2d, 0x2d2e)),
    ("pendant_wisdom", (0x3d2b, 0x3d2c, 0x3d2d, 0x3d2e)),
    ("sword_master", (0x2c8a, 0x2c65, 0x2474, 0x3d26)),
    ("shield_mirror", (0x2880, 0x2881, 0x288d, 0x288e)),
]


def _png_chunk(tag: bytes, payload: bytes) -> bytes:
    crc = zlib.crc32(tag + payload) & 0xFFFFFFFF
    return struct.pack(">I", len(payload)) + tag + payload + struct.pack(">I", crc)


def encode_rgba_png(width: int, height: int, rgba_pixels: bytes) -> bytes:
    """Encode tight RGBA bytes (`width * height * 4`) as a standard PNG."""
    expected = width * height * 4
    if len(rgba_pixels) != expected:
        raise ValueError(f"Expected {expected} RGBA bytes, got {len(rgba_pixels)}")
    stride = width * 4
    raw = bytearray()
    for y in range(height):
        raw.append(0)  # Filter type 0 (None)
        start = y * stride
        raw.extend(rgba_pixels[start : start + stride])
    ihdr = struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0)
    idat = zlib.compress(bytes(raw), level=6)
    return b"".join([
        b"\x89PNG\r\n\x1a\n",
        _png_chunk(b"IHDR", ihdr),
        _png_chunk(b"IDAT", idat),
        _png_chunk(b"IEND", b""),
    ])


def decode_rgba_png(png_bytes: bytes) -> tuple[int, int, bytes]:
    """Decode an 8-bit RGBA PNG into `(width, height, rgba_bytes)`."""
    if not png_bytes.startswith(b"\x89PNG\r\n\x1a\n"):
        raise ValueError("Invalid PNG signature")
    pos = 8
    width = height = 0
    idat_parts: list[bytes] = []
    while pos < len(png_bytes):
        length = struct.unpack_from(">I", png_bytes, pos)[0]
        tag = png_bytes[pos + 4 : pos + 8]
        payload = png_bytes[pos + 8 : pos + 8 + length]
        crc_expected = struct.unpack_from(">I", png_bytes, pos + 8 + length)[0]
        crc_actual = zlib.crc32(tag + payload) & 0xFFFFFFFF
        if crc_actual != crc_expected:
            raise ValueError(f"CRC mismatch in PNG chunk {tag!r}")
        pos += 12 + length
        if tag == b"IHDR":
            width, height, bit_depth, color_type, comp, flt, interlace = struct.unpack(">IIBBBBB", payload)
            if (bit_depth, color_type, comp, flt, interlace) != (8, 6, 0, 0, 0):
                raise ValueError(f"Unsupported PNG format: {(bit_depth, color_type, comp, flt, interlace)}")
        elif tag == b"IDAT":
            idat_parts.append(payload)
        elif tag == b"IEND":
            break
    raw = zlib.decompress(b"".join(idat_parts))
    stride = width * 4
    out = bytearray(height * stride)
    bpp = 4
    for y in range(height):
        src_row = y * (stride + 1)
        filt = raw[src_row]
        row_in = raw[src_row + 1 : src_row + 1 + stride]
        dst_row = y * stride
        for x in range(stride):
            val = row_in[x]
            a = out[dst_row + x - bpp] if x >= bpp else 0
            b = out[dst_row - stride + x] if y > 0 else 0
            c = out[dst_row - stride + x - bpp] if (y > 0 and x >= bpp) else 0
            if filt == 0:
                recon = val
            elif filt == 1:
                recon = (val + a) & 0xFF
            elif filt == 2:
                recon = (val + b) & 0xFF
            elif filt == 3:
                recon = (val + ((a + b) >> 1)) & 0xFF
            elif filt == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                pr = a if (pa <= pb and pa <= pc) else (b if pb <= pc else c)
                recon = (val + pr) & 0xFF
            else:
                raise ValueError(f"Unsupported PNG filter {filt}")
            out[dst_row + x] = recon
    return width, height, bytes(out)


def scale_rgba_nearest(width: int, height: int, rgba: bytes, scale: int) -> tuple[int, int, bytes]:
    """Scale an RGBA image by an integer factor using crisp nearest-neighbor."""
    if scale == 1:
        return width, height, rgba
    if scale < 1:
        raise ValueError(f"Scale must be >= 1, got {scale}")
    out_w = width * scale
    out_h = height * scale
    out = bytearray(out_w * out_h * 4)
    in_stride = width * 4
    out_stride = out_w * 4
    for y in range(height):
        row_base = y * in_stride
        scaled_row = bytearray(out_stride)
        for x in range(width):
            px = rgba[row_base + x * 4 : row_base + x * 4 + 4]
            dst_x = x * scale * 4
            for s in range(scale):
                scaled_row[dst_x + s * 4 : dst_x + s * 4 + 4] = px
        for sy in range(scale):
            dst_row = (y * scale + sy) * out_stride
            out[dst_row : dst_row + out_stride] = scaled_row
    return out_w, out_h, bytes(out)


def bgr555_to_rgb(color15: int) -> tuple[int, int, int]:
    """Convert a 15-bit SNES BGR555 color to 8-bit RGB using bit-replication."""
    r = color15 & 0x1F
    g = (color15 >> 5) & 0x1F
    b = (color15 >> 10) & 0x1F
    return ((r << 3) | (r >> 2), (g << 3) | (g >> 2), (b << 3) | (b >> 2))


def decompress_snes(src: bytes, offset_is_be: bool = False) -> bytes:
    """Decompress SNES LZ/RLE compressed graphics/map block (`Decompress` / `Decompress_bank02`)."""
    dst = bytearray()
    pos = 0
    src_len = len(src)
    while pos < src_len:
        cmd = src[pos]
        pos += 1
        if cmd == 0xFF:
            return bytes(dst)
        if (cmd & 0xE0) != 0xE0:
            length = (cmd & 0x1F) + 1
            op = cmd & 0xE0
        else:
            length = ((cmd & 3) << 8) + src[pos] + 1
            pos += 1
            op = (cmd << 3) & 0xE0

        if op == 0x00:
            dst.extend(src[pos : pos + length])
            pos += length
        elif op & 0x80:
            offs = ((src[pos] << 8) | src[pos + 1]) if offset_is_be else (src[pos] | (src[pos + 1] << 8))
            pos += 2
            for _ in range(length):
                dst.append(dst[offs])
                offs += 1
        elif not (op & 0x40):
            val = src[pos]
            pos += 1
            dst.extend([val] * length)
        elif not (op & 0x20):
            lo = src[pos]
            hi = src[pos + 1]
            pos += 2
            for idx in range(length):
                dst.append(lo if (idx & 1) == 0 else hi)
        else:
            val = src[pos]
            pos += 1
            for _ in range(length):
                dst.append(val)
                val = (val + 1) & 0xFF
    raise ValueError("Unexpected end of compressed SNES stream without 0xFF terminator")


def find_index_in_memblk(blk: bytes, idx: int) -> bytes:
    """Extract element `idx` from a packed 16-bit or 32-bit offset table (`FindIndexInMemblk`)."""
    if len(blk) < 2:
        raise IndexError("Packed memblk too small")
    end = len(blk) - 2
    mx = struct.unpack_from("<H", blk, end)[0]
    if mx < 8192:
        if idx > mx or mx * 2 > end:
            raise IndexError(f"Index {idx} out of range (max {mx})")
        left = mx * 2 if idx == 0 else mx * 2 + struct.unpack_from("<H", blk, idx * 2 - 2)[0]
        right = end if idx == mx else mx * 2 + struct.unpack_from("<H", blk, idx * 2)[0]
    else:
        mx -= 8192
        if idx > mx or mx * 4 > end:
            raise IndexError(f"Index {idx} out of range (max {mx})")
        left = mx * 4 if idx == 0 else mx * 4 + struct.unpack_from("<I", blk, idx * 4 - 4)[0]
        right = end if idx == mx else mx * 4 + struct.unpack_from("<I", blk, idx * 4)[0]
    if left > right or right > end:
        raise ValueError(f"Corrupt memblk offsets ({left}, {right}) for index {idx}")
    return blk[left:right]


def count_memblk_entries(blk: bytes) -> int:
    """Return the number of entries in a packed memblk."""
    if len(blk) < 2:
        return 0
    mx = struct.unpack_from("<H", blk, len(blk) - 2)[0]
    return (mx - 8192 + 1) if mx >= 8192 else (mx + 1)


class ZeldaAssets:
    """Parser and decoder for `zelda3_assets.dat`."""

    def __init__(self, data: bytes) -> None:
        min_header = 16 + 32 + 32 + 8 + NUM_ASSETS * 4
        if len(data) < min_header or data[:48] != ASSETS_SIG:
            raise ValueError("Invalid zelda3_assets.dat header or signature")
        num_assets, extra_hdr = struct.unpack_from("<II", data, 80)
        if num_assets != NUM_ASSETS:
            raise ValueError(f"Expected {NUM_ASSETS} assets, got {num_assets}")
        sizes = struct.unpack_from(f"<{NUM_ASSETS}I", data, 88)
        offset = 88 + NUM_ASSETS * 4 + extra_hdr
        self.data = data
        self.slices: list[tuple[int, int]] = []
        for size in sizes:
            offset = (offset + 3) & ~3
            if offset + size > len(data):
                raise ValueError("Assets file corruption: slice past EOF")
            self.slices.append((offset, size))
            offset += size

    @classmethod
    def from_file(cls, path: Path) -> "ZeldaAssets":
        return cls(path.read_bytes())

    def get_bytes(self, asset_idx: int) -> bytes:
        off, size = self.slices[asset_idx]
        return self.data[off : off + size]

    def get_uint16_array(self, asset_idx: int) -> list[int]:
        raw = self.get_bytes(asset_idx)
        return list(struct.unpack_from(f"<{len(raw) // 2}H", raw, 0))

    def find_in_asset(self, asset_idx: int, item_idx: int) -> bytes:
        return find_index_in_memblk(self.get_bytes(asset_idx), item_idx)

    def get_bg_sheet_raw(self, idx: int) -> bytes:
        return decompress_snes(self.find_in_asset(ASSET_BG_GFX, idx), offset_is_be=False)

    def get_spr_sheet_raw(self, idx: int) -> bytes:
        raw = self.find_in_asset(ASSET_SPR_GFX, idx)
        if idx < 103 and len(raw) == 0x600:
            return raw
        return decompress_snes(raw, offset_is_be=False)


def decode_tile_2bpp(data: bytes, offset: int) -> list[int]:
    """Decode one 8x8 2bpp planar tile (16 bytes) into 64 indices (0..3)."""
    pixels = [0] * 64
    for y in range(8):
        d0 = data[offset + y * 2]
        d1 = data[offset + y * 2 + 1]
        row = y * 8
        for px in range(8):
            bit = 7 - px
            pixels[row + px] = ((d0 >> bit) & 1) | (((d1 >> bit) & 1) << 1)
    return pixels


def decode_tile_3bpp(data: bytes, offset: int) -> list[int]:
    """Decode one 8x8 3bpp planar tile (24 bytes) into 64 indices (0..7)."""
    pixels = [0] * 64
    for y in range(8):
        d0 = data[offset + y * 2]
        d1 = data[offset + y * 2 + 1]
        d2 = data[offset + 16 + y]
        row = y * 8
        for px in range(8):
            bit = 7 - px
            pixels[row + px] = ((d0 >> bit) & 1) | (((d1 >> bit) & 1) << 1) | (((d2 >> bit) & 1) << 2)
    return pixels


def decode_tile_4bpp(data: bytes, offset: int) -> list[int]:
    """Decode one 8x8 4bpp planar tile (32 bytes) into 64 indices (0..15)."""
    pixels = [0] * 64
    for y in range(8):
        d0 = data[offset + y * 2]
        d1 = data[offset + y * 2 + 1]
        d2 = data[offset + 16 + y * 2]
        d3 = data[offset + 16 + y * 2 + 1]
        row = y * 8
        for px in range(8):
            bit = 7 - px
            pixels[row + px] = (
                ((d0 >> bit) & 1)
                | (((d1 >> bit) & 1) << 1)
                | (((d2 >> bit) & 1) << 2)
                | (((d3 >> bit) & 1) << 3)
            )
    return pixels


def decode_tileset_grid(data: bytes, bpp: int, cols: int = 16) -> tuple[int, int, list[list[int]]]:
    """Decode packed planar tiles into `(width, height, list_of_8x8_tiles)`."""
    bytes_per_tile = {2: 16, 3: 24, 4: 32}[bpp]
    decoder = {2: decode_tile_2bpp, 3: decode_tile_3bpp, 4: decode_tile_4bpp}[bpp]
    num_tiles = len(data) // bytes_per_tile
    rows = (num_tiles + cols - 1) // cols
    tiles = [decoder(data, i * bytes_per_tile) for i in range(num_tiles)]
    return cols * 8, rows * 8, tiles


def render_tiles_to_rgba(
    tiles: Sequence[Sequence[int]],
    cols: int,
    palette_rgba: Sequence[tuple[int, int, int, int]],
    tile_palettes: Sequence[Sequence[tuple[int, int, int, int]]] | None = None,
) -> tuple[int, int, bytes]:
    """Render 8x8 indexed tiles onto an RGBA canvas."""
    rows = (len(tiles) + cols - 1) // cols
    width = cols * 8
    height = rows * 8
    out = bytearray(width * height * 4)
    for idx, tile in enumerate(tiles):
        tx = (idx % cols) * 8
        ty = (idx // cols) * 8
        pal = tile_palettes[idx] if tile_palettes is not None else palette_rgba
        for y in range(8):
            dst_base = ((ty + y) * width + tx) * 4
            src_base = y * 8
            for x in range(8):
                r, g, b, a = pal[tile[src_base + x]]
                out[dst_base + x * 4 + 0] = r
                out[dst_base + x * 4 + 1] = g
                out[dst_base + x * 4 + 2] = b
                out[dst_base + x * 4 + 3] = a
    return width, height, bytes(out)


def palette_from_snes(
    colors15: Sequence[int],
    transparent_zero: bool = True,
    zero_color15: int = 0,
) -> list[tuple[int, int, int, int]]:
    """Build an RGBA palette list from 15-bit SNES colors."""
    out: list[tuple[int, int, int, int]] = []
    if transparent_zero:
        out.append((0, 0, 0, 0))
    else:
        r, g, b = bgr555_to_rgb(zero_color15)
        out.append((r, g, b, 255))
    for c in colors15:
        r, g, b = bgr555_to_rgb(c)
        out.append((r, g, b, 255))
    return out


def build_ow_cgram(
    assets: ZeldaAssets,
    ow_palette_mode: int,
    ow_bg_pal_idx: int,
    bg_zero_color15: int,
) -> list[list[tuple[int, int, int, int]]]:
    """Construct CGRAM BG palettes 0..7 (16 RGBA entries each) for an Overworld area."""
    cgram: list[list[int]] = [[bg_zero_color15] + [0] * 15 for _ in range(8)]
    ow_main = assets.get_uint16_array(ASSET_PALETTE_OVERWORLD_BG_MAIN)
    ow_aux12 = assets.get_uint16_array(ASSET_PALETTE_OVERWORLD_BG_AUX12)
    ow_aux3 = assets.get_uint16_array(ASSET_PALETTE_OVERWORLD_BG_AUX3)

    # Palette_Load_OWBGMain -> palettes 2..6, colors 1..7
    base_main = ow_palette_mode * 35
    for p in range(5):
        cgram[2 + p][1:8] = ow_main[base_main + p * 7 : base_main + (p + 1) * 7]

    aux1_idx, aux2_idx, aux3_idx = K_OW_BG_PAL_INFO[ow_bg_pal_idx]
    if aux1_idx >= 0:
        for p in range(3):
            cgram[2 + p][9:16] = ow_aux12[aux1_idx * 21 + p * 7 : aux1_idx * 21 + (p + 1) * 7]
    if aux2_idx >= 0:
        for p in range(3):
            cgram[5 + p][9:16] = ow_aux12[aux2_idx * 21 + p * 7 : aux2_idx * 21 + (p + 1) * 7]
    if aux3_idx >= 0:
        cgram[7][1:8] = ow_aux3[aux3_idx * 7 : (aux3_idx + 1) * 7]

    out: list[list[tuple[int, int, int, int]]] = []
    for p in range(8):
        pal_rgba = [(0, 0, 0, 0)] * 16
        r0, g0, b0 = bgr555_to_rgb(cgram[p][0])
        pal_rgba[0] = (r0, g0, b0, 255)
        for c_idx in range(1, 16):
            r, g, b = bgr555_to_rgb(cgram[p][c_idx])
            pal_rgba[c_idx] = (r, g, b, 255)
        out.append(pal_rgba)
    return out


def build_dungeon_cgram(
    assets: ZeldaAssets,
    palette_main_indoors: int,
    bg_zero_color15: int = 0,
) -> list[list[tuple[int, int, int, int]]]:
    """Construct CGRAM BG palettes 0..7 (16 RGBA entries each) for an indoor/dungeon room."""
    cgram: list[list[int]] = [[bg_zero_color15] + [0] * 15 for _ in range(8)]
    dung_main = assets.get_uint16_array(ASSET_PALETTE_DUNG_BG_MAIN)
    base = (palette_main_indoors >> 1) * 90
    for p in range(6):
        cgram[2 + p][1:16] = dung_main[base + p * 15 : base + (p + 1) * 15]

    out: list[list[tuple[int, int, int, int]]] = []
    for p in range(8):
        pal_rgba = [(0, 0, 0, 0)] * 16
        r0, g0, b0 = bgr555_to_rgb(cgram[p][0])
        pal_rgba[0] = (r0, g0, b0, 255)
        for c_idx in range(1, 16):
            r, g, b = bgr555_to_rgb(cgram[p][c_idx])
            pal_rgba[c_idx] = (r, g, b, 255)
        out.append(pal_rgba)
    return out


def load_bg_vram_512(
    assets: ZeldaAssets,
    main_tile_theme_index: int,
    aux_tile_theme_index: int,
    animated_bg_pack: int | None = None,
) -> list[list[int]]:
    """Build the 512 4bpp 8x8 BG tiles (`vram[0x2000..0x3fff]`) for a scene."""
    mt = K_MAIN_TILESETS[main_tile_theme_index]
    at = K_AUX_TILESETS[aux_tile_theme_index]
    slot_packs = [
        (7, mt[0]),
        (6, mt[1]),
        (5, mt[2]),
        (4, at[0] if at[0] else mt[3]),
        (3, at[1] if at[1] else mt[4]),
        (2, at[2] if at[2] else mt[5]),
        (1, at[3] if at[3] else mt[6]),
        (0, animated_bg_pack if animated_bg_pack is not None else mt[7]),
    ]
    vram_tiles: list[list[int]] = []
    for slot, bg_pack in slot_packs:
        raw = assets.get_bg_sheet_raw(bg_pack)
        is_high = (slot in (7, 2, 3, 4)) if (main_tile_theme_index >= 0x20) else (slot >= 4)
        if animated_bg_pack is not None and slot == 0:
            is_high = False  # DecompressAnimatedOverworldTiles uses Do3To4Low16Bit
        for tile_idx in range(64):
            tile = decode_tile_3bpp(raw, tile_idx * 24)
            if is_high:
                tile = [0 if px == 0 else px + 8 for px in tile]
            vram_tiles.append(tile)
    return vram_tiles


def render_map16_grid(
    entries: Sequence[tuple[str | int, tuple[int, int, int, int]]],
    vram_tiles: Sequence[Sequence[int]],
    cgram: Sequence[Sequence[tuple[int, int, int, int]]],
    cols: int = 16,
) -> tuple[int, int, bytes]:
    """Assemble 16x16 metatiles `(TL, TR, BL, BR)` into a `cols*16` wide RGBA canvas."""
    rows = (len(entries) + cols - 1) // cols
    width = cols * 16
    height = rows * 16
    out = bytearray(width * height * 4)

    for idx, (_label, corners) in enumerate(entries):
        bx = (idx % cols) * 16
        by = (idx // cols) * 16
        for corner_idx, word in enumerate(corners):
            tile_id = word & 0x3FF
            pal_idx = (word >> 10) & 7
            h_flip = bool(word & 0x4000)
            v_flip = bool(word & 0x8000)
            cx = bx + (8 if (corner_idx & 1) else 0)
            cy = by + (8 if (corner_idx & 2) else 0)
            tile = vram_tiles[tile_id & 0x1FF]
            pal = cgram[pal_idx]
            for py in range(8):
                sy = 7 - py if v_flip else py
                dst_row = ((cy + py) * width + cx) * 4
                for px in range(8):
                    sx = 7 - px if h_flip else px
                    r, g, b, a = pal[tile[sy * 8 + sx]]
                    out[dst_row + px * 4 + 0] = r
                    out[dst_row + px * 4 + 1] = g
                    out[dst_row + px * 4 + 2] = b
                    out[dst_row + px * 4 + 3] = a
    return width, height, bytes(out)


def collect_ow_area_map16_ids(assets: ZeldaAssets, areas: Iterable[int]) -> list[int]:
    """Extract sorted unique Map16 IDs used in the given Overworld area indices."""
    map32_tabs = [assets.get_bytes(ASSET_MAP32_TO_MAP16_0 + q) for q in range(4)]
    seen: list[int] = []
    seen_set: set[int] = set()
    for area in areas:
        hib = decompress_snes(assets.find_in_asset(ASSET_OVERWORLD_HIBYTES_COMP, area), offset_is_be=True)
        lob = decompress_snes(assets.find_in_asset(ASSET_OVERWORLD_LOBYTES_COMP, area), offset_is_be=True)
        for i in range(len(lob)):
            m32 = lob[i] | (hib[i] << 8)
            blk = (m32 // 4) * 6
            sub = m32 % 4
            for q in range(4):
                b = map32_tabs[q][blk : blk + 6]
                if sub == 0:
                    m16 = b[0] | ((b[4] >> 4) << 8)
                elif sub == 1:
                    m16 = b[1] | ((b[4] & 0xF) << 8)
                elif sub == 2:
                    m16 = b[2] | ((b[5] >> 4) << 8)
                else:
                    m16 = b[3] | ((b[5] & 0xF) << 8)
                if m16 not in seen_set and m16 < 3752:
                    seen_set.add(m16)
                    seen.append(m16)
    return seen


def infer_tile_palettes_from_words(
    words: Sequence[int],
    default_pal: int = 2,
    num_tiles: int = 512,
) -> list[int]:
    """Infer the most common CGRAM palette (2..7) per VRAM tile index from tilemap words."""
    counts: list[dict[int, int]] = [{} for _ in range(num_tiles)]
    for w in words:
        tid = w & 0x3FF
        pal = (w >> 10) & 7
        if tid < num_tiles and pal >= 2:
            d = counts[tid]
            d[pal] = d.get(pal, 0) + 1
    result = [default_pal] * num_tiles
    for tid, d in enumerate(counts):
        if d:
            result[tid] = max(d.items(), key=lambda kv: kv[1])[0]
    return result


def get_sprite_palette_7(
    assets: ZeldaAssets,
    pal_base: int,
    high_3bit: bool,
    pal_subidx: int = 0,
) -> list[tuple[int, int, int, int]]:
    """Build an 8-entry transparent-zero RGBA sprite palette matching `sprite_sheets.py`."""
    pal_idx = pal_base * 2 + (1 if high_3bit else 0)
    colors15: list[int]
    if pal_idx == 0:
        aux3 = assets.get_uint16_array(ASSET_PALETTE_SPRITE_AUX3)
        colors15 = aux3[pal_subidx * 7 : pal_subidx * 7 + 7]
    elif pal_idx == 1:
        misc = assets.get_uint16_array(ASSET_PALETTE_MISC_SPRITE_INDOORS)
        if pal_subidx < 11:
            colors15 = misc[pal_subidx * 7 : pal_subidx * 7 + 7]
        else:
            dung = assets.get_uint16_array(ASSET_PALETTE_DUNG_BG_MAIN)
            colors15 = dung[(pal_subidx - 11) * 90 : (pal_subidx - 11) * 90 + 7]
    elif 2 <= pal_idx <= 9:
        main_spr = assets.get_uint16_array(ASSET_PALETTE_MAIN_SPR)
        o = pal_subidx * 60 + ((pal_idx - 2) >> 1) * 15 + (pal_idx & 1) * 8
        colors15 = main_spr[o : o + 7]
    elif pal_idx in (10, 12):
        aux1 = assets.get_uint16_array(ASSET_PALETTE_SPRITE_AUX1)
        colors15 = aux1[pal_subidx * 7 : pal_subidx * 7 + 7]
    elif pal_idx == 13:
        misc = assets.get_uint16_array(ASSET_PALETTE_MISC_SPRITE_INDOORS)
        colors15 = misc[pal_subidx * 7 : pal_subidx * 7 + 7]
    elif pal_idx == 14:
        armor = assets.get_uint16_array(ASSET_PALETTE_ARMOR_AND_GLOVES)
        colors15 = armor[1:8]
    else:
        armor = assets.get_uint16_array(ASSET_PALETTE_ARMOR_AND_GLOVES)
        colors15 = armor[9:16]
    return palette_from_snes(colors15, transparent_zero=True)


def build_hud_palettes(assets: ZeldaAssets, hud_palette_set: int = 0) -> list[list[tuple[int, int, int, int]]]:
    """Return 8 4-color transparent-zero HUD RGBA palettes from `kHudPalData`."""
    hud_pal = assets.get_uint16_array(ASSET_HUD_PAL_DATA)
    base = hud_palette_set * 32
    pals: list[list[tuple[int, int, int, int]]] = []
    for i in range(8):
        c15 = hud_pal[base + i * 4 : base + (i + 1) * 4]
        pals.append(palette_from_snes(c15[1:4], transparent_zero=True))
    return pals


def export_all(
    assets_path: Path,
    out_dir: Path,
    scales: Sequence[int] = (1, 4),
) -> dict[str, Any]:
    """Export all categories to `out_dir` and write `catalog.json`."""
    assets_bytes = assets_path.read_bytes()
    assets_sha256 = hashlib.sha256(assets_bytes).hexdigest()
    assets = ZeldaAssets(assets_bytes)

    out_dir.mkdir(parents=True, exist_ok=True)
    catalog_entries: list[dict[str, Any]] = []

    def write_scaled_png(
        rel_path: str,
        w1: int,
        h1: int,
        rgba1: bytes,
        meta: dict[str, Any],
    ) -> None:
        entry = dict(meta)
        entry["rel_path_1x"] = f"1x/{rel_path}" if 1 in scales else None
        entry["rel_path_4x"] = f"4x/{rel_path}" if 4 in scales else None
        entry["width_1x"] = w1
        entry["height_1x"] = h1
        if 4 in scales:
            entry["width_4x"] = w1 * 4
            entry["height_4x"] = h1 * 4
        for scale in scales:
            sw, sh, srgba = scale_rgba_nearest(w1, h1, rgba1, scale)
            dest = out_dir / f"{scale}x" / rel_path
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes(encode_rgba_png(sw, sh, srgba))
        catalog_entries.append(entry)

    # ------------------------------------------------------------------
    # 1. Raw kBgGfx sheets (0..114)
    # ------------------------------------------------------------------
    gray_3bpp = [(v * 36, v * 36, v * 36, 255) for v in range(8)]
    gray_2bpp = [(v * 85, v * 85, v * 85, 255) for v in range(4)]
    num_bg = count_memblk_entries(assets.get_bytes(ASSET_BG_GFX))
    for bg_id in range(num_bg):
        raw = assets.get_bg_sheet_raw(bg_id)
        bpp = 2 if len(raw) == 0x800 else 3
        w, h, tiles = decode_tileset_grid(raw, bpp=bpp, cols=16)
        _, _, rgba = render_tiles_to_rgba(tiles, cols=16, palette_rgba=(gray_2bpp if bpp == 2 else gray_3bpp))
        write_scaled_png(
            f"bg-tilesets/raw/bg_{bg_id:03d}.png",
            w,
            h,
            rgba,
            {
                "id": f"bg_raw_{bg_id:03d}",
                "category": "bg-tilesets/raw",
                "bg_gfx_id": bg_id,
                "bpp": bpp,
                "tile_count": len(tiles),
                "tile_size_1x": [8, 8],
                "tile_size_4x": [32, 32],
                "palette_info": {"type": f"grayscale_{bpp}bpp", "transparent_zero": False},
            },
        )

    # ------------------------------------------------------------------
    # 2. Scene-paletted BG VRAM atlases & Map16 / Indoor / Dungeon samples
    # ------------------------------------------------------------------
    map16_words = assets.get_uint16_array(ASSET_MAP16_TO_MAP8)
    predef_words = assets.get_uint16_array(ASSET_PREDEFINED_TILE_DATA)
    ow_aux_themes = list(assets.get_bytes(ASSET_OVERWORLD_AUX_TILE_THEMES))
    ow_bg_pals = list(assets.get_bytes(ASSET_OVERWORLD_BG_PALETTES))

    ow_tile_pal_guess = infer_tile_palettes_from_words(map16_words, default_pal=4)
    dung_tile_pal_guess = infer_tile_palettes_from_words(predef_words, default_pal=2)

    scene_configs = [
        {
            "name": "ow_lightworld_0x2c_links_house_ext",
            "label": "Overworld Light World (Area 0x2C: Link's House Exterior)",
            "kind": "overworld",
            "main_theme": 0x20,
            "aux_theme": ow_aux_themes[0x2C],
            "ow_pal_mode": 0,
            "ow_bg_pal": ow_bg_pals[0x2C],
            "bg_zero_color15": 0x2669,
            "animated_pack": None,
        },
        {
            "name": "ow_lightworld_0x35_lake_hylia",
            "label": "Overworld Light World (Area 0x35: Lake Hylia)",
            "kind": "overworld",
            "main_theme": 0x20,
            "aux_theme": ow_aux_themes[0x35],
            "ow_pal_mode": 0,
            "ow_bg_pal": ow_bg_pals[0x35],
            "bg_zero_color15": 0x2669,
            "animated_pack": 0x5A,
        },
        {
            "name": "ow_darkworld_0x40_village",
            "label": "Overworld Dark World (Area 0x40: Village of Outcasts)",
            "kind": "overworld",
            "main_theme": 0x21,
            "aux_theme": ow_aux_themes[0x40],
            "ow_pal_mode": 1,
            "ow_bg_pal": ow_bg_pals[0x40],
            "bg_zero_color15": 0x2A32,
            "animated_pack": 0x5A,
        },
        {
            "name": "indoor_links_house_0x104",
            "label": "Indoor (Room 0x104: Link's House)",
            "kind": "dungeon",
            "main_theme": 3,
            "aux_theme": 3,
            "dung_pal_idx": 21,
            "bg_zero_color15": 0x0000,
        },
        {
            "name": "dungeon_hyrule_castle_0x02",
            "label": "Dungeon (Room 0x02: Hyrule Castle)",
            "kind": "dungeon",
            "main_theme": 4,
            "aux_theme": 4,
            "dung_pal_idx": 29,
            "bg_zero_color15": 0x0000,
        },
        {
            "name": "dungeon_eastern_palace_0xc8",
            "label": "Dungeon (Room 0xC8: Eastern Palace)",
            "kind": "dungeon",
            "main_theme": 5,
            "aux_theme": 5,
            "dung_pal_idx": 11,
            "bg_zero_color15": 0x0000,
        },
    ]

    scene_cache: dict[str, tuple[list[list[int]], list[list[tuple[int, int, int, int]]]]] = {}
    for cfg in scene_configs:
        if cfg["kind"] == "overworld":
            vram = load_bg_vram_512(
                assets,
                cfg["main_theme"],
                cfg["aux_theme"],
                animated_bg_pack=cfg["animated_pack"],
            )
            cgram = build_ow_cgram(assets, cfg["ow_pal_mode"], cfg["ow_bg_pal"], cfg["bg_zero_color15"])
            pal_guess = ow_tile_pal_guess
            pal_meta = {
                "type": "overworld_cgram",
                "ow_pal_mode": cfg["ow_pal_mode"],
                "ow_bg_pal": cfg["ow_bg_pal"],
                "bg_zero_bgr555": f"0x{cfg['bg_zero_color15']:04x}",
            }
        else:
            pal0 = K_DUNG_PAL_INFOS[cfg["dung_pal_idx"]][0]
            vram = load_bg_vram_512(assets, cfg["main_theme"], cfg["aux_theme"])
            cgram = build_dungeon_cgram(assets, pal0, cfg["bg_zero_color15"])
            pal_guess = dung_tile_pal_guess
            pal_meta = {
                "type": "dungeon_cgram",
                "dung_pal_idx": cfg["dung_pal_idx"],
                "palette_main_indoors": pal0,
            }
        scene_cache[cfg["name"]] = (vram, cgram)
        tile_pals = [cgram[pal_guess[tid]] for tid in range(512)]
        w, h, rgba = render_tiles_to_rgba(vram, cols=16, palette_rgba=cgram[2], tile_palettes=tile_pals)
        write_scaled_png(
            f"bg-tilesets/scenes/{cfg['name']}.png",
            w,
            h,
            rgba,
            {
                "id": f"bg_scene_{cfg['name']}",
                "category": "bg-tilesets/scenes",
                "description": cfg["label"],
                "main_tile_theme_index": cfg["main_theme"],
                "aux_tile_theme_index": cfg["aux_theme"],
                "bpp": 4,
                "tile_count": 512,
                "tile_size_1x": [8, 8],
                "tile_size_4x": [32, 32],
                "palette_info": pal_meta,
            },
        )

    # Map16 Overworld samples
    def export_ow_map16_sample(
        filename: str,
        sample_id: str,
        description: str,
        scene_name: str,
        areas: Sequence[int],
        max_tiles: int = 256,
    ) -> None:
        vram, cgram = scene_cache[scene_name]
        m16_ids = collect_ow_area_map16_ids(assets, areas)[:max_tiles]
        entries = []
        meta_tiles = []
        for idx, m16 in enumerate(m16_ids):
            corners = (
                map16_words[m16 * 4 + 0],
                map16_words[m16 * 4 + 1],
                map16_words[m16 * 4 + 2],
                map16_words[m16 * 4 + 3],
            )
            entries.append((m16, corners))
            meta_tiles.append({
                "grid_col": idx % 16,
                "grid_row": idx // 16,
                "map16_id": m16,
                "map8_words": [f"0x{w:04x}" for w in corners],
            })
        w, h, rgba = render_map16_grid(entries, vram, cgram, cols=16)
        write_scaled_png(
            f"map16-samples/{filename}",
            w,
            h,
            rgba,
            {
                "id": sample_id,
                "category": "map16-samples",
                "description": description,
                "source_table": "kMap16ToMap8",
                "scene_ref": scene_name,
                "overworld_areas": [f"0x{a:02x}" for a in areas],
                "tile_count": len(entries),
                "tile_size_1x": [16, 16],
                "tile_size_4x": [64, 64],
                "tiles": meta_tiles,
            },
        )

    export_ow_map16_sample(
        "overworld_grass_path_trees.png",
        "map16_ow_grass_path_trees",
        "Light World Overworld Map16 tiles (Link's House exterior 0x2C & Kakariko 0x29: grass, paths, bushes, trees, roofs)",
        "ow_lightworld_0x2c_links_house_ext",
        [0x2C, 0x29],
        max_tiles=256,
    )
    export_ow_map16_sample(
        "overworld_water_lake_hylia.png",
        "map16_ow_water_lake_hylia",
        "Light World Overworld Map16 tiles (Lake Hylia 0x35: water, shorelines, bridges, cliffs, trees)",
        "ow_lightworld_0x35_lake_hylia",
        [0x35],
        max_tiles=256,
    )
    export_ow_map16_sample(
        "overworld_darkworld.png",
        "map16_ow_darkworld",
        "Dark World Overworld Map16 tiles (Village of Outcasts 0x40)",
        "ow_darkworld_0x40_village",
        [0x40],
        max_tiles=256,
    )

    def build_predef_entries(specs: Sequence[tuple[str, int, str]]) -> list[tuple[str, tuple[int, int, int, int]]]:
        entries: list[tuple[str, tuple[int, int, int, int]]] = []
        for label, byte_off, mode in specs:
            wi = byte_off // 2
            if mode in ("floor_a", "4x2_l"):
                corners = (predef_words[wi + 0], predef_words[wi + 1], predef_words[wi + 4], predef_words[wi + 5])
            elif mode in ("floor_b", "4x2_r"):
                corners = (predef_words[wi + 2], predef_words[wi + 3], predef_words[wi + 6], predef_words[wi + 7])
            elif mode == "nx4_top":
                corners = (predef_words[wi + 0], predef_words[wi + 4], predef_words[wi + 1], predef_words[wi + 5])
            elif mode == "nx4_bot":
                corners = (predef_words[wi + 2], predef_words[wi + 6], predef_words[wi + 3], predef_words[wi + 7])
            elif mode == "row4_tl":
                corners = (predef_words[wi + 0], predef_words[wi + 1], predef_words[wi + 4], predef_words[wi + 5])
            elif mode == "row4_tr":
                corners = (predef_words[wi + 2], predef_words[wi + 3], predef_words[wi + 6], predef_words[wi + 7])
            elif mode == "row4_bl":
                corners = (predef_words[wi + 8], predef_words[wi + 9], predef_words[wi + 12], predef_words[wi + 13])
            elif mode == "row4_br":
                corners = (predef_words[wi + 10], predef_words[wi + 11], predef_words[wi + 14], predef_words[wi + 15])
            elif mode == "door4x3_tl":
                corners = (predef_words[wi + 0], predef_words[wi + 3], predef_words[wi + 1], predef_words[wi + 4])
            elif mode == "door4x3_tr":
                corners = (predef_words[wi + 6], predef_words[wi + 9], predef_words[wi + 7], predef_words[wi + 10])
            else:
                # RoomDraw_Rightwards2x2: [TL, BL, TR, BR]
                corners = (predef_words[wi + 0], predef_words[wi + 2], predef_words[wi + 1], predef_words[wi + 3])
            entries.append((label, corners))
        return entries

    # Link's House / Indoor 16x16 blocks
    lh_entries = build_predef_entries(INDOOR_LINKS_HOUSE_BLOCKS)
    vram_lh, cgram_lh = scene_cache["indoor_links_house_0x104"]
    w_lh, h_lh, rgba_lh = render_map16_grid(lh_entries, vram_lh, cgram_lh, cols=8)
    write_scaled_png(
        "map16-samples/links_house_indoor.png",
        w_lh,
        h_lh,
        rgba_lh,
        {
            "id": "map16_links_house_indoor",
            "category": "map16-samples",
            "description": "Link's House / Indoor 16x16 tiles (Room 0x104: wood floor, walls, bed, table, pots, chest, door)",
            "source_table": "kPredefinedTileData",
            "scene_ref": "indoor_links_house_0x104",
            "tile_count": len(lh_entries),
            "tile_size_1x": [16, 16],
            "tile_size_4x": [64, 64],
            "tiles": [
                {
                    "grid_col": i % 8,
                    "grid_row": i // 8,
                    "name": name,
                    "predef_byte_offset": f"0x{INDOOR_LINKS_HOUSE_BLOCKS[i][1]:04x}",
                    "map8_words": [f"0x{w:04x}" for w in corners],
                }
                for i, (name, corners) in enumerate(lh_entries)
            ],
        },
    )

    # Dungeon Walls/Floor 16x16 blocks (Hyrule Castle & Eastern Palace)
    dung_entries = build_predef_entries(DUNGEON_SAMPLE_BLOCKS)
    for scene_name, fname, desc in [
        ("dungeon_hyrule_castle_0x02", "dungeon_walls_floor.png", "Dungeon Walls & Floor 16x16 tiles (Hyrule Castle Room 0x02 palette)"),
        ("dungeon_eastern_palace_0xc8", "dungeon_eastern_palace.png", "Dungeon Walls & Floor 16x16 tiles (Eastern Palace Room 0xC8 palette)"),
    ]:
        vram_d, cgram_d = scene_cache[scene_name]
        w_d, h_d, rgba_d = render_map16_grid(dung_entries, vram_d, cgram_d, cols=8)
        write_scaled_png(
            f"map16-samples/{fname}",
            w_d,
            h_d,
            rgba_d,
            {
                "id": f"map16_{Path(fname).stem}",
                "category": "map16-samples",
                "description": desc,
                "source_table": "kPredefinedTileData",
                "scene_ref": scene_name,
                "tile_count": len(dung_entries),
                "tile_size_1x": [16, 16],
                "tile_size_4x": [64, 64],
                "tiles": [
                    {
                        "grid_col": i % 8,
                        "grid_row": i // 8,
                        "name": name,
                        "predef_byte_offset": f"0x{DUNGEON_SAMPLE_BLOCKS[i][1]:04x}",
                        "map8_words": [f"0x{w:04x}" for w in corners],
                    }
                    for i, (name, corners) in enumerate(dung_entries)
                ],
            },
        )

    # ------------------------------------------------------------------
    # 3. Link 4bpp sprite sheet (`kLinkGraphics`)
    # ------------------------------------------------------------------
    link_raw = assets.get_bytes(ASSET_LINK_GRAPHICS)
    armor_pal = assets.get_uint16_array(ASSET_PALETTE_ARMOR_AND_GLOVES)
    link_green_rgba = palette_from_snes(armor_pal[0:15], transparent_zero=True)
    w_l, h_l, link_tiles = decode_tileset_grid(link_raw, bpp=4, cols=16)
    _, _, rgba_l = render_tiles_to_rgba(link_tiles, cols=16, palette_rgba=link_green_rgba)
    write_scaled_png(
        "sprites/link/link_green_tunic.png",
        w_l,
        h_l,
        rgba_l,
        {
            "id": "sprite_link_green_tunic",
            "category": "sprites/link",
            "description": "Full Link 4bpp sprite sheet with Green Tunic palette and transparent alpha",
            "bpp": 4,
            "tile_count": len(link_tiles),
            "tile_size_1x": [8, 8],
            "tile_size_4x": [32, 32],
            "palette_info": {
                "type": "kPalette_ArmorAndGloves[0..14]",
                "transparent_zero": True,
                "colors_bgr555": [f"0x{c:04x}" for c in armor_pal[0:15]],
            },
        },
    )

    # ------------------------------------------------------------------
    # 4. Key Common `kSprGfx` sheets (soldiers, items/drops, villagers/NPCs)
    # ------------------------------------------------------------------
    # Tuple: (spr_id, filename, label, pal_base, pal_subidx, high_override)
    common_sprites: list[tuple[int, str, str, int, int, bool | None]] = [
        (0,  "spr_000_items_weapons.png",        "Common items & weapons (rod, hammer, bow, hookshot)", 4, 0, True),
        (1,  "spr_001_ow_drops_bushes_lw.png",   "Light World common drops, bushes, rocks, hearts & rupees", 4, 0, True),
        (6,  "spr_006_drops_bushes_a.png",       "Common drops, bombs, arrows & effect particles A", 4, 0, False),
        (7,  "spr_007_drops_bushes_b.png",       "Common drops, pots, rocks & projectiles B", 3, 0, False),
        (12, "spr_012_octorok_lw.png",           "Octorok & Light World field enemies", 1, 0, False),
        (19, "spr_019_green_knife_guard.png",    "Green Knife Guard & Overworld soldier", 3, 0, False),
        (23, "spr_023_moblin.png",               "Moblin & forest enemies", 1, 0, False),
        (28, "spr_028_dungeon_rat_keese_oldman.png", "Dungeon Rat, Keese & Old Man NPC", 2, 0, False),
        (70, "spr_070_red_knight.png",           "Red Bomb & Spear Knight", 1, 0, False),
        (71, "spr_071_uncle_priest_knights.png", "Uncle, Priest & Hyrule Castle Knights", 4, 0, False),
        (72, "spr_072_palace_guard.png",         "Blue Palace Guard / Castle Soldier", 2, 0, False),
        (73, "spr_073_soldier_bodies.png",       "Soldier bodies, shields & guard animations", 2, 0, False),
        (74, "spr_074_villagers_kakariko.png",   "Kakariko Villagers & Trough Boy", 4, 0, False),
        (75, "spr_075_shopkeeper.png",           "Shopkeeper & Indoor NPCs", 5, 1, False),
        (76, "spr_076_witch_npc.png",            "Witch & NPC props", 1, 0, False),
        (80, "spr_080_old_woman_villagers.png",  "Old Snitch Lady & Kakariko NPCs", 3, 0, False),
        (81, "spr_081_uncle_house.png",          "Link's Uncle (Link's House / Intro)", 4, 0, False),
        (82, "spr_082_dungeon_pots_switches.png","Dungeon Switches, Antifairy & Barriers", 1, 0, True),
    ]
    for spr_id, fname, desc, pal_base, pal_subidx, high_override in common_sprites:
        raw = assets.get_spr_sheet_raw(spr_id)
        is_high = high_override if high_override is not None else (spr_id in HIGH_3BIT_SPRITE_SHEETS)
        pal_rgba = get_sprite_palette_7(assets, pal_base=pal_base, high_3bit=is_high, pal_subidx=pal_subidx)
        w_s, h_s, spr_tiles = decode_tileset_grid(raw, bpp=3, cols=16)
        _, _, rgba_s = render_tiles_to_rgba(spr_tiles, cols=16, palette_rgba=pal_rgba)
        write_scaled_png(
            f"sprites/common/{fname}",
            w_s,
            h_s,
            rgba_s,
            {
                "id": f"sprite_common_{spr_id:03d}",
                "category": "sprites/common",
                "description": desc,
                "spr_gfx_id": spr_id,
                "bpp": 3,
                "tile_count": len(spr_tiles),
                "tile_size_1x": [8, 8],
                "tile_size_4x": [32, 32],
                "palette_info": {
                    "pal_base": pal_base,
                    "pal_subidx": pal_subidx,
                    "high_3bit": is_high,
                    "transparent_zero": True,
                },
            },
        )

    # ------------------------------------------------------------------
    # 5. HUD icons (`106, 107, 105`), assembled HUD items, and DE/EN Fonts
    # ------------------------------------------------------------------
    hud_pals = build_hud_palettes(assets, hud_palette_set=0)
    hud_tiles: list[list[int]] = []
    hud_tile_pals: list[list[tuple[int, int, int, int]]] = []
    for slot, spr_id in enumerate((106, 107, 105)):
        raw = assets.get_spr_sheet_raw(spr_id)
        _, _, slot_tiles = decode_tileset_grid(raw, bpp=2, cols=16)
        for i, t in enumerate(slot_tiles):
            hud_tiles.append(t)
            pal_num = int(HUD_TILE_PALETTES_384[slot * 128 + i])
            hud_tile_pals.append(hud_pals[pal_num])

    w_hud, h_hud, rgba_hud = render_tiles_to_rgba(
        hud_tiles,
        cols=16,
        palette_rgba=hud_pals[0],
        tile_palettes=hud_tile_pals,
    )
    write_scaled_png(
        "hud/hud_icons.png",
        w_hud,
        h_hud,
        rgba_hud,
        {
            "id": "hud_icons",
            "category": "hud",
            "description": "Combined 2bpp HUD/UI icon tiles (kSprGfx 106, 107, 105) with per-tile HUD palettes",
            "spr_gfx_ids": [106, 107, 105],
            "bpp": 2,
            "tile_count": len(hud_tiles),
            "tile_size_1x": [8, 8],
            "tile_size_4x": [32, 32],
            "palette_info": {"type": "kHudPalData[0]", "transparent_zero": True},
        },
    )

    # Assembled 16x16 HUD items (using hud.c ItemBoxGfx)
    hud_items_cols = 6
    hud_items_rows = (len(HUD_ASSEMBLED_ITEMS) + hud_items_cols - 1) // hud_items_cols
    w_hi, h_hi = hud_items_cols * 16, hud_items_rows * 16
    rgba_hi = bytearray(w_hi * h_hi * 4)
    for idx, (_item_name, corners) in enumerate(HUD_ASSEMBLED_ITEMS):
        bx = (idx % hud_items_cols) * 16
        by = (idx // hud_items_cols) * 16
        for c_idx, word in enumerate(corners):
            tid = word & 0x1FF
            pal_idx = (word >> 10) & 7
            h_flip = bool(word & 0x4000)
            v_flip = bool(word & 0x8000)
            if tid >= len(hud_tiles):
                continue
            cx = bx + (8 if (c_idx & 1) else 0)
            cy = by + (8 if (c_idx & 2) else 0)
            tile = hud_tiles[tid]
            pal = hud_pals[pal_idx]
            for py in range(8):
                sy = 7 - py if v_flip else py
                dst_row = ((cy + py) * w_hi + cx) * 4
                for px in range(8):
                    sx = 7 - px if h_flip else px
                    r, g, b, a = pal[tile[sy * 8 + sx]]
                    rgba_hi[dst_row + px * 4 + 0] = r
                    rgba_hi[dst_row + px * 4 + 1] = g
                    rgba_hi[dst_row + px * 4 + 2] = b
                    rgba_hi[dst_row + px * 4 + 3] = a
    write_scaled_png(
        "hud/hud_items_assembled.png",
        w_hi,
        h_hi,
        bytes(rgba_hi),
        {
            "id": "hud_items_assembled",
            "category": "hud",
            "description": "Assembled 16x16 inventory/equipment HUD icons (from hud.c ItemBoxGfx)",
            "bpp": 2,
            "tile_count": len(HUD_ASSEMBLED_ITEMS),
            "tile_size_1x": [16, 16],
            "tile_size_4x": [64, 64],
            "items": [
                {
                    "grid_col": i % hud_items_cols,
                    "grid_row": i // hud_items_cols,
                    "name": name,
                    "hud_words": [f"0x{w:04x}" for w in corners],
                }
                for i, (name, corners) in enumerate(HUD_ASSEMBLED_ITEMS)
            ],
        },
    )

    # Dialogue Fonts (DE and EN/US)
    num_langs = count_memblk_entries(assets.get_bytes(ASSET_DIALOGUE_MAP))
    for lang_slot in range(num_langs):
        dmap = assets.find_in_asset(ASSET_DIALOGUE_MAP, lang_slot)
        lang_code = find_index_in_memblk(dmap, 0).decode("utf-8")
        conf = find_index_in_memblk(dmap, 1)
        font_idx = conf[1]
        font_blk = assets.find_in_asset(ASSET_DIALOGUE_FONT, font_idx)
        font_data = find_index_in_memblk(font_blk, 0)
        font_widths = list(find_index_in_memblk(font_blk, 1))
        w_f, h_f, font_tiles = decode_tileset_grid(font_data, bpp=2, cols=16)
        _, _, rgba_f = render_tiles_to_rgba(font_tiles, cols=16, palette_rgba=hud_pals[6])
        export_lang = "en" if lang_code == "us" else lang_code
        write_scaled_png(
            f"hud/font_{export_lang}.png",
            w_f,
            h_f,
            rgba_f,
            {
                "id": f"hud_font_{export_lang}",
                "category": "hud",
                "description": f"2bpp 8x16 VWF dialogue font ({export_lang.upper()}, 16x8 glyphs) with HUD palette 6",
                "language": lang_code,
                "export_language": export_lang,
                "font_index": font_idx,
                "bpp": 2,
                "glyph_grid": [16, 8],
                "glyph_count": len(font_widths),
                "tile_size_1x": [8, 16],
                "tile_size_4x": [32, 64],
                "glyph_widths_px": font_widths,
                "palette_info": {"type": "kHudPalData[0][6]", "transparent_zero": True},
            },
        )

    catalog = {
        "schema_version": 1,
        "assets_file": str(assets_path),
        "assets_sha256": assets_sha256,
        "scales": list(scales),
        "entry_count": len(catalog_entries),
        "entries": catalog_entries,
    }
    (out_dir / "catalog.json").write_text(json.dumps(catalog, indent=2) + "\n", encoding="utf-8")
    return catalog


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Export Zelda3 tilesets, Map16 samples, Link/common sprites, HUD icons, and DE/EN fonts to 1x and 4x RGBA PNGs."
    )
    parser.add_argument(
        "--assets",
        type=Path,
        default=Path("../zelda3_assets.dat"),
        help="Path to zelda3_assets.dat (default: ../zelda3_assets.dat)",
    )
    parser.add_argument(
        "--out",
        type=Path,
        default=Path("build/hd-assets-export"),
        help="Output directory for 1x/, 4x/, and catalog.json (default: build/hd-assets-export)",
    )
    args = parser.parse_args(argv)

    if not args.assets.is_file():
        parser.error(f"Assets file not found: {args.assets}")

    catalog = export_all(args.assets, args.out, scales=(1, 4))
    print(f"Exported {catalog['entry_count']} entries (1x + 4x) to {args.out}")
    print(f"Catalog written to {args.out / 'catalog.json'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
