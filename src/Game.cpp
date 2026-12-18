#include "Game.h"

GameStateType gameState = GameStateType::SplashScreen_Activate;

SplashScreenStateVars splashScreenVars;
TitleScreenStateVars titleScreenVars;
PlayGameStateVars playGameVars;
FadeInEffect fadeInEffect;
Font3x6 font3x6;
int8_t mrBlinky = 127;


// ----------------------------------------------------------------------------
//  A frame (Curse.ino's loop()): update the state and draw the whole screen.
//
void game_Loop() {

  switch (gameState) {

    case GameStateType::SplashScreen_Activate:
      splashScreen_Activate();
      gameState = GameStateType::SplashScreen;
      [[fallthrough]];

    case GameStateType::SplashScreen:
      splashScreen_Update();
      splashScreen_Render();
      break;

    case GameStateType::TitleScreen_Activate:
      titleScreen_Activate();
      gameState = GameStateType::TitleScreen;
      [[fallthrough]];

    case GameStateType::TitleScreen:
      titleScreen_Update();
      titleScreen_Render();
      break;

    case GameStateType::PlayGame_Activate:
      playGame_Activate();
      gameState = GameStateType::PlayGame;
      [[fallthrough]];

    case GameStateType::PlayGame:
      playGame_Update();
      playGame_Render();
      break;

    default: break;

  }

}


// ----------------------------------------------------------------------------
//  The Press Play On Tape splash, as Scopa has it (art/Splash_*.png), in its
//  own palette (Palettes::Splash, loaded in setup()). The game's palette
//  comes in when it is left. The original's 1.6 s loop: a quarter is 16
//  frames at 40 fps.
//
static constexpr uint8_t ppotFrames = 64;

void splashScreen_Activate() {

  splashScreenVars.buttonCounter = 16;    // so a press left over does not skip it

}

void splashScreen_Update() {

  if (splashScreenVars.buttonCounter > 0) {
    splashScreenVars.buttonCounter--;
    return;
  }

  if (platform.justPressedButtons() > 0) {

    pal::init(Palettes::Game);
    gameState = GameStateType::TitleScreen_Activate;

  }

}

void splashScreen_Render() {

  if (gameState != GameStateType::SplashScreen) {
    gfx_clear(Colour::Black);
    return;
  }

  constexpr int16_t CentreY = 32;

  gfx_clear(Colour::Black);
  Images::draw(Images::Splash_PPOT, 32, CentreY + 17);

  uint8_t y = 17;

  switch (platform.getFrameCount(ppotFrames)) {

    case (ppotFrames * 1 / 4) ... (ppotFrames * 2 / 4) - 1:
      y = 30;
      [[fallthrough]];

    case 0 ... (ppotFrames * 1 / 4) - 1:
      Images::draw(Images::Splash_Arrow, 91, CentreY + 25);
      break;

    case (ppotFrames * 2 / 4) ... (ppotFrames * 3 / 4) - 1:
      y = 31;
      break;

    default:
      y = 32;
      break;

  }

  // At y = 17 the dot sits on the tape's border, so it is not drawn.

  if (y != 17) gfx_pixel(52, CentreY + y, Palettes::SplashColour::White);

  if (y % 2 == 0) {
    Images::draw(Images::Splash_Spindle, 45, CentreY + 28);
  }

}


// ----------------------------------------------------------------------------
//  The title screen, in the middle of the screen. B turns the sound on and
//  off (the original's SOUND_BUTTONS). The original's DOWN held to go back
//  to the bootloader is CHGame's START held (the library's).
//
void titleScreen_Activate() {

  titleScreenVars.counter = 0;
  Sound::playTitle();

}

// ----------------------------------------------------------------------------
//  The title's embers: sparks that burst out of the logo's band and fly
//  away, speeding up, red turning orange and then gold towards the edges.
//  They aren't drawn inside the band (art/TitleScreen.png), so they never
//  show through the lettering. Positions and speeds are in 1/64ths of a pixel.
//
namespace {

  constexpr uint8_t EmberCount = 64;
  constexpr int16_t EmberX = 64;                          // the logo's centre
  constexpr int16_t EmberY = Screen::TitleY + 30;
  constexpr int16_t BandTop = Screen::TitleY + 6;         // TitleScreen's 48 rows
  constexpr int16_t BandBottom = BandTop + 48;

  struct Ember { int16_t x, y, dx, dy; bool live; };
  Ember embers[EmberCount];

  void titleScreen_UpdateEmbers() {

    uint8_t spawned = 0;

    for (Ember &e : embers) {

      if (e.live) {

        e.dx += e.dx / 24;                                // speed up as they go
        e.dy += e.dy / 24;
        e.x += e.dx;
        e.y += e.dy;

        int16_t px = e.x >> 6, py = e.y >> 6;
        if (px < 0 || px >= Screen::Width || py < 0 || py >= Screen::Height) e.live = false;

      }
      else if (spawned < 2) {                             // two new embers a frame

        // A direction from the logo's centre, steep enough to leave the band
        // by its top or bottom, then start the ember where that line crosses
        // the band's edge, already moving.

        int16_t dx = (int16_t)platform.randomLFSR(0, 97) - 48;
        int16_t dy = (int16_t)platform.randomLFSR(8, 33);
        bool up = platform.randomLFSR(0, 2);

        e.x = EmberX * 64 + (dx * (EmberY - BandTop) * 64) / dy;
        e.y = (up ? BandTop - 1 : BandBottom) << 6;
        e.dx = dx * 2;
        e.dy = up ? -dy * 2 : dy * 2;
        e.live = true;
        spawned++;

      }

    }

  }

  void titleScreen_RenderEmbers() {

    for (const Ember &e : embers) {

      if (!e.live) continue;

      int16_t px = e.x >> 6, py = e.y >> 6;
      if (py >= BandTop && py < BandBottom) continue;     // hidden behind the logo

      int16_t ax = px - EmberX, ay = py - EmberY;
      int16_t d = (ax < 0 ? -ax : ax) > (ay < 0 ? -ay : ay) ? (ax < 0 ? -ax : ax) : (ay < 0 ? -ay : ay);

      uint8_t colour = d < 34 ? Colour::Red : d < 50 ? Colour::Orange : Colour::Gold;
      gfx_pixel(px, py, colour);

      int16_t tx = (e.x - e.dx) >> 6, ty = (e.y - e.dy) >> 6;    // a short tail, once they're fast
      if ((tx != px || ty != py) && (ty < BandTop || ty >= BandBottom)) {
        gfx_pixel(tx, ty, d < 34 ? Colour::DarkRed : d < 50 ? Colour::Red : Colour::Orange);
      }

    }

  }

}

void titleScreen_Update() {

  auto justPressed = platform.justPressedButtons();

  titleScreen_UpdateEmbers();


  // Handle sound counter ..

  if (titleScreenVars.soundCounter > 0) titleScreenVars.soundCounter--;


  // Update counter ..

  if (titleScreenVars.counter < 32) titleScreenVars.counter++;


  // Handle other input ..

  if (justPressed & A_BUTTON) {
    gameState = GameStateType::PlayGame_Activate;
  }


  // Toggle sound ..

  if (justPressed & B_BUTTON) {
    titleScreenVars.soundIndex = titleScreen_ToggleSoundSettings();
    titleScreenVars.soundCounter = 40;
  }

}

void titleScreen_Render() {

  constexpr int16_t y = Screen::TitleY;

  gfx_clear(Colour::Black);
  titleScreen_RenderEmbers();                             // behind the logo
  Images::draw(Images::TitleScreen, 0, y + 6);
  if (titleScreenVars.counter == 32) Images::draw(Images::TitleScreen_PressA, 50, y + 59);     // 28 x 7, centred

  if (titleScreenVars.soundCounter > 0) { Images::draw(Images::Sounds[titleScreenVars.soundIndex], 120, y + 60); }

}


// ----------------------------------------------------------------------------
//  Toggle the sound setting and save it.
//
uint8_t titleScreen_ToggleSoundSettings() {

  bool on = !Sound::isOn();

  Sound::setOn(on);
  if (on) Sound::playTitle();
  gameSave.setSoundOn(on);

  return on ? 1 : 0;

}
