#pragma once

#include <CHGame.h>

// ----------------------------------------------------------------------------
//  What the original asked of the Arduboy (its Arduboy2Ext), on CHGame:
//  the buttons, the frame count, its random numbers and the inverted screen
//  it flashed when someone is hit.
//
class Platform {

  public:

    uint8_t justPressedButtons() const          { return chgame.justPressedMask(); }
    uint8_t pressedButtons() const              { return chgame.buttons(); }

    uint8_t getFrameCount(uint8_t mod) const    { return chgame.frameCount % mod; }
    bool getFrameCountHalf(uint8_t mod) const   { return getFrameCount(mod) > (mod / 2); }
    bool everyXFrames(uint8_t n) const          { return chgame.everyXFrames(n); }

    // min .. max - 1, as the original's; min when there is no range.
    uint8_t randomLFSR(uint8_t min, uint8_t max);

    // The panel's colours inverted (the original's arduboy.invert()).
    void invert(bool on);

  private:

    uint16_t rnd = 0xACE1;
    bool inverted = false;

};

extern Platform platform;
