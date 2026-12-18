#pragma once

#include "../utils/Platform.h"
#include "../utils/Constants.h"
#include <string.h>


class Rune { 
    
  public:

    Rune();

    bool getReroll();
    void setReroll(const bool value);
    void alternateReroll();

    void startSpinning();
    void update();
    bool isRotating();
    bool isRotatingOrRerolling();

    uint8_t getValue();
    uint8_t getFrame();
    void setValue(uint8_t value);
    
  private:

  private:

    uint8_t index;
    uint8_t frame;
    uint8_t value;
    bool reroll;

};
