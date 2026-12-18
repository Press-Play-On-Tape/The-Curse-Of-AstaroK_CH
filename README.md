# The Curse of AstaroK — CHGame

Press Play On Tape's Arduboy game, converted for the CHGame (128 x 128, 16 colours).
The Arduboy original, with its own [README](original/README.md), is kept in `original/`.

## Screen layout

| Rows    | What |
|---------|------|
| 0–53    | Town: the dithered sky (dark blue at the top, sky blue at the horizon) and clouds. Castle and shops: a wall backdrop. Dialogues are drawn here, over the sky. |
| 54–117  | The original 128 x 64 picture, unscaled |
| 118–127 | The HUD: Health (red when below 8), Skill, Defence, Gold |

Talk dialogues show all their lines at once (up to 7), and the inventory panel lists every item, so neither scrolls.

## Editing the art

Every picture is in `art/*.png`, drawn at its real size in the game's 16 colours. Magenta (`#FF00FF`) is transparent.

- **Colours to paint with:** `art/palette/Curse.clr` (Mac colour picker: *Colour Palettes* tab → menu → *Open…*, or copy it to `~/Library/Colors`). `art/palette/Curse.ase` is for Photoshop, Aseprite and similar. The `Curse_Splash` files hold the splash screen's colours.
- **After editing:** run `python3 scripts/make_art.py`. It rebuilds `src/images/Sprites.*` and writes `art/sheet.png`, which shows every sprite.
- **Changing the palette:** edit `PAL_444` in `scripts/make_art.py` and `Palettes::Game` in `src/utils/Palettes.h`, then run `python3 scripts/make_swatches.py`.
- **Special images:**
  - `art/Sky.png`: an 8-pixel-wide strip, tiled across the screen.
  - `art/HUD.png`: the HUD.
  - `art/Castle_Wall.png`: tiled along the top of the screen in the castle.
  - `art/Shop_TopBrick.png`: scattered above the shops; the positions are `ShopBricks` in `src/Game_PlayGame_Render.cpp`.

## Building

1. Build the sketch in the Arduino IDE for the CHGame `rev0` and `rev1` boards.
2. Copy each `.bin` to `build/<board>/The-Curse-Of-AstaroK_CH.bin`.
3. Pack the cart:
   ```
   python3 scripts/make_chgame.py --sdk <CHGame repository>
   ```
   This writes `build/The-Curse-Of-AstaroK_CH.chgame`.

The menu picture, `docs/cart.png`, is made by `python3 scripts/make_cart.py`, from a host test screenshot.

## Host test

```
sh scripts/host_test/run.sh [frames] [seed]
```

This plays the game on the Mac with random button presses, under UBSan. It saves a frame of each view to `scripts/host_test/shots/*.ppm`.

## Changes from the Arduboy version

- **Exit:** hold START for 3 s to go back to the menu (CHGame's standard). This replaces the original's DOWN-held exit.
- **Enemy-hit sound:** plays once per hit.
- **Fix:** pressing DOWN on the inventory's Runes page with no runes no longer hangs the game. The original has this bug.
