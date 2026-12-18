#include "GameSave.h"

#include <string.h>

GameSave gameSave;

void GameSave::load() {

  if (!save::load(Magic, Version, record)) {
    memset(&record, 0, sizeof(record));
    record.soundOn = true;
  }

  dirty = false;

}

void GameSave::flush() {

  if (dirty) {
    save::store(Magic, Version, record);
    dirty = false;
  }

}

void GameSave::setSoundOn(bool on) {

  record.soundOn = on;
  dirty = true;

}

void GameSave::storeGame(const PlayGameStateVars &vars) {

  record.vars = vars;
  record.vars.hasBeenSaved = SavedMarker;
  dirty = true;

}

void GameSave::restoreGame(PlayGameStateVars &vars) const {

  vars = record.vars;

}
