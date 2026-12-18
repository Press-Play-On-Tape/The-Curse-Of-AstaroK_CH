// The Curse of AstaroK, for CHGame.
//
// Walk the cursed town of Griford, buy helmets, potions and runes, then
// fight your way through AstaroK's castle by casting runes for 'poker'
// hands. The original is Press Play On Tape's Arduboy game (its files are
// kept in original/).
//
// The Arduboy's 128 x 64 picture is drawn whole at the bottom of the
// 128 x 128 screen, above a HUD (Health, Skill, Defence and Gold); the town
// has a tall dithered sky above it, and the dialogues sit up there, clear of
// the scene, showing every line at once.
//
// The art is in art/*.png, at the size it is drawn: edit those, then run
// python3 scripts/make_art.py to rebuild src/images/Sprites.*.

// Arduino finds libraries from the sketch's own includes, so both are named here.
#include <CHGame.h>
#include <CHGfx.h>

#include "src/Game.h"

void setup() {

  chgame.boot();
  dbg::begin("ASTK 1.0");
  gfx_begin(GFX_DIV2, GFX_12BPP);
  pal::init(Palettes::Splash);          // the splash's own colours; the game's come in after it
  pal::setCycling(false);               // 14 and 15 are the game's colours, not FX_A/FX_B
  chgame.setFrameRate(40);              // the original's rate: its timings count frames

  gameSave.load();
  Sound::begin(gameSave.soundOn());

}

void loop() {

  dbg::poll();
  if (!chgame.nextFrame()) return;
  chgame.pollButtons();

  pal::tick();
  audio::update();
  gfx_wait();                           // the last frame has gone: draw this one
  gameSave.flush();                     // a changed save is written here, clear of the flush
  pal::commit();

  game_Loop();                          // each state updates and draws the whole frame

  gfx_flushAsync();

}
