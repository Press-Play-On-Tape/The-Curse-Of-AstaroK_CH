#include "Sounds.h"

#include <CHGame.h>

namespace {

    // The effects: ArduboyTones' notes (Hz) and lengths (ms).

    // NOTE_B5 100, NOTE_D5 100, NOTE_F5 100
    AUDIO_STEPS(PURCHASE) = { AUDIO_STEP(988, 0, 100), AUDIO_STEP(587, 0, 100), AUDIO_STEP(698, 0, 100) };

    // NOTE_C5 75, rest 15, NOTE_A5 75, rest 15, NOTE_E5 75
    AUDIO_STEPS(CAST) = { AUDIO_STEP(523, 0, 75), AUDIO_REST(15), AUDIO_STEP(880, 0, 75), AUDIO_REST(15),
                          AUDIO_STEP(659, 0, 75) };

    // NOTE_C5 75, rest 15, NOTE_C5 75
    AUDIO_STEPS(TOUCH) = { AUDIO_STEP(523, 0, 75), AUDIO_REST(15), AUDIO_STEP(523, 0, 75) };

    // NOTE_E4 150, rest 15, NOTE_C3 150, rest 15, NOTE_A2 150
    AUDIO_STEPS(PLAYER_HIT) = { AUDIO_STEP(330, 0, 150), AUDIO_REST(15), AUDIO_STEP(131, 0, 150), AUDIO_REST(15),
                                AUDIO_STEP(110, 0, 150) };

    // NOTE_A2 150, rest 15, NOTE_C3 150, rest 15, NOTE_E4 150
    AUDIO_STEPS(ENEMY_HIT) = { AUDIO_STEP(110, 0, 150), AUDIO_REST(15), AUDIO_STEP(131, 0, 150), AUDIO_REST(15),
                               AUDIO_STEP(330, 0, 150) };

    // NOTE_A5 25, NOTE_E5 25, NOTE_C5 25, NOTE_A6 25
    AUDIO_STEPS(HP_OR_GP) = { AUDIO_STEP(880, 0, 25), AUDIO_STEP(659, 0, 25), AUDIO_STEP(523, 0, 25),
                              AUDIO_STEP(1760, 0, 25) };

    // In the order of Sound::Effect.
    const audio::Effect EFFECTS[] = {
        AUDIO_EFFECT(PURCHASE, 2),
        AUDIO_EFFECT(CAST, 1),
        AUDIO_EFFECT(TOUCH, 1),
        AUDIO_EFFECT(PLAYER_HIT, 3),
        AUDIO_EFFECT(ENEMY_HIT, 3),
        AUDIO_EFFECT(HP_OR_GP, 2),
    };


    // The tunes: (MIDI note, length) pairs, 0 = a rest. B4 is 71, C5 72.

    // The title: a length of 1 is 250 ms.
    const uint8_t TITLE_NOTES[] = {
        0,1, 71,1, 79,1, 78,3, 0,1, 73,1, 0,1, 71,1,
        79,1, 78,3, 0,1, 73,1, 0,1, 71,1, 83,1, 81,3,
        0,3, 67,1, 72,1, 74,2, 76,1,
    };

    const audio::Melody TITLE = { TITLE_NOTES, sizeof(TITLE_NOTES) / 2, 250, 8 };

    // The town: a length of 1 is 125 ms.
    const uint8_t MAIN_NOTES[] = {
        64,2, 66,2, 68,3, 64,1, 66,1, 68,1, 64,2, 66,2,
        64,2, 61,2, 71,2, 69,2, 68,2, 66,2, 68,4, 66,2,
        66,2, 64,1, 66,1, 68,3, 64,1, 66,1, 68,1, 64,2,
        66,2, 61,2, 61,2, 71,2, 69,2, 68,2, 66,2, 64,4,
        0,2, 76,2, 75,2, 63,2, 66,2, 71,3, 63,1, 66,2,
        71,2, 69,1, 71,1, 66,2, 68,1, 66,1, 68,1, 66,1,
        68,3, 66,1, 68,2, 66,2, 64,2, 66,1, 64,1, 63,2,
        66,2, 71,3, 63,1, 66,2, 71,2, 69,1, 71,1, 66,2,
        68,4, 73,4, 68,4, 76,2, 75,2, 63,2, 66,2, 71,3,
        63,1, 66,2, 71,2, 64,2, 66,1, 64,1, 63,2, 66,2,
        71,3, 63,1, 66,2, 71,2, 64,2, 66,1, 64,1, 69,1,
        68,1, 69,1, 68,1, 69,3, 64,1, 63,3, 66,1, 66,1,
        71,1, 63,2, 64,8,
    };

    const audio::Melody MAIN = { MAIN_NOTES, sizeof(MAIN_NOTES) / 2, 125, 8 };

    // The player dies: a length of 1 is 137 ms.
    const uint8_t PLAYER_DEAD_NOTES[] = {
        76,1, 83,1, 81,1, 83,1, 79,1, 83,1, 78,1, 83,1,
        76,1, 83,1, 75,1, 83,1, 76,1, 83,1, 78,1, 83,1,
        76,2, 71,2, 69,2, 71,2, 64,8,
    };

    const audio::Melody PLAYER_DEAD = { PLAYER_DEAD_NOTES, sizeof(PLAYER_DEAD_NOTES) / 2, 137, 6 };

    // An enemy dies: a length of 1 is 133 ms.
    const uint8_t ENEMY_DEAD_NOTES[] = {
        72,1, 67,1, 69,1, 72,2, 67,1, 67,2, 74,1, 72,1,
        81,1, 74,2, 72,1, 69,2, 75,1, 75,1, 75,2, 74,2,
        74,1, 72,1, 72,4,
    };

    const audio::Melody ENEMY_DEAD = { ENEMY_DEAD_NOTES, sizeof(ENEMY_DEAD_NOTES) / 2, 133, 6 };

}

namespace Sound {

    void begin(bool on) {

        audio::begin(EFFECTS, sizeof(EFFECTS) / sizeof(EFFECTS[0]), on);

    }

    void setOn(bool on) {

        audio::setOn(on);

    }

    bool isOn() {

        return audio::on();

    }

    void play(Effect effect) {

        audio::sfx(effect);

    }

    bool playing() {

        return audio::playing();

    }

    void playTitle() {

        audio::melody(TITLE, true);

    }

    void playMain() {

        audio::melody(MAIN, false);

    }

    void playPlayerDead() {

        audio::melody(PLAYER_DEAD, false);

    }

    void playEnemyDead() {

        audio::melody(ENEMY_DEAD, false);

    }

    void stop() {

        audio::stopMusic();

    }

}
