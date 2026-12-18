#include "Game.h"

// ----------------------------------------------------------------------------
//  The original's 128 x 64 scene is drawn as it was, SY (Screen::SceneY)
//  down: its y = 0 is the screen's 50. Above it is the town's sky, or a wall
//  in the castle and the shops; below it, the HUD. The dialogues, the
//  inventory and the save menu are drawn from the top of the screen, as
//  they were, so they mostly sit over the sky now, clear of the scene.
//
static constexpr int16_t SY = Screen::SceneY;

// The shops are lifted up the screen and spaced out: a y in the original
// shop scene is ShopY + y, plus ShopGap for each band above it. The left
// column's bands are the up arrow (0), the item (1), its name (2), its
// effect (3) and the down arrow (4); the right's the shopkeeper (1), the
// price (2) and the gold or skill gauge (3), so they line up as they did.
static constexpr int16_t ShopY = SY - 20;
static constexpr int16_t ShopGap = 4;
static constexpr int16_t shopY(int16_t y, uint8_t band) { return ShopY + y + band * ShopGap; }

// Above that, the shop's back wall: a few bricks (art/Shop_TopBrick.png)
// scattered over the black, some mirrored, all clear of the up arrow.
// x, y and whether it is mirrored; the 17 x 11 brick's bottom row is at most
// ShopY - 2.

struct ShopBrick { int8_t x, y; bool flip; };

static constexpr ShopBrick ShopBricks[] = {
  {   2,  3, false },
  {  29, 16, true  },
  {  52,  1, false },
  {  78, 14, false },
  { 102,  4, true  },
  { 116, 17, false },
};

static void playGame_RenderShopBricks() {

  for (const ShopBrick &b : ShopBricks) {
    Images::draw(Images::Shop_TopBrick, b.x, b.y, b.flip);
  }

}


// ---------------------------------------------------------------------------------------------------------------------------
//  Render the state ..
// ---------------------------------------------------------------------------------------------------------------------------
//
void playGame_Render() {

  gfx_clear(Colour::Black);

  switch (playGameVars.viewState) {

    case ViewState::InTown:

      Images::drawSky();

      for (int16_t x = -128 + (playGameVars.world.cloudsXPos & 127); x < 256; x = x + 128) {
        Images::draw(Images::Cloud_01, x, Screen::CloudsY - 8);          // three heights, 16 rows apart at most
        Images::draw(Images::Cloud_02, x + 44, Screen::CloudsY + 8);
        Images::draw(Images::Cloud_01, x + 86, Screen::CloudsY);
      }

      if (mrBlinky < 80) {

        const int8_t xOffset[] = { 0, -1, -2, -2, -1, 0, 1, 2, 2 };
        Images::draw(Images::MrBlinky, playGameVars.world.buildingXPos - 155 + 3 + xOffset[(mrBlinky + 64) & 7], mrBlinky + SY);
        mrBlinky = mrBlinky - 1;

      }

      playGame_RenderTrees(playGameVars.world.buildingXPos);
      playGame_RenderTownItems(RenderPosition::Background);


      // Render buildings ..

      {
        int16_t xPos = playGameVars.world.buildingXPos;
        int16_t x = playGameVars.world.buildings[0];

        Images::draw(Images::ItemsBuilding_Top, x + xPos - 33, SY + 4);
        Images::draw(Images::ItemsBuilding_Bottom, x + xPos - 38, SY + 22);
        Images::draw(Images::Pumpkin, x + xPos + 10, SY + 12);

        if (playGameVars.gameOver) {
          Images::draw(Images::ClosedDoor, x + xPos - 6, SY + 36);
        }

      }

      {
        int16_t xPos = playGameVars.world.buildingXPos;
        int16_t x = playGameVars.world.buildings[1];

        Images::draw(Images::RunesBuilding_Top, x + xPos - 26, SY + 1);
        Images::draw(Images::RunesBuilding_Side, x + xPos + 22, SY + 32);
        Images::draw(Images::RunesBuilding_Side, x + xPos - 45, SY + 32);
        Images::draw(Images::RunesBuilding_Bottom, x + xPos - 26, SY + 17);

        if (playGameVars.gameOver) {
          Images::draw(Images::ClosedDoor, x + xPos - 6, SY + 36);
        }

      }


      // Render town items

      playGame_RenderTownItems(RenderPosition::FrontOfBuildings);

      for (int16_t x = -48 + (playGameVars.world.buildingXPos % 48); x < 128; x = x + 48) {
        Images::draw(Images::Grass, x, SY + 47);
      }

      for (int16_t x = -16 + (playGameVars.world.foregroundXPos % 16); x < 128; x = x + 16) {
        Images::draw(Images::Town_Ground, x, SY + 50);
      }

      playGameVars.player.render(false);
      playGame_RenderTownItems(RenderPosition::FrontOfPlayer);

      break;

    case ViewState::InShopItems:
    case ViewState::InShopItems_ConfirmPurchase:
      {
        uint8_t gp = Player_Items[(playGameVars.itemIdx * 4) + 3];

        playGame_RenderShopBricks();
        playGame_CommonShopItems(Images::ShopKeeper_Item, true);

        switch (playGameVars.itemIdx) {

          case 0 ... Constants::PlayerItems_Count - 1:
            {
              playGame_CommonPrice(Images::UOM_GP, gp / 5);

              if (playGameVars.itemIdx < static_cast<uint8_t>(HelmetType::Count)) {

                Images::draw(Images::ItemShop_HelmetBase, 5, shopY(19, 1));
                Images::draw(Images::ItemShop_Helmet[playGameVars.itemIdx], 24, shopY(7, 1));

              }
              else {

                uint8_t idx = playGameVars.itemIdx - static_cast<uint8_t>(HelmetType::Count);
                Images::draw(Images::ItemShop_HelmetBase, 5, shopY(19, 1));
                Images::draw(Images::ItemShop_Potions[idx], 13, shopY(8, 1));
                Images::draw(Images::ItemShop_Potions[idx], 44, shopY(8, 1));

              }

              playGame_RenderShopItemOrRune(Images::ItemShop_Names[playGameVars.itemIdx], Images::ItemShop_Effect[playGameVars.itemIdx]);

            }
            break;

          case Constants::PlayerItems_Count:
            Images::draw(Images::Bye, 83, shopY(35, 2));
            Images::draw(Images::LeaveShop_Image, 15, shopY(10, 1));
            Images::draw(Images::LeaveShop, 12, shopY(34, 2));
            break;

        }

        playGame_RenderNumber(playGameVars.player.getGP());

      }

      break;

    case ViewState::InShopRunes:
    case ViewState::InShopRunes_ConfirmPurchase:
      {
        playGame_RenderShopBricks();
        playGame_CommonShopItems(Images::ShopKeeper_Rune, false);

        switch (playGameVars.runeIdx) {

          case 0 ... static_cast<uint8_t>(RuneCombinationType_Purchased::Count) - 1:
            {
              uint8_t sp = RuneCombinations[(playGameVars.runeIdx * Constants::RuneCombinations_RecordLength) + 5];
              playGame_RenderShopItemOrRune(Images::RuneShop_Names[playGameVars.runeIdx], Images::RuneShop_Effect[playGameVars.runeIdx]);
              playGame_CommonPrice(Images::UOM_SP, sp / 5);
              playGame_RenderRunes(5, shopY(11, 1), playGameVars.runeIdx);
            }
            break;

          default:
            Images::draw(Images::Bye, 83, shopY(35, 2));
            Images::draw(Images::LeaveShop_Image, 15, shopY(10, 1));
            Images::draw(Images::LeaveShop, 12, shopY(34, 2));
            break;

        }

        playGame_RenderNumber(playGameVars.player.getSP());

      }
      break;

    case ViewState::InDungeon_Entry:
    case ViewState::InDungeon_PlayersTurn:
    case ViewState::InDungeon_EnemysAttacksFirst:
    case ViewState::InDungeon_EnemysTurn:

      Images::drawWall(Images::Castle_Wall, Screen::CastleWallY);

      if (playGameVars.viewState != ViewState::InDungeon_EnemysAttacksFirst && playGameVars.viewState != ViewState::InDungeon_EnemysTurn) {
        playGame_RenderRuneHand(0, 10, 13);
      }

      {
        uint8_t rollsLeft = playGameVars.numberOfRecasts - playGameVars.reroll;
        Images::draw(Images::RollsLeft, 52, SY - 3);
        Images::draw(Images::Numbers_5x4[rollsLeft < Images::Numbers_5x4_Count ? rollsLeft : Images::Numbers_5x4_Count - 1], 56, SY - 1);
      }

      playGame_RenderCastleInterior();
      playGameVars.player.render(true);
      playGameVars.enemy.render(font3x6);

      if (playGameVars.matchedRuneCombination.prevDmg1_Fire > 0 || playGameVars.matchedRuneCombination.prevDmg2_Fire > 0)         { Images::draw(Images::DMGFire, 68, SY); }
      else if (playGameVars.matchedRuneCombination.prevDmg1_Venom > 0 || playGameVars.matchedRuneCombination.prevDmg2_Venom > 0)  { Images::draw(Images::DMGMist, 68, SY); }

      break;

    case ViewState::InDungeon_PlayerDead:

      Images::drawWall(Images::Castle_Wall, Screen::CastleWallY);
      playGame_RenderCastleInterior();
      Images::draw(Images::Tombstone2, playGameVars.player.getX(), SY + 34);
      playGameVars.enemy.render(font3x6);

      break;

    case ViewState::InDungeon_EnemyDead:

      Images::drawWall(Images::Castle_Wall, Screen::CastleWallY);

      if (platform.everyXFrames(16)) { playGameVars.victoryFrame++; if (playGameVars.victoryFrame == 4) playGameVars.victoryFrame = 0; }

      if (playGameVars.gameOver) {

        Images::draw(Images::AztaroK_Dead, 64, SY + 28);

      }

      playGame_RenderCastleInterior();
      playGameVars.player.render(true);

      if (playGameVars.victoryGP > 0) {
        Images::draw(Images::Coins[playGameVars.victoryFrame], Constants::Castle_GoldPosition, SY + 42);
      }

      break;

  }


  if (!fadeInEffect.isComplete()) {

    fadeInEffect.draw();
    fadeInEffect.update();

  }

  if (playGameVars.inventory.show) {

    constexpr int16_t xPos = 55;
    constexpr int16_t yPos = -1;
    constexpr uint8_t width = 74;
    constexpr uint8_t height = Screen::InventoryHeight;

    drawMessageBox(xPos, yPos, width, height);
    font3x6.setCursor(xPos + 19, yPos + 2);
    Images::draw(Images::Arrow_Left, xPos + 10, yPos + 3);
    Images::draw(Images::Arrow_Right, xPos + 61, yPos + 3);

    switch (playGameVars.inventory.mode) {

      case InventoryMode::Inventory:

        font3x6.print(Messages::Inventory_Title);

        if (playGameVars.player.getDistinctItemCount() == 0) {
          playGame_NoneMessage();
        }
        else {

          // Every item fits: the Arduboy showed four and scrolled.

          font3x6.setCursor(xPos + 8, yPos + 19);
          uint8_t renderedItems = 0;

          for (uint8_t x = playGameVars.inventory.topIndex; x < Constants::PlayerItems_Count; x++) {

            uint8_t qty = playGameVars.player.getItemCount(x);

            if (qty > 0) {
              font3x6.print(Messages::PlayerItems[x]);
              if (x < static_cast<uint8_t>(HelmetType::Count)) {
                if (static_cast<uint8_t>(playGameVars.player.getHelmetType()) == x) {
                  Images::draw(Images::Inventory_Helmet_Marker, xPos + width - 10, yPos + 19 + (renderedItems * 9));
                }
              }
              else {
                font3x6.print(Messages::Inventory_Quantity);
                font3x6.printNumber(qty);
              }
              font3x6.print('\n');
              renderedItems++;
            }

          }

          if (renderedItems > 0) Images::draw(Images::Inventory_Marker, xPos + 4, yPos + 23 + (playGameVars.inventory.cursorIndex * 9));

        }
        break;

      case InventoryMode::Statistics:

        font3x6.print(Messages::Statistics_Title);
        font3x6.setCursor(xPos + 8, yPos + 15);
        font3x6.print(Messages::Statistics_Health);
        font3x6.setCursor(xPos + 54, yPos + 15);
        font3x6.printNumberln(playGameVars.player.getHP());
        font3x6.printNumberln(playGameVars.player.getSP());
        font3x6.printNumberln(playGameVars.player.getDEFOverall());
        font3x6.printNumberln(playGameVars.player.getGP());
        font3x6.printNumberln(playGameVars.world.dungeon);

        break;

      case InventoryMode::Runes:

        font3x6.print(Messages::Runes_Title);

        if (playGameVars.inventory.runeIdx == Constants::RuneNoValue) {
          playGame_NoneMessage();
        }
        else {

          playGame_RenderRunes(xPos + 5, 15, playGameVars.inventory.runeIdx);

          uint8_t count = playGameVars.player.getDistinctRuneCombinationCount();

          font3x6.setCursor(xPos + 10 + (count < 2 ? 8 : 0), yPos + 33);
          font3x6.print(Messages::RuneCombination_Purchased[playGameVars.inventory.runeIdx]);
          font3x6.setCursor(xPos + 10 + (count < 2 ? 8 : 0), yPos + 42);
          font3x6.print(Messages::Rune_Effect[playGameVars.inventory.runeIdx]);

          if (count > 1) {
            Images::draw(Images::Arrow_Up_Small, xPos + 58, yPos + 34);
            Images::draw(Images::Arrow_Down_Small, xPos + 58, yPos + 45);
          }

        }

        break;

      case InventoryMode::Enemy:

        font3x6.print(Messages::Enemy_Title);

        switch (playGameVars.viewState) {

          case ViewState::InDungeon_Entry:
          case ViewState::InDungeon_PlayersTurn:
          case ViewState::InDungeon_EnemysTurn:
            font3x6.setCursor(xPos + 7, yPos + 15);
            font3x6.print(Messages::Enemy_Stats);
            font3x6.setCursor(xPos + 43, yPos + 15);
            playGameVars.enemy.renderName(font3x6);

            font3x6.print('\n');
            font3x6.printNumberln(playGameVars.enemy.getHP());
            font3x6.printNumberln(playGameVars.enemy.getDEF());
            break;

          default:
            playGame_NoneMessage();
            break;

        }

        break;

      default: break;

    }

  }

  if (playGameVars.showSaveDialogue && playGameVars.counter == 0) {

    bool saved = gameSave.hasGame();

    drawMessageBox(saved ? 3 : 2, 88);
    font3x6.setCursor(40, 4);

    font3x6.print(Messages::Save_Game_Option);
    if (saved) {
      font3x6.print(Messages::Restore_Game_Option);
    }

    Images::draw(Images::Arrow_Right, 30, 5 + (playGameVars.inventory.saveGameIndex * 9));

  }

  if (playGameVars.message.renderRequired) {

    if (playGameVars.message.message != 0 || playGameVars.counter == Constants::DialogeDelay_MultiPart) {

      if (playGameVars.counter == Constants::DialogeDelay_MultiPart) {

        // A talk dialogue: every line at once, up to Screen::DialogueLines (the Arduboy showed two).

        uint8_t shown = playGame_DialogueLinesShown();

        drawMessageBox(shown, 130);
        font3x6.setCursor(8, 5);

        for (uint8_t i = 0; i < shown; i++) {
          if (i > 0) font3x6.print('\n');
          font3x6.print(Messages::Dialogue[playGameVars.message.arrayIndex + playGameVars.message.topLine + i]);
        }

        if (playGameVars.message.topLine > 0) Images::draw(Images::Arrow_Up_Dialogue, 116, 5);
        if (playGameVars.message.topLine + shown < playGameVars.message.linesOverall) Images::draw(Images::Arrow_Down_Dialogue, 116, 10 + (shown - 1) * 9);

      }
      else {

        drawMessageDialogBox(playGameVars.message.message, playGameVars.message.lines, playGameVars.message.width);

      }

    }
    else {

      switch (playGameVars.viewState) {

        case ViewState::InDungeon_Entry:
        case ViewState::InDungeon_PlayersTurn:

          switch (playGameVars.counter) {

            case Constants::DialogueDelay_Fight_Roll:

              switch (playGameVars.matchedRuneCombination.id) {

                case static_cast<uint8_t>(RuneCombinationType_Purchased::FireBlaze) ... static_cast<uint8_t>(RuneCombinationType_Purchased::Count) - 1:
                  playGame_YouRolledMessage(RuneCombination_Purchased_Captions_Length[playGameVars.matchedRuneCombination.id]);
                  font3x6.print(Messages::Purchased_A);
                  font3x6.print(Messages::RuneCombination_Purchased[playGameVars.matchedRuneCombination.id]);
                  font3x6.print('!');
                  break;

                case RuneCombinationType_Standard::Start ... RuneCombinationType_Standard::End:
                  {
                    uint8_t index = playGameVars.matchedRuneCombination.id - RuneCombinationType_Standard::Start;
                    playGame_YouRolledMessage(RuneCombination_Standard_Captions_Length[index]);
                    font3x6.print(Messages::RuneCombination_Standard[index]);
                  }
                  break;

                case Constants::RuneNoValue:
                  playGame_YouRolledMessage(88);
                  font3x6.print(Messages::Cast_Nothing);
                  break;

              }
              break;

            case Constants::DialogueDelay_Fight_Damage_ThisRoll:
              drawMessageBox(1, 124);
              font3x6.print(Messages::You_Inflicted);
              font3x6.printNumber(playGameVars.matchedRuneCombination.dmg1);
              font3x6.print(Messages::Points_Damage);
              break;

            case Constants::DialogueDelay_Fight_Damage_PrevRoll:
              drawMessageBox(1, 124);
              font3x6.print(Messages::Plus_Extra);
              font3x6.printNumber(playGameVars.matchedRuneCombination.getPrevDmg1(playGameVars.enemy.getEnemyType()));
              font3x6.print(Messages::Points_Damage);
              break;

            case Constants::DialogueDelay_Fight_Health:
              drawMessageBox(1, 124);
              font3x6.print(Messages::You_Regained);
              font3x6.printNumber(playGameVars.matchedRuneCombination.hp);
              font3x6.print(Messages::Health_Points);
              break;

            case Constants::DialogueDelay_Enemy_HP_Steal:
              drawMessageBox(1, 122);
              font3x6.print(Messages::Aztarok_Stole);
              font3x6.printNumber(playGameVars.message.arrayIndex);
              font3x6.print(Messages::Hp_Points);
              break;

          }

          break;

        case ViewState::InDungeon_EnemysTurn:

          switch (playGameVars.counter) {

            case Constants::DialogueDelay_Enemy_Roll:
            case Constants::DialogueDelay_Enemy_Damage:
              drawMessageBox(1, 130);

              playGameVars.enemy.renderName(font3x6);
              font3x6.print(Messages::Attacks);
              font3x6.printNumber(playGameVars.dmgInflictedOnPlayer);
              font3x6.print(Messages::Damage_Points);
              break;

            case Constants::DialogueDelay_Enemy_Item_Steal:
              drawMessageBox(2, 122);
              font3x6.print(Messages::Gelly_Theft);

              if (playGameVars.message.arrayIndex < Constants::PlayerItems_Count) {
                font3x6.print(Messages::PlayerItems[playGameVars.message.arrayIndex]);
              }
              else {
                font3x6.print(Messages::RuneCombination_Purchased[playGameVars.message.arrayIndex - Constants::PlayerItems_Count]);
                font3x6.print(Messages::Rune);
              }

              font3x6.print(Messages::From_You);
              break;

            default: break;

          }

          break;

        case ViewState::InDungeon_EnemyDead:

          if (playGameVars.gameOver) {

            drawMessageBox(2, 124);
            font3x6.print(Messages::You_Win);

          }
          else {

            if (playGameVars.message.victoryGP > 0 && playGameVars.message.victorySP == 0) {
              drawMessageBox(1, 110);
              font3x6.print(Messages::You_Scored);
              font3x6.printNumber(playGameVars.message.victoryGP);
              font3x6.print(Messages::Gold_Coins);
            }
            else if (playGameVars.message.victorySP > 0) {
              drawMessageBox(1, 110);
              font3x6.print(Messages::You_Scored);
              font3x6.printNumber(playGameVars.message.victorySP);
              font3x6.print(Messages::Skill_Points);
            }

          }
          break;

        case ViewState::InDungeon_PlayerDead:
            drawMessageBox(2, 112);
            font3x6.print(Messages::You_Lost);
            break;

        default: break;

      }

    }

    playGameVars.message.renderRequired = false;

  }

  playGame_RenderHUD();

}


// ----------------------------------------------------------------------------
//  The HUD: Health, Skill, Defence and Gold along the bottom (the icons are
//  art/HUD.png). Health flashes red when it is low, as the gauge did.
//
void playGame_RenderHUD() {

  Images::draw(Images::HUD, 0, Screen::HudY);

  Player &player = playGameVars.player;
  bool low = player.getHP() < Constants::HP_FlashThreshold;

  font3x6.setTextColor(low && platform.getFrameCountHalf(32) ? Colour::Red : Colour::White);
  font3x6.setCursor(Screen::HudHealthX, Screen::HudTextY);
  font3x6.printNumber(player.getHP());

  font3x6.setTextColor(Colour::White);
  font3x6.setCursor(Screen::HudSkillX, Screen::HudTextY);
  font3x6.printNumber(player.getSP());
  font3x6.setCursor(Screen::HudDefenceX, Screen::HudTextY);
  font3x6.printNumber(player.getDEFOverall());
  font3x6.setCursor(Screen::HudGoldX, Screen::HudTextY);
  font3x6.printNumber(player.getGP());

}


void playGame_RenderTrees(int16_t xPos) {

  for (uint8_t index = 0; index < Constants::Tree_Count; ++index) {

    Images::draw(Images::Tree, Constants::Tree_Offsets[index] + xPos - 6, SY + 18, Constants::Tree_Mirrored[index]);

  }

}

void playGame_RenderCastleInterior() {

  bool astarok = (playGameVars.enemy.getEnemyType() == EnemyType::Astarok);
  uint8_t maxX = (astarok ? 127 : 95);

  for (int16_t x = -2; x < maxX; x = x + 16) {
    Images::draw(Images::Castle_Floor, x, SY + 50);
  }

  if (!astarok) Images::draw(Images::Castle_Stairs, 112, SY + 54);


  // The chains hang from the top of the screen now, not the scene's.

  for (int16_t y = SY - 5; y > -16; y = y - 16) {
    Images::draw(Images::Chain, 119, y);
  }

  for (int16_t y = SY; y > -16; y = y - 16) {
    Images::draw(Images::Chain, 124, y);
  }

  {
    LevelData levelData;
    static const uint8_t xPos[] = { 10, 50, 74, 104, 40, 30, 13 };
    static const uint8_t yPos[] = { 30, 30, 19, 29, 44, 46, 39 };
    static const uint8_t * const decorations[] = { Images::Castle_DarkBrick, Images::Castle_DarkBrick, Images::Castle_DarkBrick, Images::Castle_DarkBrick, Images::Chest, Images::Skull, Images::Pumpkin };

    memcpy(&levelData, &Levels[(playGameVars.world.dungeon - 1) * Constants::LevelData_RecordSize], Constants::LevelData_RecordSize);

    for (uint8_t x = 0; x < 7; x++) {

      if (levelData.decorations & (1 << x)) {
        Images::draw(decorations[x], xPos[x], SY + yPos[x]);
      }

    }

  }

}

void playGame_CommonShopItems(const uint8_t *shopKeeper, bool itemShop) {

  Images::draw(Images::ShopKeeper_Common, 77, shopY(2, 1));
  Images::draw(shopKeeper, 95, shopY(8, 1));
  Images::draw(Images::ShopKeeper_Panel, 81, shopY(33, 2));
  Images::draw(Images::Gauge, 81, shopY(51, 3));
  Images::draw(Images::RuneShop_Frame, 5, shopY(30, 2));

  if (!playGameVars.inventory.show) {
    Images::draw(Images::Arrow_Up, 33, shopY(playGameVars.highlight_UpArrow > 0 ? 0 : 1, 0));
    Images::draw(Images::Arrow_Down, 33, shopY(playGameVars.highlight_DownArrow > 0 ? 60 : 59, 4));
  }

  font3x6.setTextColor(Colour::Black);
  font3x6.setCursor(86, shopY(53, 3));

  if (itemShop) {
    font3x6.print(Messages::GP);
  }
  else {
    font3x6.print(Messages::SP);
  }

  font3x6.setTextColor(Colour::White);

}

void playGame_CommonPrice(const uint8_t *uom, uint8_t val) {

  Images::draw(Images::Shop_Numbers[val], 89, shopY(35, 2));
  Images::draw(uom, 103, shopY(35, 2));

}

void playGame_YouRolledMessage(uint8_t width) {

  drawMessageBox(1, width);
  font3x6.setCursor(64 - (width / 2) + 12, 5);
  font3x6.print(Messages::You_Cast);

}

void playGame_NoneMessage() {

  font3x6.setCursor(82, 26);
  font3x6.print(Messages::None);

}


void playGame_RenderTownItems(RenderPosition renderPosition) {

  for (uint8_t x = 0; x < playGameVars.world.townItems_Size; x++) {
    playGameVars.world.townItems[x].render(playGameVars.world.buildingXPos, renderPosition, playGameVars.gameOver);
  }

}

void playGame_RenderNumber(uint8_t val) {

  font3x6.setCursor(101, shopY(53, 3));
  font3x6.setTextColor(Colour::Black);

  font3x6.printNumber(0);
  if (val < 100)  font3x6.printNumber(0);
  if (val < 10)   font3x6.printNumber(0);
  font3x6.printNumber(val);

  font3x6.setTextColor(Colour::White);

}


// y is the screen's here: the shop passes the scene's 11 down, the inventory 15.

void playGame_RenderRunes(uint8_t xPos, int16_t yPos, uint8_t runeIdx) {

  for (uint8_t x = 0; x < 5; x++) {
    uint8_t index = RuneCombinations[(runeIdx * Constants::RuneCombinations_RecordLength) + x];
    Images::draw(Images::Rune_Frame[0], xPos + (x * 13), yPos);
    Images::draw(Images::Rune_Symbols[index], xPos + (x * 13) + 3, yPos + 4);
  }

}


// y is the scene's.

void playGame_RenderRuneHand(const uint8_t x, const uint8_t y, const uint8_t spacing) {

  for (uint8_t i = 0, z = x; i < 5; i++, z = z + spacing) {

    Rune rune = playGameVars.runes.getRune(i);
    uint8_t frame = rune.getFrame();
    uint8_t value = rune.getValue();
    bool reroll = rune.getReroll();
    bool isRotating = rune.isRotating();

    Images::draw(Images::Rune_Frame[frame], z, SY + y);
    if (!reroll && !isRotating) Images::draw(Images::Rune_Symbols[value], z + 3, SY + y + 4);

  }

}

void playGame_RenderShopItemOrRune(const uint8_t *name, const uint8_t *effect) {

  Images::draw(name, 8, shopY(33, 2));
  Images::draw(effect, 7, shopY(45, 3));

}
