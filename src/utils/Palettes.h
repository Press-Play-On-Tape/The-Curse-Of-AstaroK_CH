#pragma once

#include <stdint.h>

// ----------------------------------------------------------------------------
//  The palettes, RGB444. Game is PAL_444 in scripts/make_art.py: change the
//  two together (and run make_art.py). Colour 15 is never drawn: span4
//  sprites keep it for "clear".
//
namespace Palettes {

    static const uint16_t Game[16] = {
        0x000,      //  0 black
        0xFFF,      //  1 white
        0x9CF,      //  2 sky blue, at the ground
        0x69E,      //  3 sky, higher
        0x36C,      //  4 sky, higher still
        0x138,      //  5 dark blue, the top of the sky
        0xAAB,      //  6 light grey
        0x556,      //  7 dark grey
        0x952,      //  8 brown
        0xF72,      //  9 orange (the pumpkin's)
        0xFD3,      // 10 gold
        0x5C3,      // 11 green
        0xE23,      // 12 red
        0x631,      // 13 dark brown
        0xA10,      // 14 dark red (the pumpkin's shading)
        0xF0F,      // 15 clear: never drawn
    };

    // The Press Play On Tape splash's own colours (Scopa's).
    static const uint16_t Splash[16] = {
        0x000,      //  0 black
        0xFFF,      //  1 white
        0x00F,      //  2 blue
        0x29F,      //  3 light blue
        0xF04,      //  4 red
        0xF91,      //  5 orange
        0xFF1,      //  6 yellow
        0x174,      //  7 dark green
        0x000, 0x000, 0x000, 0x000, 0x000, 0x000, 0x000,
        0xF0F,      // 15 clear: never drawn
    };

    namespace SplashColour {
        constexpr uint8_t White = 1;
    }

}

namespace Colour {

    constexpr uint8_t Black = 0;
    constexpr uint8_t White = 1;
    constexpr uint8_t SkyGround = 2;
    constexpr uint8_t Sky = 3;
    constexpr uint8_t SkyHigh = 4;
    constexpr uint8_t SkyTop = 5;
    constexpr uint8_t LightGrey = 6;
    constexpr uint8_t DarkGrey = 7;
    constexpr uint8_t Brown = 8;
    constexpr uint8_t Orange = 9;
    constexpr uint8_t Gold = 10;
    constexpr uint8_t Green = 11;
    constexpr uint8_t Red = 12;
    constexpr uint8_t DarkBrown = 13;
    constexpr uint8_t DarkRed = 14;
    constexpr uint8_t Clear = 15;

}
