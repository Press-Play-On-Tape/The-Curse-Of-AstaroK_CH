#include "Platform.h"

Platform platform;

uint8_t Platform::randomLFSR(uint8_t min, uint8_t max) {

  uint16_t r = rnd;
  r ^= (uint16_t)micros();                      // some timing randomness, as TCNT0 gave
  (r & 1) ? r = (r >> 1) ^ 0xB400 : r >>= 1;
  rnd = r;

  if (max <= min) return min;
  return r % (max - min) + min;

}

void Platform::invert(bool on) {

  if (on != inverted) {
    inverted = on;
    gfx_setInverted(on);
  }

}
