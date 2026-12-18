#include "Game.h"

static constexpr World world {
	30,  /* cloudsXPos */
	120, /* buildingXPos */
	60,  /* foregroundXPos */
	1,  /* dungeon */
	{
		48, 159,
	},
	{
		TownItem(ItemType::HP, -140, RenderPosition::FrontOfBuildings),
		TownItem(ItemType::NPC, Constants::NPC_Locations[0], RenderPosition::FrontOfBuildings),
		TownItem(ItemType::NPC, Constants::NPC_Locations[1], RenderPosition::FrontOfBuildings),
		TownItem(ItemType::NPC, Constants::NPC_Locations[2], RenderPosition::FrontOfBuildings),
		TownItem(ItemType::Pumpkin, -155),
		TownItem(ItemType::Castle_01, 293),
		TownItem(ItemType::Castle_02, 293, RenderPosition::FrontOfPlayer),
		TownItem(ItemType::Crates, -256, RenderPosition::FrontOfBuildings),
		TownItem(ItemType::Tombstone, Constants::Tombstone_Locations[0], RenderPosition::FrontOfBuildings),
		TownItem(ItemType::Tombstone, Constants::Tombstone_Locations[1], RenderPosition::FrontOfBuildings),
		TownItem(ItemType::Tombstone, Constants::Tombstone_Locations[2], RenderPosition::FrontOfBuildings),
		TownItem(ItemType::SavingPost, Constants::SavingPost_Location, RenderPosition::FrontOfBuildings),
	}
};


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void playGame_Activate() {

	playGame_ChangeViewState(ViewState::InTown);
	playGame_ResetGame();

	playGameVars.inventory.runeIdx = Constants::RuneNoValue;
	playGameVars.world.townItems[Constants::HP_Index].setEnabled(false);
	playGameVars.player.reset();

	playGameVars.player.setX(Constants::Player_CentrePos);

}


// ----------------------------------------------------------------------------
// Reset the game in the event that the player dies ..
//
void playGame_ResetGame() {

	playGameVars.world = world;
	#ifdef TEST_DUNGEON
	playGameVars.world.dungeon = TEST_DUNGEON;
	#endif
	memset(&playGameVars, 0, 12);
	playGameVars.numberOfRecasts = 3;

}
