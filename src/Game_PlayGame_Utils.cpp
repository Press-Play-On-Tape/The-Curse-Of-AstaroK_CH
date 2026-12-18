#include "Game.h"


void playGame_ChangeViewState(const ViewState viewState) {

	if ((viewState == ViewState::InDungeon_EnemysTurn) || (viewState == ViewState::InDungeon_EnemyDead)) {
	
    	playGameVars.counter = (viewState == ViewState::InDungeon_EnemyDead) ? 0 : Constants::DialogueDelay_Enemy_Roll;
		playGameVars.numberOfRecasts = 3;

		if (viewState == ViewState::InDungeon_EnemyDead && playGameVars.enemy.getEnemyType() == EnemyType::Astarok) {
			playGameVars.gameOver = true;
		}
	
  	}
	else {
		
    	playGame_ChangeViewState_Common();
    
		switch (viewState) {
        
			case ViewState::InTown:
				#ifdef TEST_DUNGEON
				playGameVars.world.dungeon = TEST_DUNGEON;
				#else
				playGameVars.world.dungeon = 1;
				#endif
				fadeInEffect.reset(2);
				Sound::playMain();
				break;

			case ViewState::InDungeon_Entry:
				Sound::stop();
				fadeInEffect.reset(2);
				break;

			case ViewState::InShopItems:
			case ViewState::InShopRunes:
				fadeInEffect.reset(4);
				break;

			case ViewState::InDungeon_PlayerDead:
				playGameVars.counter = Constants::Player_Dead_Init;
				break;

			default: break;
		
		}
    
  	}

	playGameVars.viewState = viewState;

}

void playGame_ChangeViewState_Common() {

	playGameVars.reroll = 0;
	playGameVars.counter = 0;
	playGameVars.runes.setReroll(true);

}

void playGame_SaveMessage_MultiPart(uint8_t arrayIndex, const uint8_t lines, const uint8_t linesOverall) {

	playGameVars.counter = Constants::DialogeDelay_MultiPart;

	playGameVars.message.arrayIndex = arrayIndex;
	playGameVars.message.lines = lines;
	playGameVars.message.topLine = 0;
	playGameVars.message.linesOverall= linesOverall;
	playGameVars.message.width= 130;
	playGameVars.message.renderRequired = true;
//	playGame_SaveMessage_MultiPart(arrayIndex, lines, linesOverall, Constants::DialogeDelay_MultiPart);

}

// A talk dialogue shows all its lines, up to Screen::DialogueLines (the
// Arduboy showed two and scrolled).

uint8_t playGame_DialogueLinesShown() {

	uint8_t lines = playGameVars.message.linesOverall;
	return lines < Screen::DialogueLines ? lines : Screen::DialogueLines;

}

void playGame_SaveMessage_MultiPart(uint8_t arrayIndex, const uint8_t delay) {

	playGameVars.counter = delay;
	playGameVars.message.arrayIndex = arrayIndex;
	playGameVars.message.renderRequired = true;

}

void playGame_SaveMessage(const uint8_t message, const uint8_t lines, const uint8_t width, const uint8_t delay) {

	playGame_SaveMessage(message, lines, 1, width, delay);

}

void playGame_SaveMessage(const uint8_t message, const uint8_t lines, const uint8_t width) {

	playGame_SaveMessage(message, lines, 1, width, 0);

}

void playGame_SaveMessage(const uint8_t message, const uint8_t lines, const uint8_t linesOverall, const uint8_t width, const uint8_t delay) {

	playGameVars.counter = delay;

	playGameVars.message.message = message;
	playGameVars.message.lines = lines;
	playGameVars.message.topLine = 0;
	playGameVars.message.linesOverall= linesOverall;
	playGameVars.message.width= width;
	playGameVars.message.renderRequired = true;

}


void playGame_UpdateInventory(uint8_t justPressed) {

	switch (playGameVars.inventory.mode) {

		case InventoryMode::Inventory:
			{
				uint8_t itemCount = playGameVars.player.getDistinctItemCount();

				// Every item fits in the panel now (Screen::InventoryHeight), so
				// the list never scrolls: topIndex stays 0.

				if (justPressed & UP_BUTTON) {
					if (playGameVars.inventory.cursorIndex > 0) {
						playGameVars.inventory.cursorIndex--;
					}
				}

				if (justPressed & DOWN_BUTTON) {
					if (playGameVars.inventory.cursorIndex + 1 < itemCount) {
						playGameVars.inventory.cursorIndex++;
					}
				}

				if (justPressed & A_BUTTON) {

					uint8_t itemSelected = playGameVars.player.getPlayerItemIndex_FromInvIndex(playGameVars.inventory.topIndex + playGameVars.inventory.cursorIndex);

					switch (itemSelected) {

						case 0 ... static_cast<uint8_t>(HelmetType::Count) - 1:
							playGameVars.player.setHelmetType(static_cast<HelmetType>(itemSelected));
							break;

						case static_cast<uint8_t>(HelmetType::Count) ... Constants::PlayerItems_Count - 1:
							{
								uint8_t index = itemSelected - static_cast<uint8_t>(HelmetType::Count);

								switch (static_cast<PotionType>(index)) {

									case PotionType::Fire:
										// playGameVars.matchedRuneCombination.prevDmg1_Fire = playGameVars.matchedRuneCombination.prevDmg1_Fire + 10;
										playGameVars.matchedRuneCombination.prevDmg2_Fire = playGameVars.matchedRuneCombination.prevDmg2_Fire + 10;
										break;

									case PotionType::Health:
										playGameVars.player.incHP(20);
										break;

									case PotionType::Speed:
										playGameVars.numberOfRecasts++;
										break;

									default: break;

								}

								playGameVars.player.decPotionType(static_cast<PotionType>(index));
								if (playGameVars.player.getPotionTypeCount(static_cast<PotionType>(index)) == 0 && playGameVars.inventory.cursorIndex > 0) { playGameVars.inventory.cursorIndex--; }

							}
							break;
							
					}

				}

			}

			break;

		case InventoryMode::Runes:

			// With no runes bought runeIdx is RuneNoValue (255): there is nothing to
			// move between, and the loops below would never end (the original's hang).
			if (playGameVars.inventory.runeIdx == Constants::RuneNoValue) break;

			if (justPressed & UP_BUTTON) {
				for (uint8_t x = playGameVars.inventory.runeIdx + Constants::RuneCombinations_Count - 1; x > playGameVars.inventory.runeIdx; x--) {
					uint8_t y = x % Constants::RuneCombinations_Count;
					if (playGameVars.player.getRuneCombination(y) > 0) {
						playGameVars.inventory.runeIdx = y;
						break;
					}
				}

			}

			if (justPressed & DOWN_BUTTON) {
				for (uint8_t x = playGameVars.inventory.runeIdx + 1; x < playGameVars.inventory.runeIdx + Constants::RuneCombinations_Count; x++) {
					uint8_t y = x % Constants::RuneCombinations_Count;
					if (playGameVars.player.getRuneCombination(y) > 0) {
						playGameVars.inventory.runeIdx = y;
						break;
					}
				}
			}
			
			break;

		default: break;

	}

	if (justPressed & LEFT_BUTTON) { 
		playGameVars.inventory.mode--;
	}

	if (justPressed & RIGHT_BUTTON) { 
		playGameVars.inventory.mode++;
	}

	if (justPressed & B_BUTTON) { 
		playGameVars.inventory.show = false; 
		playGameVars.inventory.returnVal = Constants::Inventory_NoAction;	
	}

}


// Allows a user to skip past a message as it is being shown ..

void playGame_Handle_Mulitpart_Messages(uint8_t & justPressed) {

	bool buttonsPressed = (justPressed & A_BUTTON || justPressed & B_BUTTON);

	if (buttonsPressed) {

		playGameVars.counter = 0;
		justPressed = 0;

	}

	playGameVars.message.renderRequired = !buttonsPressed;

}

void playGame_HandleMessages(uint8_t & justPressed) {

	if (justPressed > 0) {

		playGameVars.showSaveDialogue = false;
		playGameVars.counter = 0;
		playGameVars.message.renderRequired = false;
		justPressed = 0;

	}
	else {

		playGameVars.counter--;
		playGameVars.message.renderRequired = true;

	}

}


void drawMessageDialogBox(const uint8_t message, const uint8_t lines, const uint8_t width) {

	const int16_t left = 64 - (width / 2);
	const uint8_t yBottom = (lines * 9) + 11;

	drawMessageBox(left, -1, width, yBottom);

	font3x6.setCursor(left + 8, 5);
	font3x6.print(Msg::Text[message]);

}

void drawMessageBox(const uint8_t lines, const uint8_t width) {

	const uint8_t yBottom = (lines * 9) + 11;
	const int16_t left = 64 - (width / 2);

	drawMessageBox(left, -1, width, yBottom);
	font3x6.setCursor(74 - (width / 2), 5);

}

void drawMessageBox(const int16_t x, const int16_t y, const uint8_t width, const uint8_t height) {

	gfx_fillRect(x, y + 1, width, height, Colour::Black);
	gfx_rect(x + 1, y + 1, width - 2, height - 1, Colour::LightGrey);		// the sides, as the corners (Inventory_*.png)
	Images::draw(Images::Inventory_TL, x, y);
	Images::draw(Images::Inventory_TR, x + width - 8, y);
	Images::draw(Images::Inventory_BL, x, y + height - 7);
	Images::draw(Images::Inventory_BR, x + width - 8, y + height - 7);

}

uint8_t stealRandomItem() {

	uint8_t randomItem = platform.randomLFSR(0, Constants::PlayerItems_Count);
	uint8_t itemIndex = 0;

	for (uint8_t x = randomItem; x < static_cast<uint8_t>(randomItem + Constants::PlayerItems_Count); x++) {

		uint8_t y = x % Constants::PlayerItems_Count;

		if (playGameVars.player.getItemCount(y) > 0) {
			playGameVars.player.setItemCount(y, playGameVars.player.getItemCount(y) - 1);
			itemIndex = y;
			break;
		}
	
	} 

	return itemIndex;
	
}

uint8_t stealRandomRune() {

	uint8_t randomItem = platform.randomLFSR(0, Constants::RuneCombinations_Count);
	uint8_t itemIndex = 0;

	for (uint8_t x = randomItem; x < static_cast<uint8_t>(randomItem + Constants::RuneCombinations_Count); x++) {

		uint8_t y = x % Constants::RuneCombinations_Count;

		if (playGameVars.player.getRuneCombination(y) > 0) {
			playGameVars.player.setRuneCombination(y, playGameVars.player.getRuneCombination(y) - 1);
			itemIndex = y;
			break;
		}
	
	} 

	return itemIndex;

}