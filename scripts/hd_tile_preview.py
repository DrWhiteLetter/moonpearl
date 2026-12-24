#!/usr/bin/env python3
"""Render a grid of RGBA tiles at native size for visual seam review."""

import argparse
import json
from pathlib import Path

from hd_tile_pipeline import blit_tile, extract_tile, write_png
from hd_validate_pack import decode_rgba_png


def render_layout(layout_path: Path, output: Path) -> None:
    layout = json.loads(layout_path.read_text(encoding="utf-8"))
    if not isinstance(layout, dict):
        raise ValueError("Layout must be a JSON object")
    size = layout.get("tile_size")
    if type(size) is not int or size not in (32, 64):
        raise ValueError("tile_size must be 32 or 64")
    rows = layout.get("rows")
    if not isinstance(rows, list) or not rows or any(
        not isinstance(row, list) or not row for row in rows
    ):
        raise ValueError("rows must contain at least one non-empty row")
    columns = len(rows[0])
    if any(len(row) != columns for row in rows):
        raise ValueError("All rows must have the same number of cells")

    width, height = columns * size, len(rows) * size
    pixels = bytearray(width * height * 4)
    cache: dict[Path, bytearray] = {}
    output = output.resolve()
    if output == layout_path.resolve():
        raise ValueError("Output must differ from the input layout")
    for row_index, row in enumerate(rows):
        for column_index, cell in enumerate(row):
            if cell is None:
                continue
            location = f"row {row_index + 1}, column {column_index + 1}"
            if not isinstance(cell, dict):
                raise ValueError(f"{location}: expected a tile object or null")
            file = cell.get("file")
            flip_x = cell.get("flip_x", False)
            flip_y = cell.get("flip_y", False)
            if not isinstance(file, str) or not file:
                raise ValueError(f"{location}: file must be a non-empty path")
            if not isinstance(flip_x, bool) or not isinstance(flip_y, bool):
                raise ValueError(f"{location}: flips must be booleans")
            path = (layout_path.parent / file).resolve()
            if path == output:
                raise ValueError(f"{location}: output must differ from input tiles")
            if path not in cache:
                tile_width, tile_height, tile = decode_rgba_png(path)
                if (tile_width, tile_height) != (size, size):
                    raise ValueError(f"{location}: {file} must be {size}×{size} pixels")
                cache[path] = tile
            tile = extract_tile(cache[path], size, 0, 0, size, flip_x, flip_y)
            blit_tile(pixels, width, tile, column_index, row_index, size)
    write_png(output, width, height, pixels)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("layout", type=Path, help="JSON grid with paths relative to this file")
    parser.add_argument("--out", type=Path, required=True, help="Destination PNG")
    args = parser.parse_args()
    try:
        render_layout(args.layout, args.out)
    except (OSError, ValueError) as error:
        parser.exit(1, f"Preview failed: {error}\n")


if __name__ == "__main__":
    main()
