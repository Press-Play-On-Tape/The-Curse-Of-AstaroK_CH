#pragma once

// ----------------------------------------------------------------------------
//  The Curse of AstaroK on CHGame: the game's state and its functions, as
//  the original's .ino files had them (Curse.ino, Curse_*State*.ino), now
//  src/Game_*.cpp. Their names are the original's.
//

#include <CHGame.h>
#include <string.h>

#include "entities/Entities.h"
#include "images/Images.h"
#include "sounds/Sounds.h"
#include "utils/Constants.h"
#include "utils/Enums.h"
#include "utils/FadeEffects.h"
#include "utils/Font3x6.h"
#include "utils/GameSave.h"
#include "utils/Messages.h"
#include "utils/Palettes.h"
#include "utils/Platform.h"
#include "utils/Structs.h"

extern GameStateType gameState;
extern SplashScreenStateVars splashScreenVars;
extern TitleScreenStateVars titleScreenVars;
extern PlayGameStateVars playGameVars;
extern FadeInEffect fadeInEffect;
extern Font3x6 font3x6;
extern int8_t mrBlinky;

// The whole game, a frame: update and draw the state (Curse.ino's loop()).
void game_Loop();

// Curse_SplashScreenState.ino
void splashScreen_Activate();
void splashScreen_Update();
void splashScreen_Render();

// Curse_TitleScreenState.ino
void titleScreen_Activate();
void titleScreen_Update();
void titleScreen_Render();
uint8_t titleScreen_ToggleSoundSettings();

// Curse_PlayGameState_Activate.ino
void playGame_Activate();
void playGame_ResetGame();

// Curse_PlayGameState_Update.ino
void playGame_Update();
void playGame_handleLeftRightMovement(uint8_t justPressed, uint8_t pressed, int8_t leftLimit, uint8_t rightLimit);
void playGame_setPlayerYPos();
void playGame_InitEnenmy(uint8_t dungeon);
void playGame_SaveGame();
bool playGame_CloseTo(int16_t v);
bool playGame_ProcessAorUpButton();

// Curse_PlayGameState_Render.ino
void playGame_Render();
void playGame_RenderTrees(int16_t xPos);
void playGame_RenderCastleInterior();
void playGame_CommonShopItems(const uint8_t *shopKeeper, bool itemShop);
void playGame_CommonPrice(const uint8_t *uom, uint8_t val);
void playGame_YouRolledMessage(uint8_t width);
void playGame_NoneMessage();
void playGame_RenderTownItems(RenderPosition renderPosition);
void playGame_RenderNumber(uint8_t val);
void playGame_RenderRunes(uint8_t xPos, int16_t yPos, uint8_t runeIdx);
void playGame_RenderRuneHand(const uint8_t x, const uint8_t y, const uint8_t spacing);
void playGame_RenderShopItemOrRune(const uint8_t *name, const uint8_t *effect);
void playGame_RenderHUD();

// Curse_PlayGameState_Utils.ino
void playGame_ChangeViewState(const ViewState viewState);
void playGame_ChangeViewState_Common();
void playGame_SaveMessage_MultiPart(uint8_t arrayIndex, const uint8_t lines, const uint8_t linesOverall);
void playGame_SaveMessage_MultiPart(uint8_t arrayIndex, const uint8_t delay);
void playGame_SaveMessage(const uint8_t message, const uint8_t lines, const uint8_t width, const uint8_t delay);
void playGame_SaveMessage(const uint8_t message, const uint8_t lines, const uint8_t width);
void playGame_SaveMessage(const uint8_t message, const uint8_t lines, const uint8_t linesOverall, const uint8_t width, const uint8_t delay);
uint8_t playGame_DialogueLinesShown();
void playGame_UpdateInventory(uint8_t justPressed);
void playGame_Handle_Mulitpart_Messages(uint8_t &justPressed);
void playGame_HandleMessages(uint8_t &justPressed);
void drawMessageDialogBox(const uint8_t message, const uint8_t lines, const uint8_t width);
void drawMessageBox(const uint8_t lines, const uint8_t width);
void drawMessageBox(const int16_t x, const int16_t y, const uint8_t width, const uint8_t height);
uint8_t stealRandomItem();
uint8_t stealRandomRune();
