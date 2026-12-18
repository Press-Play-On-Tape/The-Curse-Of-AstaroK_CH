#!/usr/bin/env python3
"""Turns the Arduboy original's pictures into art/*.png, once.

    python3 scripts/convert_arduboy_art.py          (from the sketch folder)

It was run to make the first art/*.png. Running it again overwrites any
edits made to them since, so it asks first (--force skips the question).

Every picture keeps its size: nothing is scaled. The Arduboy drew in two
colours, and how each sprite was drawn says which pixels are see-through:

  over    Sprites::drawOverwrite: every pixel; lit white, unlit black.
  self    drawSelfMasked / drawCompressed(WHITE): the lit pixels, in white.
  erase   drawErase / drawCompressed(BLACK): the lit pixels, in black.
  mask    drawExternalMask / drawCompressed_WithMask: where the mask is lit;
          the picture's lit pixels white, the others black.

The town was drawn black on a white screen, so its sprites leaned on that
white: here the sky is blue. So, for the town's sprites:

  sky     ("over" sprites) white reaching the top or the sides becomes
          see-through, leaving the walls and fills white.
  fill    ("erase" sprites) see-through pixels shut in by the outline
          become white, as they looked.

Then a few colours are put on (COLOURS below): pumpkins orange, coins gold
and so on. The rest is left black and white, to be painted.
"""

import sys
from pathlib import Path

from PIL import Image

import arduboy_images as ab
from make_art import PAL, CLEAR

ROOT = Path(__file__).resolve().parent.parent
ART = ROOT / "art"
FONT_SRC = ROOT / "original" / "Curse" / "src" / "fonts" / "Font3x6.cpp"

BLACK, WHITE = 0, 1
SKY1, SKY2, SKY3, SKY4 = 2, 3, 4, 5
GREY_LT, GREY_DK, BROWN, ORANGE, GOLD, GREEN, RED, PURPLE, GREEN_DK = 6, 7, 8, 9, 10, 11, 12, 13, 14

# name: (source, format, mode, mask, extra)
#   format: "cmp" (ArdBitmap) or "spr" (Sprites; every frame becomes Name_00, Name_01 ..)
#   mask:   (source, format) for "mask" mode
#   extra:  "sky", "fill" or None
SPRITES = {
    # The town.
    "Cloud_01":             ("Cloud_01", "cmp", "self", None, None),
    "Cloud_02":             ("Cloud_02", "cmp", "self", None, None),
    "MrBlinky":             ("MrBlinky", "spr", "mask", ("MrBlinky_Mask", "msk"), None),
    "Tree":                 ("Tree", "cmp", "erase", None, "fill"),
    "ItemsBuilding_Top":    ("ItemsBuilding_Top", "spr", "mask", ("ItemsBuilding_Top_Mask", "msk"), None),
    "ItemsBuilding_Bottom": ("ItemsBuilding_Bottom", "spr", "over", None, "sky"),
    "Pumpkin":              ("Pumpkin", "spr", "mask", ("Pumpkin_Mask", "msk"), None),
    "ClosedDoor":           ("ClosedDoor", "spr", "over", None, None),
    "RunesBuilding_Top":    ("RunesBuilding_Top", "spr", "mask", ("RunesBuilding_Top_Mask", "msk"), None),
    "RunesBuilding_Side":   ("RunesBuilding_Side", "spr", "over", None, "sky"),
    "RunesBuilding_Bottom": ("RunesBuilding_Bottom", "spr", "over", None, "sky"),
    "Grass":                ("Grass", "spr", "mask", ("Grass_mask", "msk"), None),
    "Town_Ground":          ("Town_Gound", "spr", "over", None, None),
    "Crates":               ("Crates", "cmp", "mask", ("Crates_Mask", "cmp"), None),
    "Castle_LH_Top":        ("Castle_LH_Top", "spr", "mask", ("Castle_LH_Top_Mask", "msk"), None),
    "Castle_RH_Top":        ("Castle_RH_Top", "spr", "over", None, "sky"),
    "Castle_LH_Mid":        ("Castle_LH_Mid", "spr", "over", None, "sky"),
    "Castle_LH_Bottom":     ("Castle_LH_Bottom", "spr", "over", None, "sky"),
    "Castle_RH_Bottom":     ("Castle_RH_Bottom", "spr", "mask", ("Castle_RH_Bottom_Mask", "msk"), None),
    "Tombstone":            ("Tombstone", "spr", "over", None, "sky"),
    "SavingPost":           ("SavingPost", "cmp", "erase", None, "fill"),
    "NPC":                  ("NPC", "spr", "erase", None, "fill"),
    "NPC_EOG":              ("NPC_EOG", "spr", "erase", None, "fill"),
    "HP":                   ("HP", "spr", "erase", None, "fill"),

    # The player (town and castle).
    "Player_Idle_00":       ("Player_Idle_00", "cmp", "mask", ("Player_Idle_00_Mask", "cmp"), None),
    "Player_Idle_01":       ("Player_Idle_01", "cmp", "mask", ("Player_Idle_01_Mask", "cmp"), None),
    "Player_Idle_02":       ("Player_Idle_02", "cmp", "mask", ("Player_Idle_02_Mask", "cmp"), None),
    "Player_Walking_00":    ("Player_Walking_00", "cmp", "mask", ("Player_Walking_00_Mask", "cmp"), None),
    "Player_Walking_01":    ("Player_Walking_01", "cmp", "mask", ("Player_Walking_01_Mask", "cmp"), None),
    "Player_Walking_02":    ("Player_Walking_02", "cmp", "mask", ("Player_Walking_02_Mask", "cmp"), None),
    "Player_Walking_03":    ("Player_Walking_03", "cmp", "mask", ("Player_Walking_03_Mask", "cmp"), None),
    "Player_Recast":        ("Recast", "cmp", "mask", ("Recast_Mask", "cmp"), None),
    "Helmet_00":            ("Helmet_00", "cmp", "mask", ("Helmet_00_Mask", "cmp"), None),
    "Helmet_01":            ("Helmet_01", "cmp", "mask", ("Helmet_01_Mask", "cmp"), None),
    "Helmet_02":            ("Helmet_02", "cmp", "mask", ("Helmet_02_Mask", "cmp"), None),
    "Jump_Effect":          ("Jump_Effect", "spr", "self", None, None),

    # The shops.
    "ShopKeeper_Common":    ("ShopKeeper_Common", "cmp", "self", None, None),
    "ShopKeeper_Item":      ("ShopKeeper_Item", "cmp", "self", None, None),
    "ShopKeeper_Rune":      ("ShopKeeper_Rune", "cmp", "self", None, None),
    "ShopKeeper_Panel":     ("ShopKeeper_Panel", "cmp", "self", None, None),
    "Gauge":                ("Gauge", "cmp", "self", None, None),
    "RuneShop_Frame":       ("RuneShop_Frame", "cmp", "self", None, None),
    "Arrow_Up":             ("Arrow_Up", "spr", "over", None, None),
    "Arrow_Down":           ("Arrow_Down", "spr", "over", None, None),
    "Shop_Numbers":         ("Shop_Numbers", "spr", "self", None, None),
    "UOM_GP":               ("UOM_GP", "spr", "self", None, None),
    "UOM_SP":               ("UOM_SP", "spr", "self", None, None),
    "ItemShop_HelmetBase":  ("ItemShop_HelmetBase", "cmp", "self", None, None),
    "ItemShop_Helmet_00":   ("ItemShop_Helmet_00", "cmp", "mask", ("ItemShop_Helmet_Mask", "cmp"), None),
    "ItemShop_Helmet_01":   ("ItemShop_Helmet_01", "cmp", "mask", ("ItemShop_Helmet_Mask", "cmp"), None),
    "ItemShop_Helmet_02":   ("ItemShop_Helmet_02", "cmp", "mask", ("ItemShop_Helmet_Mask", "cmp"), None),
    "ItemShop_Potion_Mask": ("ItemShop_Potion_Mask", "cmp", "erase", None, None),
    "ItemShop_Potions":     ("ItemShop_Potions", "spr", "self", None, None),
    "Bye":                  ("Bye", "spr", "mask", ("Bye_Mask", "msk"), None),
    "LeaveShop_Image":      ("LeaveShop_Image", "cmp", "self", None, None),
    "LeaveShop":            ("LeaveShop", "cmp", "self", None, None),

    # The castle.
    "RollsLeft":            ("RollsLeft", "spr", "over", None, None),
    "Numbers_4x4":          ("Numbers_4x4", "spr", "self", None, None),
    "Castle_Floor":         ("Castle_Floor", "spr", "over", None, None),
    "Castle_Stairs":        ("Castle_Stairs", "cmp", "self", None, None),
    "Chain":                ("Chain", "spr", "over", None, None),
    "Castle_DarkBrick":     ("Castle_DarkBrick", "spr", "self", None, None),
    "Chest":                ("Chest", "spr", "self", None, None),
    "Skull":                ("Skull", "spr", "self", None, None),
    "Tombstone2":           ("Tombstone2", "spr", "over", None, None),
    "AztaroK_Dead":         ("AztaroK_Dead", "cmp", "self", None, None),
    "Coins":                ("Coins", "spr", "self", None, None),
    "DMGFire":              ("DMGFire", "spr", "self", None, None),
    "DMGMist":              ("DMGMist", "spr", "self", None, None),
    "hpGauge":              ("hpGauge", "spr", "mask", ("hpGauge_Mask", "msk"), None),
    "Enemy_InfoPanel":      ("Enemy_InfoPanel", "cmp", "self", None, None),
    "Skeleton_00":          ("Skeleton_00", "cmp", "self", None, None),
    "Skeleton_01":          ("Skeleton_01", "cmp", "self", None, None),
    "Skeleton_02":          ("Skeleton_02", "cmp", "self", None, None),
    "SmallWerewolf_00":     ("SmallWerewolf_00", "cmp", "self", None, None),
    "SmallWerewolf_01":     ("SmallWerewolf_01", "cmp", "self", None, None),
    "SmallWerewolf_02":     ("SmallWerewolf_02", "cmp", "self", None, None),
    "GelatinousCube_00":    ("GelatinousCube_00", "cmp", "self", None, None),
    "GelatinousCube_01":    ("GelatinousCube_01", "cmp", "self", None, None),
    "GelatinousCube_02":    ("GelatinousCube_02", "cmp", "self", None, None),
    "GelatinousCube_03":    ("GelatinousCube_03", "cmp", "self", None, None),
    "LargeWerewolf_Head":   ("LargeWerewolf_Head", "spr", "mask", ("LargeWerewolf_Head_Mask", "msk"), None),
    "LargeWerewolf_Torso":  ("LargeWerewolf_Torso", "spr", "self", None, None),
    "LargeWerewolf_Bottom": ("LargeWerewolf_Bottom", "spr", "self", None, None),
    "AztaroK_Left":         ("AztaroK_Left", "spr", "mask", ("AztaroK_Left_Mask", "msk"), None),
    "AztaroK_Middle":       ("AztaroK_Middle", "spr", "self", None, None),
    "AztaroK_Right":        ("AztaroK_Right", "spr", "mask", ("AztaroK_Right_Mask", "msk"), None),

    # Panels, arrows and the title.
    "Inventory_TL":         ("Inventory_TL", "spr", "over", None, None),
    "Inventory_TR":         ("Inventory_TR", "spr", "over", None, None),
    "Inventory_BL":         ("Inventory_BL", "spr", "over", None, None),
    "Inventory_BR":         ("Inventory_BR", "spr", "over", None, None),
    "Inventory_Marker":     ("Inventory_Marker", "spr", "self", None, None),
    "Inventory_Helmet_Marker": ("Inventory_Helmet_Marker", "spr", "self", None, None),
    "Arrow_Left":           ("Arrow_Left", "spr", "over", None, None),
    "Arrow_Right":          ("Arrow_Right", "spr", "over", None, None),
    "Arrow_Up_Small":       ("Arrow_Up_Small", "spr", "self", None, None),
    "Arrow_Down_Small":     ("Arrow_Down_Small", "spr", "self", None, None),
    "Arrow_Up_Dialogue":    ("Arrow_Up_Dialogue", "spr", "self", None, None),
    "Arrow_Down_Dialogue":  ("Arrow_Down_Dialogue", "spr", "self", None, None),
    "Rune_Symbols":         ("Rune_Symbols", "spr", "over", None, None),
    "TitleScreen":          ("TitleScreen", "cmp", "self", None, None),
    "TitleScreen_PressA":   ("TitleScreen_PressA", "cmp", "self", None, None),
    "Sounds":               ("Sounds", "spr", "over", None, None),
}

# The names and effects in the shops, and the spinning rune's nine frames
# (the game drew every other one of the seventeen).
for i in range(6):
    SPRITES[f"ItemShop_Names_{i:02}"] = (f"ItemShop_Names_{i:02}", "cmp", "self", None, None)
    SPRITES[f"ItemShop_Effect_{i:02}"] = (f"ItemShop_Effect_{i:02}", "cmp", "self", None, None)
for i in range(4):
    SPRITES[f"RuneShop_Names_{i:02}"] = (f"RuneShop_Names_{i:02}", "cmp", "self", None, None)
    SPRITES[f"RuneShop_Effect_{i:02}"] = (f"RuneShop_Effect_{i:02}", "cmp", "self", None, None)
for i in range(9):
    SPRITES[f"Rune_Frame_{i:02}"] = (f"Rune_Frame_{i * 2:02}", "cmp", "self", None, None)

# Colours put on after the conversion: name (or a name's start): {from: to}.
COLOURS = {
    "Pumpkin": {WHITE: ORANGE},
    "Grass": {BLACK: GREEN_DK, WHITE: GREEN},
    "Town_Ground": {WHITE: BROWN},
    "Tree": {BLACK: BLACK},
    "Coins": {WHITE: GOLD},
    "UOM_GP": {WHITE: GOLD},
    "UOM_SP": {WHITE: PURPLE},
    "DMGFire": {WHITE: RED},
    "DMGMist": {WHITE: GREEN},
    "HP": {BLACK: RED},
    "hpGauge": {},
    "Castle_DarkBrick": {WHITE: GREY_DK},
    "Castle_Floor": {WHITE: GREY_LT},
    "Castle_Stairs": {WHITE: GREY_LT},
    "Chain": {WHITE: GREY_LT},
    "Chest": {WHITE: GOLD},
    "Skull": {WHITE: GREY_LT},
    "ItemShop_Potions": {WHITE: RED},
    "GelatinousCube": {WHITE: GREEN},
    "AztaroK_Middle": {WHITE: PURPLE},
    "MrBlinky": {},
}


def decode(source, fmt, arrays, size=None):
    """Frames of 0/1 rows."""
    data = arrays[source]
    if fmt == "cmp":
        return [ab.compressed(data)]
    if fmt == "msk":
        return ab.mask_frames(data, *size)
    return ab.sprite_frames(data)


def flood(px, seeds, passable):
    """The pixels reachable from seeds through passable ones (4-connected)."""
    h, w = len(px), len(px[0])
    seen = set()
    stack = [s for s in seeds if passable(px[s[1]][s[0]])]
    while stack:
        x, y = stack.pop()
        if (x, y) in seen:
            continue
        seen.add((x, y))
        for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= nx < w and 0 <= ny < h and (nx, ny) not in seen and passable(px[ny][nx]):
                stack.append((nx, ny))
    return seen


def convert(name, frame, mode, mask, extra):
    h, w = len(frame), len(frame[0])
    if mode == "over":
        px = [[WHITE if c else BLACK for c in row] for row in frame]
    elif mode == "self":
        px = [[WHITE if c else CLEAR for c in row] for row in frame]
    elif mode == "erase":
        px = [[BLACK if c else CLEAR for c in row] for row in frame]
    else:
        px = [[(WHITE if c else BLACK) if m else CLEAR for c, m in zip(row, mrow)] for row, mrow in zip(frame, mask)]

    if extra == "sky":
        seeds = [(x, 0) for x in range(w)] + [(0, y) for y in range(h)] + [(w - 1, y) for y in range(h)]
        for x, y in flood(px, seeds, lambda c: c == WHITE):
            px[y][x] = CLEAR
    elif extra == "fill":
        seeds = [(x, 0) for x in range(w)] + [(x, h - 1) for x in range(w)] + \
                [(0, y) for y in range(h)] + [(w - 1, y) for y in range(h)]
        outside = flood(px, seeds, lambda c: c == CLEAR)
        for y in range(h):
            for x in range(w):
                if px[y][x] == CLEAR and (x, y) not in outside:
                    px[y][x] = WHITE

    for key, remap in COLOURS.items():
        if name == key or name.startswith(key + "_"):
            px = [[remap.get(c, c) for c in row] for row in px]
            break
    return px


def save(name, px):
    h, w = len(px), len(px[0])
    im = Image.new("RGBA", (w, h))
    im.putdata([(0, 0, 0, 0) if c == CLEAR else (*PAL[c], 255) for row in px for c in row])
    im.save(ART / f"{name}.png")


def font():
    """The original's 3x6 font (Font3x6.cpp, its glyphs 3 columns of 8 rows) as art/Font3x6.png:
    each glyph 3 pixels wide, a pixel apart, in the order the font has them."""
    import re
    text = FONT_SRC.read_text()
    body = text[text.index("font_images[] = {") + len("font_images[] = {"):]
    body = body[:body.index("};")]
    body = re.sub(r"//[^\n]*", "", body)
    values = [int(v, 0) for v in body.replace("\n", " ").split(",") if v.strip()]
    w, h, glyphs = values[0], values[1], values[2:]
    n = len(glyphs) // w
    px = [[CLEAR] * (n * (w + 1)) for _ in range(h)]
    for g in range(n):
        for c in range(w):
            col = glyphs[g * w + c]
            for y in range(h):
                if col >> y & 1:
                    px[y][g * (w + 1) + c] = WHITE
    save("Font3x6", px)
    return n


def main():
    existing = list(ART.glob("*.png"))
    if existing and "--force" not in sys.argv:
        if input(f"art/ has {len(existing)} PNGs: overwrite them with the original's pictures? [y/N] ").lower() != "y":
            return
    ART.mkdir(exist_ok=True)
    arrays = ab.read_arrays()
    count = 0
    for name, (source, fmt, mode, mask, extra) in SPRITES.items():
        frames = decode(source, fmt, arrays)
        masks = None
        if mask:
            size = (len(frames[0][0]), len(frames[0]))
            masks = decode(mask[0], mask[1], arrays, size)
        for i, frame in enumerate(frames):
            out = name if len(frames) == 1 else f"{name}_{i:02}"
            save(out, convert(name, frame, mode, masks[min(i, len(masks) - 1)] if masks else None, extra))
            count += 1
    glyphs = font()
    print(f"{count} pictures and the font ({glyphs} glyphs) in art/")


if __name__ == "__main__":
    main()
