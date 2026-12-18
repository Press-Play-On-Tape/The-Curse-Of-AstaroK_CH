#!/usr/bin/env python3
"""Makes docs/cart.png, the game's picture in CHGame's visual menu (128 x 128):
the town at dusk from a frame of the game (scripts/host_test/shots/Town.ppm,
made by run.sh), with the title (art/TitleScreen.png) over its sky.

    sh scripts/host_test/run.sh && python3 scripts/make_cart.py

The menu allows 11 colours besides its own four (#FFF4D6, #808080, #000000,
#D62020: the SDK's spec/card.md), so the game's white, greys, black and red
become those; if there are still more than 11, the least used become the
nearest of the rest. Run it again after changing the art, or paint docs/cart.png
by hand instead (and stop running this).
"""
from pathlib import Path

from PIL import Image

from collections import Counter

from make_art import PAL


def nearest(p, colours):
    return min(colours, key=lambda c: sum((a - b) ** 2 for a, b in zip(p, c)))

ROOT = Path(__file__).resolve().parent.parent
SHOT = ROOT / "scripts" / "host_test" / "shots" / "Town.ppm"

TO_MENU = {PAL[0]: (0, 0, 0), PAL[1]: (255, 244, 214), PAL[6]: (128, 128, 128),
           PAL[7]: (128, 128, 128), PAL[12]: (214, 32, 32)}
MENU = {(0, 0, 0), (255, 244, 214), (128, 128, 128), (214, 32, 32)}


def main():
    town = Image.open(SHOT).convert("RGB")
    cart = Image.new("RGB", (128, 128), PAL[5])

    # The town picture ends at the HUD (row 118): it goes to the bottom, the top of the sky above it.
    cart.paste(town.crop((0, 0, 128, 118)), (0, 10))
    cart.paste(town.crop((0, 0, 128, 10)), (0, 0))

    # The title as the game shows it: each colour the nearest of the palette (near-magenta clear).
    title = Image.open(ROOT / "art" / "TitleScreen.png").convert("RGBA")
    title.putdata([(0, 0, 0, 0) if p[3] < 128 or nearest(p[:3], PAL) == PAL[15] else (*nearest(p[:3], PAL[:15]), 255)
                   for p in title.getdata()])
    cart.paste((0, 0, 0), (0, 6, 128, 10 + title.height))         # on black, as on the title screen
    cart.paste(title, ((128 - title.width) // 2, 8), title)

    cart.putdata([TO_MENU.get(p, p) for p in cart.getdata()])

    # Too many colours: the least used become the nearest of the rest, until 11 are left.
    merged = []
    while True:
        counts = Counter(p for p in cart.getdata() if p not in MENU)
        if len(counts) <= 11:
            break
        rare = min(counts, key=counts.get)
        into = nearest(rare, [c for c in set(cart.getdata()) if c != rare])
        merged.append(f"{rare} ({counts[rare]} px) into {into}")
        cart.putdata([into if p == rare else p for p in cart.getdata()])
    for m in merged:
        print(f"  merged {m}")
    own = {p for p in cart.getdata()} - MENU
    (ROOT / "docs").mkdir(exist_ok=True)
    cart.save(ROOT / "docs" / "cart.png")
    print(f"docs/cart.png: {len(own)} colours of its own, and {len(set(cart.getdata()) & MENU)} of the menu's")


if __name__ == "__main__":
    main()
