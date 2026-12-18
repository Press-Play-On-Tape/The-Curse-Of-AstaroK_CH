#include "Messages.h"

namespace Messages {

    const char Inventory_Title[] = " Inventory";
    const char Inventory_Quantity[] = " x ";
    const char Statistics_Title[] = "Statistics";
    const char Statistics_Health[] = "Health :\nSkill :\nDefence :\nGold :\nDungeons :";
    const char Runes_Title[] = "    Runes";
    const char Enemy_Title[] = " Enemy Sts";
    const char Enemy_Stats[] = "Name:\nHealth :\nDefence :\n";
    const char Save_Game_Option[] = "Save Game\nNew Game\n";
    const char Restore_Game_Option[] = "Restore Game";
    const char Purchased_A[] = "a ";
    const char Cast_Nothing[] = "nothing!";
    const char You_Inflicted[] = "You inflicted ";
    const char Points_Damage[] = " pts of damage.";
    const char Plus_Extra[] = "Plus an extra ";
    const char You_Regained[] = "You regained ";
    const char Health_Points[] = " health points.";
    const char Aztarok_Stole[] = "  AstaroK stole ";
    const char Hp_Points[] = " hp points.";
    const char Attacks[] = " attacks, ";
    const char Damage_Points[] = " damage pts.";
    const char Gelly_Theft[] = "The Gelatinous Cube stole a\n   ";
    const char Rune[] = " rune";
    const char From_You[] = " from you!";
    const char You_Win[] = " You killed AstaroK and freed\nthe villagers from the curse!";
    const char You_Scored[] = "You scored ";
    const char Gold_Coins[] = " gold coins.";
    const char Skill_Points[] = " skill points.";
    const char You_Lost[] = "You died! Lose half of your\n      gold and skill points!";
    const char GP[] = "GP";
    const char SP[] = "SP";
    const char You_Cast[] = "You cast ";
    const char None[] = "None !";
    const char Astarok_Name[] = "ASTAROK";

    const char * const Dialogue[17] = {
        "Welcome traveller to the town",
        "of Griford. The evil AstaroK",
        "has turned us all into pumpkin",
        "people. Please help us defeat",
        "this crazy wizard!",
        "Be sure to equip yourself",
        "properly. You can press \"$% to",
        "access your inventory and to",
        "view information about you or",
        "your enemies.",
        "In combat, cast runes to score",
        "'poker' hands. Pressing \"#% will",
        "cast the runes - jump and",
        "touch runes to select them",
        "for recasting. Normally you",
        "can cast 3 times, but some",
        "items might give you extra.",
    };

    const char * const PlayerItems[6] = {
        "Crystal Helmet", "High Helmet", "Round Helmet", "Fire Potion", "Health Potion", "Speed Potion",
    };

    const char * const RuneCombination_Purchased[4] = {
        "Fire Blaze", "Healing Wind", "Rising Star", "Venom Mist",
    };

    const char * const Rune_Effect[4] = {
        "5 Fire DMG", "Heal 20 HP", "35 Damage", "2 P. DMG",
    };

    const char * const RuneCombination_Standard[5] = {
        "a Five of a Kind!", "a Four of a Kind!", "a Three of a Kind!", "Two Pairs!", "a Full House!",
    };

}

namespace Msg {

    const char * const Text[Count] = {
        "",
        "You picked up some HP!",
        "    Thank you for saving\n      us from the Curse!",
        " Overwrite existing game?\n          \"#% Yes    \"$% No",
        "  Start a new game?\n     \"#% Yes    \"$% No",
        "  Game state restored!",
        "    You already have\n one of those helmets!",
        "  You already have as\nmany of these potions\n  as you can carry !",
        "   Buy this item?\n   \"#% Yes    \"$% No",
        "You do not have\n   enough gold!",
        "   You are carrying\n one of those runes!",
        "  Buy this rune?\n  \"#% Yes    \"$% No",
        " You do not have\n    enough SP!",
        "        A monster attacks you!",
        "Throw the runes again!",
        "  Game state saved!",
        "   Here lies Vampirics.\n  Born 1843 - Dec 1882",
        " Rest In Peace Filmote.\n  Born 1841 - Dec 1889",
        "   Press Play On Tape\n     Developed 2019",
    };

}
