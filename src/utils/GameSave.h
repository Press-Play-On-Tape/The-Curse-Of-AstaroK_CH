#pragma once

#include <CHGame.h>
#include "Structs.h"

// ----------------------------------------------------------------------------
//  The original kept a saved game at EEPROM address 101 (the whole of
//  playGameVars, its first byte 'c' once saved) and the sound setting in the
//  Arduboy's own EEPROM. On CHGame both are one save:: record in flash.
//
//  The game changes the copy in RAM; flush() writes it, between gfx_wait()
//  and the next flush (The-Curse-Of-AstaroK_CH.ino).
//
class GameSave {

  public:

    static constexpr uint32_t Magic = save::magic("Astk");
    static constexpr uint8_t Version = 1;
    static constexpr uint8_t SavedMarker = 'c';

    void load();
    void flush();

    bool soundOn() const                        { return record.soundOn; }
    void setSoundOn(bool on);

    bool hasGame() const                        { return record.vars.hasBeenSaved == SavedMarker; }
    void storeGame(const PlayGameStateVars &vars);
    void restoreGame(PlayGameStateVars &vars) const;

  private:

    struct Record {
      uint8_t soundOn;
      PlayGameStateVars vars;
    };

    static_assert(sizeof(Record) <= save::MAX_DATA, "the save must fit one flash page");

    Record record;
    bool dirty = false;

};

extern GameSave gameSave;
