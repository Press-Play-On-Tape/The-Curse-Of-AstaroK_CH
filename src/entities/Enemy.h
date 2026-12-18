#pragma once

#include <stdint.h>
#include "../utils/Enums.h"
#include "../utils/Font3x6.h"

class Enemy { 
    
  public:

    Enemy();

    EnemyType getEnemyType();
    uint8_t getHP();
    uint8_t getDEF();

    void setEnemyType(const EnemyType value);
    void setHP(const uint8_t hp);
    void setDEF(const uint8_t def);

    void inflictDMG(const uint8_t dmg);
    void render(Font3x6 &font3x6);
    void getName(char *name);                 // up to 7 letters, and the 0
    void renderName(Font3x6 &font3x6);

    void incEnemyType();
    void decEnemyType();

  private: 

    void updateFrame(uint8_t frameMax);

  private:

    EnemyType enemyType;
    uint8_t hp;
    uint8_t def;
    uint8_t hpMax;
    uint8_t frame;
    uint8_t names[3];

};
