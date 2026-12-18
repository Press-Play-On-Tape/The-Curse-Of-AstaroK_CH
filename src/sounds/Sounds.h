#pragma once

#include <stdint.h>

// ----------------------------------------------------------------------------
//  The game's sounds on CHGame's buzzer: the original's ArduboyTones tunes
//  (original/Curse/src/sounds/Sounds.h), note for note. The short ones are
//  effects; the title's theme, the town's tune and the two fanfares are
//  melodies.
//
namespace Sound {

    enum Effect : uint8_t {
        Purchase,
        Cast,
        Touch,
        PlayerHit,          // the player hits the enemy
        EnemyHit,           // the enemy hits the player
        HPOrGPGained,
    };

    void begin(bool on);
    void setOn(bool on);
    bool isOn();

    void play(Effect effect);
    bool playing();

    void playTitle();       // round and round
    void playMain();        // the town's tune, once
    void playPlayerDead();
    void playEnemyDead();
    void stop();

}
