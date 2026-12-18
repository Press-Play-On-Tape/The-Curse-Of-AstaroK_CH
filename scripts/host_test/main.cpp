// Plays The Curse of AstaroK on this computer (not the board): random button
// presses for many frames, saving a frame of each view (once it has settled) it reaches to
// shots/*.ppm (run.sh). UBSan stops it on any undefined behaviour.
#include <stdio.h>
#include <stdlib.h>
#include <set>
#include <string>
#include "CHGame.h"
#include "src/Game.h"

HostChGame chgame;
uint8_t gfx_fb[GFX_FB_STRIDE * GFX_H];
bool hostInverted = false;
int audio::sfxCount = 0; bool audio::music = false, audio::soundOn = true;
int save::stores = 0; uint8_t save::data[save::MAX_DATA]; bool save::have = false;
const uint16_t *pal::current = nullptr;

static long long offscreen = 0;
void gfx_pixel(int x, int y, uint8_t c) {
    if (c > 15) { fprintf(stderr, "bad colour %d\n", c); abort(); }
    if (x < 0 || y < 0 || x >= GFX_W || y >= GFX_H) { offscreen++; return; }
    uint8_t &b = gfx_fb[y * GFX_FB_STRIDE + x / 2];
    b = (x & 1) ? (b & 0x0F) | (c << 4) : (b & 0xF0) | c;
}
static uint8_t px(int x, int y) { uint8_t b = gfx_fb[y * GFX_FB_STRIDE + x / 2]; return (x & 1) ? b >> 4 : b & 15; }
void gfx_clear(uint8_t c) { memset(gfx_fb, c | (c << 4), sizeof gfx_fb); }
void gfx_hline(int x, int y, int w, uint8_t c) { for (int i = 0; i < w; i++) gfx_pixel(x + i, y, c); }
void gfx_vline(int x, int y, int h, uint8_t c) { for (int i = 0; i < h; i++) gfx_pixel(x, y + i, c); }
void gfx_fillRect(int x, int y, int w, int h, uint8_t c) { for (int j = 0; j < h; j++) gfx_hline(x, y + j, w, c); }
void gfx_rect(int x, int y, int w, int h, uint8_t c) { gfx_hline(x, y, w, c); gfx_hline(x, y + h - 1, w, c); gfx_vline(x, y, h, c); gfx_vline(x + w - 1, y, h, c); }
void sprite4(const uint8_t *spr, int x, int y, const uint8_t *remap, int, uint8_t flags) {
    int w = spr[0], h = spr[1]; const uint8_t *p = spr + 2;
    for (int r = 0; r < h; r++) {
        int runs = *p++, col = 0;
        for (int k = 0; k < runs; k++) {
            uint8_t b = *p++; int len = (b >> 4) + 1, c = b & 15;
            if (c != 15) for (int i = 0; i < len; i++) {
                int cx = col + i; if (flags & SPR_FLIP_H) cx = w - 1 - cx;
                gfx_pixel(x + cx, y + r, remap ? remap[c] : c);
            }
            col += len;
        }
        if (col > w) { fprintf(stderr, "sprite row %d is %d wide, not %d\n", r, col, w); abort(); }
    }
}

static void shot(const std::string &name) {
    std::string path = "shots/" + name + ".ppm";
    FILE *f = fopen(path.c_str(), "wb"); fprintf(f, "P6 128 128 255\n");
    for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) {
        uint16_t c = pal::current[px(x, y)];
        if (hostInverted) c ^= 0xFFF;
        uint8_t rgb[3] = { (uint8_t)((c >> 8 & 15) * 17), (uint8_t)((c >> 4 & 15) * 17), (uint8_t)((c & 15) * 17) };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
}

static const char *STATES[] = { "Splash_Init", "Splash", "Title_Init", "Title", "Play_Init", "Play" };
static const char *VIEWS[] = { "Town", "ShopItems", "ShopItems_Confirm", "ShopRunes", "ShopRunes_Confirm",
    "Dungeon_Entry", "Dungeon_PlayersTurn", "Dungeon_EnemyFirst", "Dungeon_EnemysTurn", "Dungeon_PlayerDead", "Dungeon_EnemyDead" };

int main(int argc, char **argv) {
    long frames = argc > 1 ? atol(argv[1]) : 300000;
    srand(argc > 2 ? atoi(argv[2]) : 1);
    pal::init(Palettes::Splash);
    gameSave.load();
    Sound::begin(gameSave.soundOn());
    std::set<std::string> seen;
    uint8_t held = 0; int hold = 0, maxDungeon = 0, deaths = 0, wins = 0, talks = 0;

    for (long f = 0; f < frames; f++) {
        if (--hold <= 0) {                  // a new press, held a while: mostly right, A or nothing
            int r = rand() % 100;
            held = r < 30 ? RIGHT_BUTTON : r < 40 ? LEFT_BUTTON : r < 60 ? A_BUTTON : r < 66 ? B_BUTTON
                 : r < 74 ? UP_BUTTON : r < 80 ? DOWN_BUTTON : 0;
            hold = held == RIGHT_BUTTON || held == LEFT_BUTTON ? 5 + rand() % 60 : 1 + rand() % 4;
        }
        chgame.before = chgame.now;
        chgame.now = (hold > 1 && held != RIGHT_BUTTON && held != LEFT_BUTTON && hold % 2 == 0) ? 0 : held;
        game_Loop();
        gameSave.flush();
        chgame.frameCount++;

        std::string key = STATES[(int)gameState];
        if (gameState == GameStateType::PlayGame) {
            auto &v = playGameVars;
            key = VIEWS[(int)v.viewState];
            if (v.world.dungeon > maxDungeon) maxDungeon = v.world.dungeon;
            if (v.inventory.show) key += "_Inventory" + std::to_string((int)v.inventory.mode);
            else if (v.showSaveDialogue) key += "_Saved";
            else if (v.counter == Constants::DialogeDelay_MultiPart) key += "_Talk" + std::to_string(v.message.arrayIndex);
            else if (v.message.renderRequired) key += "_Message";
            if (v.viewState >= ViewState::InDungeon_Entry && !v.inventory.show) key += "_D" + std::to_string(v.world.dungeon);
        }
        static std::string last; static int steady = 0;   // a view held for 70 frames: past its fade
        steady = key == last ? steady + 1 : 0; last = key;
        if ((steady == 70 || (steady == 2 && key.find("_Talk") != std::string::npos)) && seen.insert(key).second) shot(key);
        if (gameState == GameStateType::PlayGame && playGameVars.viewState == ViewState::InDungeon_PlayerDead && playGameVars.counter == 1) deaths++;
        if (gameState == GameStateType::PlayGame && playGameVars.gameOver) wins++;
        if (gameState == GameStateType::PlayGame && playGameVars.counter == Constants::DialogeDelay_MultiPart) talks++;
    }
    printf("%ld frames, %zu views, deepest dungeon %d, deaths %d, saves %d, effects %d, offscreen pixels %lld, talk frames %d\n",
           frames, seen.size(), maxDungeon, deaths, save::stores, audio::sfxCount, offscreen, talks);
}
