#pragma once

#include <stdint.h>
#include "Enums.h"


// ----------------------------------------------------------------------------
//  Testing flags: comment them all out for a release.
//
//  TEST_GOLD      the player starts (and restores a saved game) with this
//                 much gold; 255 is the most the game holds (a uint8_t).
//
//  TEST_DUNGEON   the castle starts at this dungeon (1 .. 15) instead of 1,
//                 and the player is sent back there on leaving the castle.
//                 The enemies, from Levels[] in Constants.cpp:
//                    1  Skeleton            9  Small Werewolf
//                    2  Small Werewolf     10  Large Werewolf
//                    3  Skeleton           11  Skeleton
//                    4  Small Werewolf     12  Small Werewolf
//                    5  Gelatinous Cube    13  Skeleton
//                    6  Skeleton           14  Small Werewolf
//                    7  Small Werewolf     15  AstaroK, then the end
//                    8  Skeleton
//
//  TEST_ENEMY     every dungeon's enemy is this one (Skeleton, SmallWerewolf,
//                 GelatinousCube, LargeWerewolf or Astarok); the dungeon's
//                 own decorations, DEF and HP are kept. Dungeon 15 keeps
//                 AstaroK, so the game still ends there.
//
//  TEST_ENEMY_HP  every enemy starts with this much HP: 1 dies to any hit.
//
//  To see the end of the game: TEST_DUNGEON 15 and TEST_ENEMY_HP 1, then
//  walk right from the town and beat AstaroK.
//
// #define TEST_GOLD 255
// #define TEST_DUNGEON 10
// #define TEST_ENEMY EnemyType::GelatinousCube
// #define TEST_ENEMY_HP 1


// ----------------------------------------------------------------------------
//  The screen.
//
//  The Arduboy's 128 x 64 picture is drawn whole, unscaled, at the bottom of
//  CHGame's 128 x 128 screen, just above the HUD (Health, Skill, Defence and
//  Gold). Above it: the town's sky, or the castle's and the shops' walls,
//  where the dialogues now sit, clear of the scene.
//
namespace Screen {

    constexpr int16_t Width = 128;
    constexpr int16_t Height = 128;

    constexpr int16_t HudHeight = 13;
    constexpr int16_t HudY = Height - HudHeight;            // 115
    constexpr int16_t SceneHeight = 64;                     // the Arduboy's screen
    constexpr int16_t SceneGap = 1;                         // a black row between the ground and the HUD
    constexpr int16_t SceneY = HudY - SceneHeight - SceneGap;   // 50: the scene's y = 0

    constexpr int16_t CastleWallY = -14;                    // the dungeon's bricks, two 7 pixel rows up
    constexpr int16_t CloudsY = 18;                         // the clouds (the original's y = 0)
    constexpr int16_t TitleY = 32;                          // the title screen, in the middle

    // The HUD's numbers, after the icons in art/HUD.png. Each quarter of the
    // HUD holds a 7 x 7 icon (at x 6, y 4), a 2 pixel gap and up to three
    // digits (11 pixels): 20 pixels, centred in its 32, and in the 11 rows
    // under the HUD's 2 row rule.
    constexpr int16_t HudHealthX = 15;
    constexpr int16_t HudSkillX = HudHealthX + 32;
    constexpr int16_t HudDefenceX = HudHealthX + 64;
    constexpr int16_t HudGoldX = HudHealthX + 96;
    constexpr int16_t HudTextY = HudY + 3;                  // the numbers only; the icons are in HUD.png

    // A talk dialogue shows up to this many lines at once (the Arduboy's two).
    constexpr uint8_t DialogueLines = 7;

    // The inventory panel: tall enough for every item, so it never scrolls.
    constexpr int16_t InventoryHeight = 80;

}


// ----------------------------------------------------------------------------
//  The game's tables (Constants.cpp).
//
//  Levels: EnemyType, DEF, HP, MinAttack, MaxAttack, MinSP, MaxSP, MinGP,
//  MaxGP, decorations; one record a dungeon.
//
//  RuneCombinations: the five runes, SP (cost), DMG1, DMG2, DMG3, HP.
//
extern const uint8_t Levels[];
extern const uint8_t RuneCombinations[];
extern const uint8_t multiPart_ArrayIndex[3];
extern const uint8_t multiPart_LinesOverall[3];
extern const uint8_t Player_Items[];                       // Type, Index, Def, GP
extern const uint8_t RuneCombination_Purchased_Captions_Length[];
extern const uint8_t RuneCombination_Standard_Captions_Length[];
extern const char RandomNames[];

constexpr uint8_t RandomNames_Count = 23;

namespace Constants {

  constexpr uint8_t LevelData_RecordSize = 10;
  constexpr uint8_t RuneNoValue = 255;
  constexpr uint8_t RuneCombinations_Count = 4;

  constexpr uint8_t Player_Width = 13;
  constexpr uint8_t Player_Stairs = 108;
  constexpr uint8_t Player_CentrePos = 60;
  constexpr uint8_t Player_Ground_Level = 37;
  constexpr uint8_t PlayerItems_Count = static_cast<uint8_t>(HelmetType::Count) + static_cast<uint8_t>(PotionType::Count); // How many Helmets and potions are there?
  constexpr uint8_t PlayerPotions_InvMax = 5; // How many potions can we carry?

  constexpr int16_t Town_RightPos = -175;
  constexpr uint8_t HP_Index = 0;


  // Rune combination record structure and scores ..

  constexpr int8_t RuneCombinations_RecordLength = 10;
  constexpr int8_t RuneCombinations_Price = 5;
  constexpr int8_t RuneCombinations_DMG_1 = 6;
  constexpr int8_t RuneCombinations_DMG_2 = 7;
  constexpr int8_t RuneCombinations_DMG_3 = 8;
  constexpr int8_t RuneCombinations_HP = 9;

  constexpr uint8_t RuneCombination_FiveOfAKind_Score = 45;
  constexpr uint8_t RuneCombination_FourOfAKind_Score = 30;
  constexpr uint8_t RuneCombination_FullHouse_Score = 25;
  constexpr uint8_t RuneCombination_ThreeOfAKind_Score = 20;
  constexpr uint8_t RuneCombination_TwoPair_Score = 10;

  constexpr uint8_t DialogueDelay = 100;
  constexpr uint8_t DialogueDelay_Fight_Roll = DialogueDelay + 1;
  constexpr uint8_t DialogueDelay_Fight_Damage_ThisRoll = DialogueDelay_Fight_Roll + 1;
  constexpr uint8_t DialogueDelay_Fight_Damage_PrevRoll = DialogueDelay_Fight_Damage_ThisRoll + 1;
  constexpr uint8_t DialogueDelay_Fight_Damage_Apply = DialogueDelay_Fight_Damage_PrevRoll + 1;
  constexpr uint8_t DialogueDelay_Fight_Health = DialogueDelay_Fight_Damage_Apply + 1;
  constexpr uint8_t DialogueDelay_Enemy_HP_Steal = DialogueDelay_Fight_Health + 1;
  constexpr uint8_t DialogueDelay_Enemy_Roll = DialogueDelay_Enemy_HP_Steal + 1;
  constexpr uint8_t DialogueDelay_Enemy_Damage = DialogueDelay_Enemy_Roll + 1;
  constexpr uint8_t DialogueDelay_Enemy_Damage_Apply = DialogueDelay_Enemy_Damage + 1;
  constexpr uint8_t DialogueDelay_Enemy_Item_Steal = DialogueDelay_Enemy_Damage_Apply + 1;
  constexpr uint8_t DialogueDelay_End_Of_Roll_Start = DialogueDelay_Enemy_Item_Steal + 1;
  constexpr uint8_t DialogueDelay_End_Of_Roll_End = DialogueDelay_End_Of_Roll_Start + 60;
  constexpr uint8_t Player_Dead_Init = 1;
  constexpr uint8_t Player_Dead_End = 2;

  constexpr uint8_t DialogeDelay_MultiPart = 200;

  constexpr uint8_t Castle_GoldPosition = 93;
  constexpr uint8_t Castle_EntryLimit = 5;
  constexpr int8_t Castle_LeftLimit = -12;
  constexpr uint8_t Castle_RightLimit = 113;
  constexpr uint8_t Castle_RightLimit_Monster = 49;
  constexpr uint8_t Castle_RightLimit_Steps = 109;

  constexpr uint8_t HP_FlashThreshold = 8;   // At what point does the HP gauge start flashing?
  constexpr uint8_t Inventory_NoAction = 255;
  constexpr uint8_t Tree_Count = 5;

  constexpr int16_t Tombstone_Locations[3] = { -190, -203, -216 };
  constexpr int16_t NPC_Locations[3] = { -80, -8, 240 };
  constexpr int16_t SavingPost_Location = -110;

  // The trees in the town: where, and whether mirrored (the original's Data::Trees).
  constexpr int16_t Tree_Offsets[Tree_Count] = { -175, -135, -40, 94, 210 };
  constexpr uint8_t Tree_Mirrored[Tree_Count] = { 0, 1, 0, 0, 0 };

}
