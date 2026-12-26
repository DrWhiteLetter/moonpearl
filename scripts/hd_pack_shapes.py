#!/usr/bin/env python3
"""
Packs 8x8 tiles redrawn as 32x32 palette texels into the shape library of the game
(hd_shape_store.h). Pure Python 3 standard library.

  Sprites:  hd_pack_shapes.py --out sprites/shapes.bin base/hd.bin link/hd.bin ...
            Records of u64 key (little endian) + 4096 bytes RGBA. A later file
            replaces the tiles of an earlier one.
  Rooms:    hd_pack_shapes.py --out tiles/rooms/shapes.bin --rooms shapes.png shapes.keys

A texel is R = A | B << 4, G = mix, B = shade (128 = neutral), A = coverage. Texels
without coverage are stored as zero.
"""

from __future__ import annotations

import argparse
from pathlib import Path
import struct
import sys
import zlib

TILE_BYTES = 32 * 32 * 4
RECORD_BYTES = 8 + TILE_BYTES
MAX_TILES = 32767  # kHdShapeMaxTiles
MAX_KEYS = 65535  # kHdShapeMaxKeys
HIGH = 0x8000  # reference to a tile with 8 added to every index


def to_planes(rgba: bytes) -> bytes:
    """The four channels one after the other, empty texels cleared. Raises ValueError for a bad texel."""
    planes = [bytearray(rgba[c::4]) for c in range(4)]
    for i, coverage in enumerate(planes[3]):
        if not coverage:
            planes[0][i] = planes[1][i] = planes[2][i] = 0
        elif not planes[0][i] & 15 or not planes[0][i] >> 4:
            raise ValueError(f"texel {i % 32},{i // 32} is covered but uses colour index 0")
    return b"".join(planes)


def lower_half(planes: bytes) -> bytes | None:
    """The same tile with indices 1..7, if all of its indices are 9..15."""
    ab, coverage = planes[:1024], planes[3072:]
    if not any(coverage) or any(a and (p & 0x88 != 0x88 or not p & 7 or not p & 0x70) for p, a in zip(ab, coverage)):
        return None
    return bytes(p - 0x88 if a else 0 for p, a in zip(ab, coverage)) + planes[1024:]


def pack(tiles: dict[int, bytes]) -> bytes:
    """tiles: key -> 4096 bytes RGBA. Equal tiles and tiles that differ by 8 in all indices are stored once."""
    if not 1 <= len(tiles) <= MAX_KEYS:
        raise ValueError(f"{len(tiles)} keys, 1..{MAX_KEYS} are possible")
    index: dict[bytes, int] = {}
    stored: list[bytes] = []
    refs = []
    keys = sorted(tiles)
    for key in keys:
        try:
            planes = to_planes(tiles[key])
        except ValueError as exc:
            raise ValueError(f"tile {key:016x}: {exc}") from None
        low = lower_half(planes)
        base = low or planes
        if base not in index:
            index[base] = len(stored)
            deflate = zlib.compressobj(9, zlib.DEFLATED, -15, 9)
            stored.append(deflate.compress(base) + deflate.flush())
        refs.append(index[base] | (HIGH if low else 0))
    if len(stored) > MAX_TILES:
        raise ValueError(f"{len(stored)} different tiles, at most {MAX_TILES} are possible")
    offsets = [0]
    for data in stored:
        offsets.append(offsets[-1] + len(data))
    return b"".join((
        b"MPSL", struct.pack("<III", 1, len(keys), len(stored)),
        struct.pack(f"<{len(keys)}Q", *keys), struct.pack(f"<{len(refs)}H", *refs),
        struct.pack(f"<{len(offsets)}I", *offsets), *stored,
        bytes(4),  # stb_image looks ahead at the end of a stream
    ))


def read_records(path: Path) -> dict[int, bytes]:
    data = path.read_bytes()
    if not data or len(data) % RECORD_BYTES:
        raise ValueError(f"{path}: size is not a multiple of {RECORD_BYTES}")
    return {
        struct.unpack_from("<Q", data, at)[0]: data[at + 8:at + RECORD_BYTES]
        for at in range(0, len(data), RECORD_BYTES)
    }


def read_rooms(png: Path, keys: Path) -> dict[int, bytes]:
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from hd_validate_pack import decode_rgba_png

    head = keys.read_bytes()
    if head[:4] != b"MPRS":
        raise ValueError(f"{keys}: not a key file")
    version, count, columns = struct.unpack_from("<III", head, 4)
    if version != 1 or len(head) != 16 + count * 8:
        raise ValueError(f"{keys}: wrong version or size")
    width, height, pixels = decode_rgba_png(png)
    if width != columns * 32 or height < (count + columns - 1) // columns * 32:
        raise ValueError(f"{png}: {width}x{height} does not fit {count} shapes in {columns} columns")
    tiles = {}
    for i, key in enumerate(struct.unpack_from(f"<{count}Q", head, 16)):
        x, y = i % columns * 128, i // columns * 32
        tiles[key] = b"".join(bytes(pixels[(y + r) * width * 4 + x:][:128]) for r in range(32))
    return tiles


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--rooms", type=Path, nargs=2, metavar=("PNG", "KEYS"))
    parser.add_argument("records", type=Path, nargs="*", help="hd.bin files, later ones win")
    args = parser.parse_args()
    if bool(args.rooms) == bool(args.records):
        parser.error("give either --rooms or hd.bin files")
    try:
        tiles: dict[int, bytes] = {}
        if args.rooms:
            tiles = read_rooms(*args.rooms)
        for path in args.records:
            new = read_records(path)
            print(f"{path}: {len(new)} tiles, {len(new.keys() & tiles.keys())} replace earlier ones")
            tiles.update(new)
        data = pack(tiles)
    except (OSError, ValueError, struct.error) as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 1
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_bytes(data)
    print(f"{args.out}: {len(tiles)} keys, {struct.unpack_from('<I', data, 12)[0]} tiles, {len(data)} bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
