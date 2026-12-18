#include "TownItem.h"

#include "../images/Images.h"
#include "../utils/Constants.h"
#include "../utils/Platform.h"

ItemType TownItem::getItemType() {

  return this->itemType;

}

void TownItem::setItemType(const ItemType itemType, const RenderPosition renderPosition) {

  this->itemType = itemType;
  this->renderPosition = renderPosition;

}

uint16_t TownItem::getX() {

  return this->x;

}

bool TownItem::getEnabled() {

  return this->enabled;

}

RenderPosition TownItem::getRenderPosition() {

  return this->renderPosition;

}

void TownItem::setX(const uint16_t x) {

  this->x = x;

}

void TownItem::setEnabled(const bool enabled) {

  this->enabled = enabled;

}

void TownItem::setRenderPosition(const RenderPosition renderPosition) {

  this->renderPosition = renderPosition;

}


// The original's y, 0 .. 63, is the scene's: Screen::SceneY down.

void TownItem::render(const int16_t xPos, const RenderPosition renderPosition, const bool gameOver) {

  if (this->renderPosition == renderPosition) {

    // x is unsigned in the original; its sums wrapped to 16 bits, as these do.
    const int16_t x = static_cast<int16_t>(this->x + xPos);
    constexpr int16_t y = Screen::SceneY;

    switch (this->itemType) {

      case ItemType::Crates:
        Images::draw(Images::Crates, x - 6, y + 33);
        break;

      case ItemType::Castle_01:
        Images::draw(Images::Castle_LH_Top, x - 21, y + 10);
        Images::draw(Images::Castle_RH_Top, x - 13, y + 2);
        Images::draw(Images::Castle_LH_Mid, x - 21, y + 18);
        Images::draw(Images::Castle_LH_Bottom, x - 28, y + 34);

        if (gameOver) {
          Images::draw(Images::ClosedDoor, x - 9, y + 36);
        }

        break;

      case ItemType::Castle_02:
        Images::draw(Images::Castle_RH_Bottom, x, y + 34);
        break;

      case ItemType::Tombstone:
        Images::draw(Images::Tombstone, x - 4, y + 34);
        break;

      case ItemType::Pumpkin:
        Images::draw(Images::Pumpkin, x, y + 40);
        break;

      case ItemType::SavingPost:
        Images::draw(Images::SavingPost, x, y + 34);
        break;

      case ItemType::NPC:

        if (gameOver) {
          Images::draw(Images::NPC_EOG[this->mask], x - 4, y + 37);
        }
        else {
          Images::draw(Images::NPC[this->mask], x - 5, y + 34);
        }

        if (platform.everyXFrames(8)) {
          this->mask++;
          if (this->mask == 3) { this->mask = 0; }
        }

        break;

      case ItemType::HP:

        if (this->enabled) {

          if (platform.getFrameCountHalf(32)) {
            Images::draw(Images::HP, x - 5, y + 43);
          }

        }

        break;

      default: break;

    }

  }

}
