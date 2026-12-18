#pragma once

// The game's pictures. The sprites themselves are made from art/*.png by
// scripts/make_art.py (Sprites.h), packed to fit the flash; these unpack and
// draw them.

#include <CHGame.h>
#include "Sprites.h"

namespace Images {

    // A packed sprite as sprite4() takes it: in RAM, until the next is unpacked.
    const uint8_t *unpack(const uint8_t *packed);

    // A packed sprite's size.
    inline uint8_t width(const uint8_t *packed)     { return packed[1]; }
    inline uint8_t height(const uint8_t *packed)    { return packed[2]; }

    // Draws a packed sprite; mirrored left to right with flip, its colours
    // changed with remap (16 entries).
    inline void draw(const uint8_t *packed, int x, int y, bool flip = false, const uint8_t *remap = nullptr) {
        sprite4(unpack(packed), x, y, remap, 256, flip ? SPR_FLIP_H : 0);
    }

    // A backdrop strip (Sky: art/Sky.png) repeated across the screen, from
    // the top down.
    void drawBackdrop(const uint8_t (*rows)[4], uint8_t height);

    // The town's sky (art/Sky.png).
    inline void drawSky()       { drawBackdrop(Sky, SkyHeight); }

    // A wall (art/Castle_Wall.png) tiled across the screen, its top at y.
    void drawWall(const uint8_t *packed, int16_t y = 0);

}
