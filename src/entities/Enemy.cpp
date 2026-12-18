#include "Enemy.h"

#include <string.h>

#include "../images/Images.h"
#include "../utils/Constants.h"
#include "../utils/Messages.h"
#include "../utils/Palettes.h"
#include "../utils/Platform.h"

Enemy::Enemy() {}

EnemyType Enemy::getEnemyType() {
  return this->enemyType;
}

uint8_t Enemy::getHP() {
  return this->hp;
}

uint8_t Enemy::getDEF() {
  return this->def;
}

void Enemy::incEnemyType() {
  setEnemyType(++this->enemyType);
}

void Enemy::decEnemyType() {
  setEnemyType(--this->enemyType);
}

void Enemy::setEnemyType(EnemyType enemyType) {

  this->enemyType = enemyType;
  this->frame = 0;

  for (uint8_t x = 0; x < 3; x++) {
    this->names[x] = platform.randomLFSR(0, RandomNames_Count);
  }

}

void Enemy::setHP(uint8_t hp) {
  this->hp = hp;
  this->hpMax = hp;
}

void Enemy::setDEF(uint8_t def) {
  this->def = def;
}

void Enemy::inflictDMG(uint8_t dmg) {

  uint8_t hpAdj = (dmg > this->def ? dmg - this->def : 0);

  if (this->hp > hpAdj) {
    this->hp = this->hp - hpAdj;
  }
  else {
    this->hp = 0;
  }

}

static const uint8_t largeWerewolf_Head_Offset[] = { 0, 1, 1 };
static const uint8_t largeWerewolf_Torso_Offset[] = { 0, 0, 1 };
static const uint8_t aztarok_Left_Offset[] = { 1, 0, 0, 1 };
static const uint8_t aztarok_Middle_Offset[] = { 0, 1, 2, 1 };
static const uint8_t aztarok_Right_Offset[] = { 1, 1, 0, 0 };


// The original's y, 0 .. 63, is the scene's: Screen::SceneY down.

void Enemy::render(Font3x6 &font3x6) {

  constexpr int16_t y = Screen::SceneY;

  switch (this->enemyType) {

    case EnemyType::Skeleton:
      Images::draw(Images::Skeleton[frame], 86, y + 34);
      this->updateFrame(3);
      break;

    case EnemyType::SmallWerewolf:
      Images::draw(Images::SmallWerewolf[frame], 86, y + 34);
      this->updateFrame(3);
      break;

    case EnemyType::GelatinousCube:
      Images::draw(Images::GelatinousCube[frame], 75, y + 18);
      this->updateFrame(4);
      break;

    case EnemyType::LargeWerewolf:
      Images::draw(Images::LargeWerewolf_Torso, 75, y + 26 + largeWerewolf_Torso_Offset[frame]);
      Images::draw(Images::LargeWerewolf_Head, 76, y + 21 + largeWerewolf_Head_Offset[frame]);
      Images::draw(Images::LargeWerewolf_Bottom, 84, y + 42);
      this->updateFrame(3);
      break;

    case EnemyType::Astarok:
      Images::draw(Images::AztaroK_Middle, 77, y + 21 + aztarok_Middle_Offset[frame]);
      Images::draw(Images::AztaroK_Left, 65, y + 30 + aztarok_Left_Offset[frame]);
      Images::draw(Images::AztaroK_Right, 102, y + 30 + aztarok_Right_Offset[frame]);
      this->updateFrame(4);
      break;

  }


  // Draw enemy gauge ..

  Images::draw(Images::Enemy_InfoPanel, 73, y - 3);      // its bar's inside: x 76 .. 107, y + 7 .. y + 9

  if ((this->hp < Constants::HP_FlashThreshold && platform.getFrameCountHalf(32)) || this->hp >= Constants::HP_FlashThreshold) {

    uint16_t hpInc = (32 * this->hp) / this->hpMax;
    if (hpInc > 32) hpInc = 32;

    for (uint8_t x = 0; x < hpInc; x = x + 2) {
      gfx_vline(76 + x, y + 7, 3, Colour::Red);
    }

  }

  // The name, centred in the panel's top box (its inside is x 77 .. 106).

  char name[8];
  int16_t left;
  this->getName(name);
  int16_t width = font3x6.textWidth(name, left);

  font3x6.setCursor(73 + 4 + (30 - width) / 2 - left, y - 2);
  font3x6.print(name);

}

void Enemy::updateFrame(uint8_t frameMax) {

  if (platform.everyXFrames(8)) {
    frame++;
    if (frame == frameMax) frame = 0;
  }

}


void Enemy::getName(char *name) {

  if (this->enemyType != EnemyType::Astarok) {

    for (uint8_t x = 0; x < 3; x++) {
      name[x * 2] = RandomNames[this->names[x] * 2];
      name[x * 2 + 1] = RandomNames[this->names[x] * 2 + 1];
    }

    name[6] = 0;

  }
  else {
    strcpy(name, Messages::Astarok_Name);
  }

}

void Enemy::renderName(Font3x6 &font3x6) {

  char name[8];
  this->getName(name);
  font3x6.print(name);

}
