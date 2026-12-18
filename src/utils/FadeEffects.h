#pragma once

#include <CHGame.h>
#include "Constants.h"
#include "Palettes.h"

// ----------------------------------------------------------------------------
//  The original's fade in: black lines on alternate rows, drawn in from the
//  left and the right, shortening each frame. Here it covers the screen
//  above the HUD.
//
class FadeInEffect {

  private:

    uint8_t fadeWidth = Screen::Width;
    uint8_t fadeSpeed = 1;

  public:

    void reset(uint8_t speed) {
      this->fadeWidth = Screen::Width;
      this->fadeSpeed = speed;
    }

    bool isComplete(void) const {
      return (this->fadeWidth == 0);
    }

    void update(void) {
      if (this->fadeWidth > 0)
        this->fadeWidth = this->fadeWidth - this->fadeSpeed;
    }

    void draw() const {

      for (int16_t i = 0; i < (Screen::HudY / 2); ++i) {

        gfx_hline(0, (i * 2), this->fadeWidth, Colour::Black);
        gfx_hline((Screen::Width - this->fadeWidth), (i * 2) + 1, this->fadeWidth, Colour::Black);

      }

    }

};
