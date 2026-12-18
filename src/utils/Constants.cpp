#include "Constants.h"

const uint8_t Levels[] = {
  // EnemyType,                                     DEF,  HP,   MinAttack, MaxAttack, MinSP,  MaxSP,  MinGP, MaxGP, Items
  static_cast<uint8_t>(EnemyType::Skeleton),        0,    25,   0,         11,        2,      4,      3,     9,     static_cast<uint8_t>(DungeonDecorations::Pumpkin) | static_cast<uint8_t>(DungeonDecorations::BricksRHS1) | static_cast<uint8_t>(DungeonDecorations::BricksRHS2) | static_cast<uint8_t>(DungeonDecorations::Skull),
  static_cast<uint8_t>(EnemyType::SmallWerewolf),   0,    35,   0,         14,        2,      5,      5,     11,    static_cast<uint8_t>(DungeonDecorations::BricksLHS) | static_cast<uint8_t>(DungeonDecorations::BricksMID),
  static_cast<uint8_t>(EnemyType::Skeleton),        4,    30,   0,         11,        3,      5,      5,     11,    static_cast<uint8_t>(DungeonDecorations::BricksLHS),
  static_cast<uint8_t>(EnemyType::SmallWerewolf),   2,    40,   0,         14,        3,      5,      7,     16,    static_cast<uint8_t>(DungeonDecorations::BricksMID) | static_cast<uint8_t>(DungeonDecorations::Skull),
  static_cast<uint8_t>(EnemyType::GelatinousCube),  8,    50,   4,         18,        6,      8,      7,     16,    static_cast<uint8_t>(DungeonDecorations::Chest),
  static_cast<uint8_t>(EnemyType::Skeleton),        4,    30,   4,         11,        2,      4,      5,     11,    static_cast<uint8_t>(DungeonDecorations::Pumpkin) | static_cast<uint8_t>(DungeonDecorations::BricksRHS1) | static_cast<uint8_t>(DungeonDecorations::BricksRHS2),
  static_cast<uint8_t>(EnemyType::SmallWerewolf),   2,    40,   4,         14,        2,      5,      5,     11,    static_cast<uint8_t>(DungeonDecorations::Pumpkin) | static_cast<uint8_t>(DungeonDecorations::Skull),
  static_cast<uint8_t>(EnemyType::Skeleton),        0,    30,   4,         11,        2,      5,      5,     8,     static_cast<uint8_t>(DungeonDecorations::BricksLHS),
  static_cast<uint8_t>(EnemyType::SmallWerewolf),   2,    40,   4,         14,        3,      5,      7,     16,    static_cast<uint8_t>(DungeonDecorations::Pumpkin) | static_cast<uint8_t>(DungeonDecorations::BricksRHS1) | static_cast<uint8_t>(DungeonDecorations::BricksRHS2),
  static_cast<uint8_t>(EnemyType::LargeWerewolf),   10,   60,   8,         23,        5,      8,      7,     16,    static_cast<uint8_t>(DungeonDecorations::Pumpkin),
  static_cast<uint8_t>(EnemyType::Skeleton),        0,    35,   8,         11,        2,      5,      5,     8,     static_cast<uint8_t>(DungeonDecorations::BricksMID) | static_cast<uint8_t>(DungeonDecorations::Skull),
  static_cast<uint8_t>(EnemyType::SmallWerewolf),   2,    45,   8,         14,        2,      5,      5,     11,    static_cast<uint8_t>(DungeonDecorations::Pumpkin) | static_cast<uint8_t>(DungeonDecorations::BricksRHS1) | static_cast<uint8_t>(DungeonDecorations::BricksRHS2),
  static_cast<uint8_t>(EnemyType::Skeleton),        4,    35,   8,         11,        3,      6,      5,     11,    static_cast<uint8_t>(DungeonDecorations::Pumpkin),
  static_cast<uint8_t>(EnemyType::SmallWerewolf),   4,    40,   8,         14,        3,      6,      7,     16,    static_cast<uint8_t>(DungeonDecorations::BricksLHS) | static_cast<uint8_t>(DungeonDecorations::BricksMID) | static_cast<uint8_t>(DungeonDecorations::BricksRHS1) | static_cast<uint8_t>(DungeonDecorations::BricksRHS2),
  static_cast<uint8_t>(EnemyType::Astarok),         12,   80,   12,        26,        0,      0,      0,     0,     static_cast<uint8_t>(DungeonDecorations::BricksMID) | static_cast<uint8_t>(DungeonDecorations::Skull),
};

const uint8_t RuneCombinations[] = {
                                        // 1,2,3,4,5, SP (cost), DMG1, DMG2, DMG3, HP
  1, 1, 7, 4, 4, 30, 20, 5, 5, 0,       // Fire Blaze
  2, 2, 4, 4, 4, 25, 25, 0, 0, 20,      // Healing Wind
  1, 1, 5, 3, 3, 35, 35, 0, 0, 0,       // Rising Star
  6, 6, 6, 6, 6, 30, 20, 2, 2, 0,       // Venom Mist
};

const uint8_t multiPart_ArrayIndex[3] = { 0, 5, 10 };
const uint8_t multiPart_LinesOverall[3] = { 5, 5, 7 };

const uint8_t Player_Items[] = {  // Type, Index, Def, GP
  static_cast<uint8_t>(PlayerItemType::Helmet), static_cast<uint8_t>(HelmetType::Crystal), 10, 65,
  static_cast<uint8_t>(PlayerItemType::Helmet), static_cast<uint8_t>(HelmetType::High), 5, 40,
  static_cast<uint8_t>(PlayerItemType::Helmet), static_cast<uint8_t>(HelmetType::Round), 5, 35,
  static_cast<uint8_t>(PlayerItemType::Potion), static_cast<uint8_t>(PotionType::Fire), 2, 20,
  static_cast<uint8_t>(PlayerItemType::Potion), static_cast<uint8_t>(PotionType::Health), 1, 15,
  static_cast<uint8_t>(PlayerItemType::Potion), static_cast<uint8_t>(PotionType::Speed), 1, 20,
  static_cast<uint8_t>(PlayerItemType::Exit), 0, 1, 30,
};

const uint8_t RuneCombination_Purchased_Captions_Length[] = { 102, 110, 106, 102 };
const uint8_t RuneCombination_Standard_Captions_Length[] = { 112, 112, 118, 92, 101 };

                                   // 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3
const char RandomNames[] = "TARATOMAMOMENOVASOSIKAKIMUNUTUSURESETEPEPOPIPA";
