#pragma once

#include <stdint.h>

// ----------------------------------------------------------------------------
//  The original's 3x6 font, with its cursor, in any colour. The glyphs are
//  art/Font3x6.png (Images::Font3x6).
//
class Font3x6 {

  public:

    Font3x6(uint8_t lineHeight = 9);

    void print(char c);
    void print(const char *str);
    void printNumber(uint8_t n);
    void printNumberln(uint8_t n);

    void write(uint8_t c);

    void printChar(const char c, const int16_t x, int16_t y);
    void setCursor(const int16_t x, const int16_t y);
    int16_t getCursorX() const { return _cursorX; }

    // The width in pixels of a line of text as it is drawn, from its first
    // lit column to its last (so narrow letters such as I count as narrow);
    // left is set to how far that first lit column is from the cursor.
    int16_t textWidth(const char *str, int16_t &left) const;

    void setTextColor(const uint8_t colour);
    void setHeight(const uint8_t lineHeight);

  private:

    int16_t _cursorX;
    int16_t _baseX;           // needed for linebreak.
    int16_t _cursorY;

    uint8_t _textColour;
    uint8_t _letterSpacing;
    uint8_t _lineHeight;

};
