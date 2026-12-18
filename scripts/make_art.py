#!/usr/bin/env python3
"""Builds src/images/Sprites.h and Sprites.cpp, the art of The Curse of
AstaroK on CHGame.

    python3 scripts/make_art.py            (from the sketch folder)

Every sprite is a PNG in art/, named as the game names it (art/Pumpkin.png
is Images::Pumpkin), drawn at the size it appears on the 128 x 128 screen:
nothing is scaled. Edit them freely and run this again. A PNG may be RGB(A)
or indexed: each colour goes to the nearest of the game's palette (PAL
below, the same as Palettes::Game in src/utils/Palettes.h); see-through
pixels, or magenta (255, 0, 255), are clear. art/palette.png shows the
fifteen colours, 0 to 14 from the left.

Frames are numbered: art/Coins_00.png .. Coins_03.png make Images::Coins_00
.. Coins_03 and an array, Images::Coins[4] (and Images::Coins_Count), when
there is no art/Coins.png and the numbers run from 00 with none missing.

These are not sprites:

  * art/Sky.png, the town's sky: a strip 8 pixels wide, repeated across the
    screen from the top. Only its colours count, not see-through. (Other
    such backdrops can be added to SKIES.)
  * art/Font3x6.png, the font: the glyphs 3 pixels wide and a pixel apart,
    in the order of src/utils/Font3x6.cpp (space, !, ", # ... z). Any lit
    pixel is part of the glyph; the game draws it in a colour of its own.
  * art/Splash_*.png, the Press Play On Tape splash (from Scopa), in a
    palette of its own (SPLASH_PAL), loaded while it shows.

art/sheet.png is a preview of them all, 3x.

Each sprite is in CHGame's span4 format (sprite4(): w, h, then each row's
runs, colour 15 = clear), packed to fit the flash: LZ-compressed where that
is smaller (pack()). The game unpacks a sprite into RAM to draw it
(Images::unpack() in src/images/Images.cpp).
"""

import re
import sys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
ART = ROOT / "art"
OUT = ROOT / "src" / "images"
SHEET = "sheet.png"
SWATCHES = "palette.png"
SKIES = ("Sky",)                     # backdrops: 8-pixel strips, Images::Sky[][4] (add more here)
FONT = "Font3x6"

CLEAR = 15
FRAME = re.compile(r"^(.*)_(\d\d)$")

# The game's palette, as Palettes::Game (src/utils/Palettes.h), in RGB444
# there: these are those, each nibble times 17.
PAL_444 = [
    0x000,      #  0 black
    0xFFF,      #  1 white
    0x9CF,      #  2 sky blue, at the ground
    0x69E,      #  3 sky, higher
    0x36C,      #  4 sky, higher still
    0x138,      #  5 dark blue, the top of the sky
    0xAAB,      #  6 light grey
    0x556,      #  7 dark grey
    0x952,      #  8 brown
    0xF72,      #  9 orange (the pumpkin's)
    0xFD3,      # 10 gold
    0x5C3,      # 11 green
    0xE23,      # 12 red
    0x631,      # 13 dark brown
    0xA10,      # 14 dark red (the pumpkin's shading)
    0xF0F,      # 15 clear: never drawn
]
PAL = [((c >> 8 & 15) * 17, (c >> 4 & 15) * 17, (c & 15) * 17) for c in PAL_444]
NAMES = ["black", "white", "sky (ground)", "sky", "sky (higher)", "sky (top)", "light grey", "dark grey",
         "brown", "orange", "gold", "green", "red", "dark brown", "dark red", "clear"]

# The splash screen's own colours, as Palettes::Splash.
SPLASH_PAL = [(0, 0, 0), (255, 255, 255), (0, 0, 255), (37, 155, 255), (251, 0, 61), (253, 146, 9),
              (255, 255, 10), (15, 119, 64)] + [(0, 0, 0)] * 7 + [(255, 0, 255)]


def palette_of(name):
    return SPLASH_PAL if name.startswith("Splash_") else PAL


def load_png(path, pal):
    im = Image.open(path).convert("RGBA")
    cache = {}

    def colour(p):
        if p not in cache:
            # The nearest of the palette's colours, magenta (clear) among them: a
            # paint program that saves in another colour profile shifts them all
            # a little, (255, 0, 255) to (251, 0, 255) say.
            nearest = min(range(16), key=lambda i: sum((a - b) ** 2 for a, b in zip(p[:3], pal[i])))
            cache[p] = CLEAR if p[3] < 128 or nearest == CLEAR else nearest
        return cache[p]
    return [[colour(im.getpixel((x, y))) for x in range(im.width)] for y in range(im.height)]


def span4(pixels):
    """w, h, then per row: the number of runs, then each run as (length - 1) << 4 | colour."""
    h = len(pixels)
    w = len(pixels[0]) if h else 0
    out = [w, h]
    for row in pixels:
        row = list(row)
        while row and row[-1] == CLEAR:
            row.pop()
        runs = []
        i = 0
        while i < len(row):
            c = row[i]
            n = 1
            while i + n < len(row) and row[i + n] == c and n < 16:
                n += 1
            runs.append(((n - 1) << 4) | c)
            i += n
        out.append(len(runs))
        out += runs
    return out


# Packing: [0, w, h, span4 rows ...] as it is, or [1, w, h, length (2 bytes,
# low first), LZ data] where the LZ form is smaller. The LZ data is a flags
# byte for each eight items (lowest bit first): 0 a byte as it is, 1 a copy
# of 3 to 34 bytes from up to 2048 back in the rows, as two bytes:
# (back - 1) & 255, then ((back - 1) >> 8) << 5 | (length - 3).
LZ_BACK, LZ_MIN, LZ_MAX = 2048, 3, 34


def lz(data):
    out, items = bytearray(), []
    heads = {}
    i = 0
    while i < len(data):
        best = back = 0
        for j in reversed(heads.get(bytes(data[i:i + LZ_MIN]), [])):
            if i - j > LZ_BACK:
                break
            n = 0
            while i + n < len(data) and data[j + n] == data[i + n] and n < LZ_MAX:
                n += 1
            if n > best:
                best, back = n, i - j
        step = best if best >= LZ_MIN else 1
        items.append((back, best) if best >= LZ_MIN else data[i])
        for k in range(i, i + step):
            heads.setdefault(bytes(data[k:k + LZ_MIN]), []).append(k)
        i += step
    for g in range(0, len(items), 8):
        group = items[g:g + 8]
        out.append(sum(1 << b for b, it in enumerate(group) if isinstance(it, tuple)))
        for it in group:
            if isinstance(it, tuple):
                back, n = it
                out += bytes(((back - 1) & 255, ((back - 1) >> 8) << 5 | (n - LZ_MIN)))
            else:
                out.append(it)
    return bytes(out)


def unlz(packed, length):
    out, i = bytearray(), 0
    while len(out) < length:
        flags = packed[i]; i += 1
        for b in range(8):
            if len(out) >= length:
                break
            if flags >> b & 1:
                back = (packed[i] | (packed[i + 1] >> 5) << 8) + 1
                n = (packed[i + 1] & 31) + LZ_MIN
                i += 2
                for _ in range(n):
                    out.append(out[-back])
            else:
                out.append(packed[i]); i += 1
    return bytes(out)


def pack(data):
    body = bytes(data[2:])
    packed = lz(body)
    assert unlz(packed, len(body)) == body
    if len(packed) + 3 < len(body):
        return [1, data[0], data[1], len(body) & 255, len(body) >> 8] + list(packed)
    return [0] + list(data)


def c_bytes(data, per_line=24):
    return "\n".join("    " + ", ".join(f"0x{b:02x}" for b in data[i:i + per_line]) + ","
                     for i in range(0, len(data), per_line))


def font_table(px):
    """The glyphs' columns, 3 a glyph, the lowest bit at the top."""
    w = len(px[0])
    n = (w + 1) // 4
    cols = []
    for g in range(n):
        for c in range(3):
            cols.append(sum(1 << y for y in range(len(px)) if px[y][g * 4 + c] != CLEAR))
    return n, cols


def sky_rows(name, px):
    """Each row of the 8-wide strip as four framebuffer bytes (even x in the low nibble)."""
    if len(px[0]) != 8:
        sys.exit(f"art/{name}.png must be 8 pixels wide")
    return [[(row[i] & 15) | (row[i + 1] & 15) << 4 for i in range(0, 8, 2)] for row in px]


def main():
    pngs = sorted(p for p in ART.glob("*.png") if p.name not in (SHEET, SWATCHES))
    if not pngs:
        sys.exit("no PNGs in art/")

    images = {p.stem: load_png(p, palette_of(p.stem)) for p in pngs}
    for need in (*SKIES, FONT):
        if need not in images:
            sys.exit(f"art/{need}.png is missing")

    h = ["// Generated by scripts/make_art.py from art/*.png: do not edit.", "", "#pragma once", "",
         "#include <stdint.h>", "", "namespace Images {", ""]
    cpp = ["// Generated by scripts/make_art.py from art/*.png: do not edit.", "", '#include "Sprites.h"', "",
           "namespace Images {", ""]
    total = raw = unpacked = 0
    sprites = {n: px for n, px in images.items() if n not in (*SKIES, FONT)}
    for name, px in sprites.items():
        data = span4(px)
        raw += len(data)
        packed = pack(data)
        if packed[0] == 1:
            unpacked = max(unpacked, len(data))
        total += len(packed)
        h.append(f"    extern const uint8_t {name}[];{' ' * max(1, 30 - len(name))}// {len(px[0])} x {len(px)}")
        cpp.append(f"const uint8_t {name}[] = {{\n{c_bytes(packed)}\n}};\n")

    # Numbered frames make an array, when nothing else has the name.
    groups = {}
    for name in sprites:
        m = FRAME.match(name)
        if m and m.group(1) not in sprites:
            groups.setdefault(m.group(1), []).append(int(m.group(2)))
    h += ["", "    // Frames, in order."]
    for base, numbers in sorted(groups.items()):
        numbers.sort()
        if numbers != list(range(len(numbers))):
            continue                # not frames: Cloud_01, Cloud_02 ..
        h.append(f"    constexpr uint8_t {base}_Count = {len(numbers)};")
        h.append(f"    extern const uint8_t * const {base}[{len(numbers)}];")
        cpp.append(f"const uint8_t * const {base}[{len(numbers)}] = {{ "
                   + ", ".join(f"{base}_{i:02}" for i in numbers) + " };\n")
        total += 4 * len(numbers)

    # The backdrops: rows of four framebuffer bytes.
    for name in SKIES:
        sky = sky_rows(name, images[name])
        h += ["", f"    // art/{name}.png: each row's 8 pixels as 4 framebuffer bytes.",
              f"    constexpr uint8_t {name}Height = {len(sky)};", f"    extern const uint8_t {name}[][4];"]
        cpp.append(f"const uint8_t {name}[][4] = {{\n" + "\n".join("    { " + ", ".join(f"0x{b:02x}" for b in r) + " },"
                                                               for r in sky) + "\n};\n")
        total += 4 * len(sky)

    # The font.
    glyphs, cols = font_table(images[FONT])
    h += ["", "    // The 3x6 font, art/Font3x6.png: three columns a glyph, the top row in bit 0.",
          f"    constexpr uint8_t FontGlyphs = {glyphs};", "    extern const uint8_t Font3x6[];"]
    cpp.append(f"const uint8_t Font3x6[] = {{\n{c_bytes(cols)}\n}};\n")
    total += len(cols)

    h += ["", "    // The RAM a packed sprite unpacks into (Images::unpack()).",
          f"    constexpr uint16_t UnpackSize = {unpacked};", "", "}", ""]
    cpp += ["}", ""]

    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "Sprites.h").write_text("\n".join(h))
    (OUT / "Sprites.cpp").write_text("\n".join(cpp))

    # A sheet of every sprite, 3x, on grey, to look at.
    x = y = rowh = 0
    W = 420
    place = []
    for name, px in images.items():
        w, hh = len(px[0]), len(px)
        if x + w > W:
            x, y, rowh = 0, y + rowh + 3, 0
        place.append((name, px, x, y))
        x += w + 3
        rowh = max(rowh, hh)
    sheet = Image.new("RGB", (W, y + rowh), (120, 100, 120))
    for name, px, ox, oy in place:
        pal = palette_of(name)
        for yy, row in enumerate(px):
            for xx, c in enumerate(row):
                if c != CLEAR:
                    sheet.putpixel((ox + xx, oy + yy), pal[c])
    sheet.resize((sheet.width * 3, sheet.height * 3), Image.NEAREST).save(ART / SHEET)

    # The palette, with numbers, to paint with.
    sw = Image.new("RGB", (16 * 15, 16), (0, 0, 0))
    for i in range(15):
        sw.paste(PAL[i], (i * 16, 0, i * 16 + 15, 16))
    sw.resize((sw.width * 2, sw.height * 2), Image.NEAREST).save(ART / SWATCHES)

    print(f"{len(sprites)} sprites, {total} bytes packed ({raw} unpacked), {len(groups)} frame sets, "
          f"backdrops " + ", ".join(f"{n} {len(images[n])} rows" for n in SKIES) + f", the font {glyphs} glyphs. Sheet: art/{SHEET}")


if __name__ == "__main__":
    main()
