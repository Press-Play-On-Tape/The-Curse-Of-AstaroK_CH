#!/usr/bin/env python3
"""Reads the Arduboy original's pictures (original/Curse/src/images/*.h).

The headers are run through the C preprocessor as the original was built
(COMPRESSED_TREES on, DEBUG off), then every byte array is decoded. Used
once, by scripts/convert_arduboy_art.py, to make art/*.png.

Three formats are found there:

  * Sprites (Arduboy2's): w, h, then for each frame ceil(h / 8) pages of w
    column bytes, the lowest bit at the top.
  * a mask for Sprites::drawExternalMask(): the same pages, no w and h.
  * ArdBitmap's compressed images (drawCompressed()): a two-byte header
    (w - 1, h - 1 and the first span's colour and scan mode) and spans of
    alternating colour, their lengths in an Elias-gamma-like code.
"""

import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
IMAGES = ROOT / "original" / "Curse" / "src" / "images"


def read_arrays():
    """Every `const uint8_t NAME[] = { ... };` in the headers: {name: bytes}."""
    arrays = {}
    for header in sorted(IMAGES.glob("*.h")):
        if header.name == "Images.h":
            continue
        text = subprocess.run(["clang", "-E", "-P", "-x", "c++", "-DCOMPRESSED_TREES", "-DPROGMEM=", str(header)],
                              check=True, capture_output=True, text=True).stdout
        for m in re.finditer(r"(?:const\s+)?(?:uint8_t|unsigned\s+char)\s+(\w+)\s*\[\s*\]\s*=\s*\{(.*?)\}\s*;", text, re.S):
            name, body = m.group(1), m.group(2)
            values = [v.strip() for v in body.split(",") if v.strip()]
            arrays[name] = bytes(int(v, 0) & 255 for v in values)
    return arrays


def sprite_frames(data):
    """An Arduboy2 Sprites image: a list of frames, each rows of 0/1."""
    w, h = data[0], data[1]
    pages = (h + 7) // 8
    size = w * pages
    frames = []
    for f in range((len(data) - 2) // size):
        base = 2 + f * size
        frames.append([[(data[base + (y // 8) * w + x] >> (y % 8)) & 1 for x in range(w)] for y in range(h)])
    return frames


def mask_frames(data, w, h):
    """A mask for drawExternalMask(): pages as a sprite's, without w and h."""
    pages = (h + 7) // 8
    size = w * pages
    return [[[(data[f * size + (y // 8) * w + x] >> (y % 8)) & 1 for x in range(w)] for y in range(h)]
            for f in range(len(data) // size)]


def compressed(data):
    """An ArdBitmap compressed image: rows of 0/1 (1 = the bits drawCompressed() paints)."""
    w = (data[0] & 0x7F) + 1
    h = (data[1] & 0x3F) + 1
    col = (data[0] >> 7) & 1
    scan_mode = (data[1] >> 6) & 1
    zigzag = (data[1] >> 7) & 1
    rows = (h + 7) // 8

    def bit(pos):
        return (data[pos // 8] >> (pos % 8)) & 1

    pos = 16
    out = [[0] * w for _ in range(rows * 8)]
    a = icol = 0
    char_pos = 7
    dec = 0
    while a < rows:
        size = 1
        while bit(pos) == 1:
            size += 1
            pos += 1
        pos += 1
        if size == 1:
            length = 1 + bit(pos)
            pos += 1
        else:
            length = (1 << (size - 1)) + 1
            for j in range(size - 1):
                if bit(pos):
                    length += 1 << j
                pos += 1
        for _ in range(length):
            if col:
                dec |= (1 << char_pos) if scan_mode else (1 << (7 - char_pos))
            char_pos -= 1
            if char_pos < 0:
                for b in range(8):
                    if dec >> b & 1:
                        out[a * 8 + b][icol] = 1
                if zigzag:
                    scan_mode ^= 1
                icol += 1
                if icol >= w:
                    icol = 0
                    a += 1
                dec = 0
                char_pos = 7
                if a >= rows:
                    break
        col ^= 1
    return out[:h]


if __name__ == "__main__":
    for name, data in read_arrays().items():
        print(f"{name:32} {len(data):5}  {data[0]:3} {data[1]:3}")
