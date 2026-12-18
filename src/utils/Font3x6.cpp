#include "Font3x6.h"

#include <CHGame.h>
#include "../images/Images.h"
#include "Palettes.h"

namespace {

    constexpr uint8_t FONT3X6_WIDTH = 3;

    constexpr char CHAR_SPACE = 32;
    constexpr char CHAR_LETTER_Z = 90;
    constexpr char CHAR_LETTER_A_LOWER = 97;

}

Font3x6::Font3x6(uint8_t lineHeight) {

  _lineHeight = lineHeight;
  _letterSpacing = 1;

  _cursorX = _cursorY = _baseX = 0;
  _textColour = Colour::White;

}

void Font3x6::print(char c) {

  write(c);

}

void Font3x6::print(const char *str) {

  while (*str) write(*str++);

}

void Font3x6::printNumber(uint8_t n) {

  char buf[4];
  char *str = &buf[sizeof(buf) - 1];
  *str = '\0';

  do {
    char c = n % 10;
    n /= 10;
    *--str = c + '0';
  } while (n);

  print(str);

}

void Font3x6::printNumberln(uint8_t n) {

  printNumber(n);
  print('\n');

}

void Font3x6::write(uint8_t c) {

  c &= 0x7F;

  if (c == '\n') {
    _cursorX = _baseX;
    _cursorY += _lineHeight;
  }
  else {
    printChar(c, _cursorX, _cursorY);
    if (c == ' ' || c == 'i' || c == 'I' || c == '\'') {
      _cursorX += 2;
    }
    else if ((c >= '"' && c <= '%') || c == 'l' || c == 'L') {
      _cursorX += 3;
    }
    else {
      _cursorX += FONT3X6_WIDTH + _letterSpacing;
    }
  }

}

void Font3x6::printChar(const char c, const int16_t x, int16_t y) {

  int16_t idx = c - CHAR_SPACE;

  if (c >= CHAR_LETTER_A_LOWER) {
    idx -= CHAR_LETTER_A_LOWER - CHAR_LETTER_Z - 1;
  }

  if (idx < 0 || idx >= Images::FontGlyphs) return;

  ++y;

  const uint8_t *cols = &Images::Font3x6[idx * FONT3X6_WIDTH];

  for (uint8_t i = 0; i < FONT3X6_WIDTH; i++) {

    uint8_t col = cols[i];

    for (uint8_t r = 0; col; r++, col >>= 1) {
      if (col & 1) gfx_pixel(x + i, y + r, _textColour);
    }

  }

}

int16_t Font3x6::textWidth(const char *str, int16_t &left) const {

  int16_t x = 0, first = 32767, last = -1;

  for (; *str && *str != '\n'; str++) {

    uint8_t c = *str & 0x7F;
    int16_t idx = c - CHAR_SPACE;
    if (c >= CHAR_LETTER_A_LOWER) idx -= CHAR_LETTER_A_LOWER - CHAR_LETTER_Z - 1;

    if (idx >= 0 && idx < Images::FontGlyphs) {
      const uint8_t *cols = &Images::Font3x6[idx * FONT3X6_WIDTH];
      for (uint8_t i = 0; i < FONT3X6_WIDTH; i++) {
        if (cols[i]) {
          if (x + i < first) first = x + i;
          if (x + i > last) last = x + i;
        }
      }
    }

    // The same steps as write().
    if (c == ' ' || c == 'i' || c == 'I' || c == '\'') x += 2;
    else if ((c >= '"' && c <= '%') || c == 'l' || c == 'L') x += 3;
    else x += FONT3X6_WIDTH + _letterSpacing;

  }

  if (last < 0) { left = 0; return 0; }
  left = first;
  return last - first + 1;

}

void Font3x6::setCursor(const int16_t x, const int16_t y) {

  _cursorX = x;
  _baseX = x;
  _cursorY = y;

}

void Font3x6::setTextColor(const uint8_t colour) {

  _textColour = colour;

}

void Font3x6::setHeight(const uint8_t lineHeight) {

  _lineHeight = lineHeight;

}
