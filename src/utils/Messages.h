#pragma once

#include <stdint.h>

// ----------------------------------------------------------------------------
//  The game's words. The original packed them into one table
//  (messages-constants.h); here they are plain strings.
//
//  In the 3x6 font, " # $ % are the button pictures: "#% is (A) and "$% (B).
//
namespace Messages {

    extern const char Inventory_Title[];
    extern const char Inventory_Quantity[];
    extern const char Statistics_Title[];
    extern const char Statistics_Health[];
    extern const char Runes_Title[];
    extern const char Enemy_Title[];
    extern const char Enemy_Stats[];
    extern const char Save_Game_Option[];
    extern const char Restore_Game_Option[];
    extern const char Purchased_A[];
    extern const char Cast_Nothing[];
    extern const char You_Inflicted[];
    extern const char Points_Damage[];
    extern const char Plus_Extra[];
    extern const char You_Regained[];
    extern const char Health_Points[];
    extern const char Aztarok_Stole[];
    extern const char Hp_Points[];
    extern const char Attacks[];
    extern const char Damage_Points[];
    extern const char Gelly_Theft[];
    extern const char Rune[];
    extern const char From_You[];
    extern const char You_Win[];
    extern const char You_Scored[];
    extern const char Gold_Coins[];
    extern const char Skill_Points[];
    extern const char You_Lost[];
    extern const char GP[];
    extern const char SP[];
    extern const char You_Cast[];
    extern const char None[];
    extern const char Astarok_Name[];

    extern const char * const Dialogue[17];
    extern const char * const PlayerItems[6];
    extern const char * const RuneCombination_Purchased[4];
    extern const char * const Rune_Effect[4];
    extern const char * const RuneCombination_Standard[5];

}


// The messages a dialogue box shows by number (Message::message). 0 is none.
namespace Msg {

    enum : uint8_t {
        None,
        Pickup_HP,
        Thank_You,
        Overwrite_Confirm,
        New_Game_Confirm,
        Game_Restored,
        Same_Helmet,
        Max_Potions,
        Buy_Item,
        No_GP,
        Same_Rune,
        Buy_Rune,
        No_SP,
        Monster_Attack,
        Throw_Again,
        Game_Saved,
        Tombstone_00,
        Tombstone_01,
        Tombstone_02,
        Count
    };

    extern const char * const Text[Count];

}
