#!/usr/bin/env python3
"""Level the sand of path tiles that came out darker than their neighbours.

Removes only the slow drift of the ground colour. Grain, stones and grass keep
their contrast. Usage: hd_level_path_sand.py tile.png [...]   (needs ffmpeg)
"""
import math
import subprocess
import sys

N = 64
SAND = (209, 180, 116)  # ground colour of the plain path tiles
SIGMA = 7.0


def ramp(v, lo, hi):
    t = max(0.0, min(1.0, (v - lo) / (hi - lo)))
    return t * t * (3 - 2 * t)


def membership(c):
    """1 for sand in light or shade, 0 for grass, outlines and rock."""
    return ramp(c[0], 128, 160) * ramp(c[0] - c[1], 6, 16) * (1 - ramp(c[0] - c[1], 48, 60))


def level(rgba):
    px = [tuple(rgba[i * 4:i * 4 + 4]) for i in range(N * N)]
    weight = [membership(c) for c in px]
    # The drift is measured on the open ground, without the darker grain.
    open_ground = [w if c[0] > 170 else 0.0 for w, c in zip(weight, px)]
    r = int(3 * SIGMA)
    kernel = [math.exp(-d * d / (2 * SIGMA * SIGMA)) for d in range(-r, r + 1)]

    def blur(src):
        tmp = [sum(kernel[d + r] * src[y * N + x + d] for d in range(-r, r + 1) if 0 <= x + d < N)
               for y in range(N) for x in range(N)]
        return [sum(kernel[d + r] * tmp[(y + d) * N + x] for d in range(-r, r + 1) if 0 <= y + d < N)
                for y in range(N) for x in range(N)]

    total = blur(open_ground)
    out = bytearray(rgba)
    for c in range(3):
        mean = blur([w * p[c] for w, p in zip(open_ground, px)])
        for i, p in enumerate(px):
            if weight[i] > 0 and total[i] > 1.0:
                shift = SAND[c] - mean[i] / total[i]
                out[i * 4 + c] = max(0, min(255, round(p[c] + weight[i] * shift)))
    return bytes(out)


def main(paths):
    for path in paths:
        raw = subprocess.run(['ffmpeg', '-v', 'error', '-i', path, '-f', 'rawvideo', '-pix_fmt', 'rgba', '-'],
                             check=True, capture_output=True).stdout
        if len(raw) != N * N * 4:
            sys.exit(f'{path}: not a {N}x{N} tile')
        subprocess.run(['ffmpeg', '-v', 'error', '-y', '-f', 'rawvideo', '-pix_fmt', 'rgba', '-s', f'{N}x{N}',
                        '-i', '-', '-frames:v', '1', path], input=level(raw), check=True)


if __name__ == '__main__':
    main(sys.argv[1:])
