#include "Images.h"

namespace Images {

    // The packing is scripts/make_art.py's pack(): [0, w, h, rows] as it is,
    // or [1, w, h, length (low byte first), LZ data]. In the LZ data a flags
    // byte comes before each eight items, lowest bit first: 0 a byte, 1 a
    // copy of 3 .. 34 bytes from up to 2048 back.

    namespace {
        uint8_t buffer[UnpackSize + 2];
        const uint8_t *last = nullptr;
    }

    const uint8_t *unpack(const uint8_t *packed) {

        if (packed[0] == 0) return packed + 1;
        if (packed == last) return buffer;              // drawn again, as it is

        buffer[0] = packed[1];
        buffer[1] = packed[2];

        uint16_t length = packed[3] | (packed[4] << 8);
        const uint8_t *in = packed + 5;
        uint8_t *out = buffer + 2;
        uint8_t *end = out + length;

        while (out < end) {

            uint8_t flags = *in++;

            for (uint8_t bit = 0; bit < 8 && out < end; bit++, flags >>= 1) {

                if (flags & 1) {

                    uint16_t back = (in[0] | ((in[1] >> 5) << 8)) + 1;
                    uint8_t n = (in[1] & 31) + 3;
                    in += 2;

                    const uint8_t *from = out - back;
                    while (n--) *out++ = *from++;

                }
                else {

                    *out++ = *in++;

                }

            }

        }

        last = packed;
        return buffer;

    }


    // Each row of a backdrop is 8 pixels (4 bytes) repeated across: one 32-bit
    // word, written 16 times straight into the framebuffer.

    void drawBackdrop(const uint8_t (*rows)[4], uint8_t height) {

        for (uint16_t y = 0; y < height && y < GFX_H; y++) {

            const uint8_t *r = rows[y];
            uint32_t word = r[0] | (r[1] << 8) | (r[2] << 16) | ((uint32_t)r[3] << 24);
            uint32_t *row = (uint32_t *)(gfx_fb + y * GFX_FB_STRIDE);

            for (uint16_t i = 0; i < GFX_FB_STRIDE / 4; i++) row[i] = word;

        }

    }

    void drawWall(const uint8_t *packed, int16_t y) {

        for (int16_t x = 0; x < GFX_W; x += width(packed)) {
            draw(packed, x, y);
        }

    }

}
