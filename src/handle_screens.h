#pragma once
#include <raylib.h>

#include "animation_manager.h"
#include "texture_manager.h"
#include "extras.h"

inline void handleMenu() {
    // bg
    DrawTextureRec(textures[SKY_DAY], Rectangle{0, 0, scrDimensions.x, scrDimensions.y}, Vector2{0, 0}, WHITE);

    // clouds
    animHandler.createAnim(4, scrDimensions.x*0.25f, scrDimensions.x*0.4f, 27);

    if (animHandler.animFinished(4)) {
        animHandler.overrideAnim(4, animHandler.getAnim(4).end, animHandler.getAnim(4).start, 27);
    }

    DrawTextureEx(textures[CLOUD1], Vector2{animHandler.quadraticInOut(4), scrDimensions.y*0.2f}, 0, scrDimensions.x/1400.0f, WHITE);

    animHandler.createAnim(5, scrDimensions.x*0.45f, scrDimensions.x*0.35f, 21, 3);

    if (animHandler.animFinished(5)) {
        animHandler.overrideAnim(5, animHandler.getAnim(5).end, animHandler.getAnim(5).start, 21);
    }

    DrawTextureEx(textures[CLOUD1], Vector2{animHandler.quadraticInOut(5), scrDimensions.y*0.6f}, 0, scrDimensions.x/1400.0f, WHITE); // TODO - draw new cloud texture, make it unique

    // static things
    DrawTextureEx(textures[LOGO], Vector2{scrDimensions.x*0.4f, scrDimensions.y*0.15f}, 0.0f, scrDimensions.x/10000*4, WHITE); // logo
    DrawTextureEx(textures[CONKER], Vector2{scrDimensions.x*0.6f, scrDimensions.y*0.69f}, 0.0f, scrDimensions.x/10000*7.1, WHITE); // conker
    DrawTextureEx(textures[STUMP], Vector2{scrDimensions.x*0.1f, 0}, 0.0f, scrDimensions.y/1958.0f, WHITE); // stump


    char *verText = "after rewrite 1";
    int size = scrDimensions.y*0.03;
    DrawText(verText, scrDimensions.x-MeasureText(verText, size)-10, scrDimensions.y-size, size, WHITE);

    // buttons
    drawButton(animHandler, 1, textures[PLAY_BUTTON], Vector2{scrDimensions.x*0.073f, scrDimensions.y*0.01f}, scrDimensions.x/1300.0f, scrDimensions.x/1200.0f, 0.2f); // play
    drawButton(animHandler, 2, textures[SETTINGS_BUTTON], Vector2{scrDimensions.x*0.045f, scrDimensions.y*0.36f}, scrDimensions.x/1400.0f, scrDimensions.x/1300.0f, 0.2f); // settings
    drawButton(animHandler, 3, textures[EXIT_BUTTON], Vector2{scrDimensions.x*0.083f, scrDimensions.y*0.67f}, scrDimensions.x/1250.0f, scrDimensions.x/1150.0f, 0.2f); // exit

    // handle button presses
    if (hoveringTexture(textures[PLAY_BUTTON], Vector2{scrDimensions.x*0.073f, scrDimensions.y*0.01f}, scrDimensions.x/1200.0f) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        currentLevel = GAME;
    }

    if (hoveringTexture(textures[SETTINGS_BUTTON], Vector2{scrDimensions.x*0.045f, scrDimensions.y*0.36f}, scrDimensions.x/1400.0f) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        currentLevel = SETTINGS;
    }

    if (hoveringTexture(textures[EXIT_BUTTON], Vector2{scrDimensions.x*0.083f, scrDimensions.y*0.67f}, scrDimensions.x/1150.0f) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        currentLevel = EXIT_CONFIRMATION;
    }
}

inline void handleSettings() { // placeholder for now
    DrawTextureRec(textures[SETTINGS_BG], Rectangle{0, 0, scrDimensions.x, scrDimensions.y}, Vector2{0, 0}, WHITE);
    if (IsKeyDown(KEY_ESCAPE)) currentLevel = MAIN_MENU;
}

inline void handleTest() { // remove in release
    DrawTextureRec(textures[SKY_DAY], Rectangle{0, 0, scrDimensions.x, scrDimensions.y}, Vector2{0, 0}, WHITE);

    animHandler.createSpriteAnim(6, 12, 500, 500, 1.5, true);

    Rectangle rec = animHandler.spriteAnim(6);

    DrawTextureRec(textures[CONKER_BREAK_SPRITES], rec, Vector2{0, 0}, WHITE);
}


inline void handleGame() {
    /*
    game updates happen 20 times every second, so ups = 20 (updates per second)
    visual, input updates happen every frame
    */

    static double accumulator;

    static int totalUpdates; // get from save file

    const float tickTime = 0.05f; // 1/20 = 0.05
    float frameTime = GetFrameTime();

    static Season currentSeason = SUMMER; // based on the time gotten from the save file
    static TimeOfDay currentTimeOfDay = DAYTIME;


    accumulator += frameTime;

    if (accumulator >= tickTime) {
        // ------------------------------
        // |       GAME UPDATES         |
        // ------------------------------

        // 10 minutes  = 1 day ( 1 - sunrise / 4 - day / 1 - sunset / 4 - night )
        // 0-1 = sunrise | 1-5 = day | 5-6 = sunset | 6-10 = night

        // 1 season    = 7 days
        // 1 year      = 28 days

        int yearTime = totalUpdates % (28*10*60*20); // 28 days * 10 minutes * 60 seconds * 20 updates | num range = [ 0, 336000 )
        int dayTime =  totalUpdates % (10*60*20);    // 1 day   * 10 minutes * 60 seconds * 20 updates | num range = [ 0, 12000  )

        if (dayTime <= 60*20) {

            if (currentTimeOfDay != SUNRISE) {
                currentTimeOfDay = SUNRISE;
            }

        } else if (dayTime <= 5*60*20) {

            if (currentTimeOfDay != DAYTIME) {
                currentTimeOfDay = DAYTIME;
            }

        } else if (dayTime <= 6*60*20) {

            if (currentTimeOfDay != SUNSET) {
                currentTimeOfDay = SUNSET;
            }

        } else {

            if (currentTimeOfDay != NIGHTTIME) {
                currentTimeOfDay = NIGHTTIME;
            }

        }


        if (yearTime <= 7*10*60*20) { // summer [0, 84000]

            if (currentSeason != SUMMER) {
                currentSeason = SUMMER;
            }

        } else if (yearTime <= 14*10*60*20) { // autumn

            if (currentSeason != AUTUMN) {
                currentSeason = AUTUMN;
            }

        } else if (yearTime <= 21*10*60*20) { // winter

            if (currentSeason != WINTER) {
                currentSeason = WINTER;
            }

        } else { // spring

            if (currentSeason != SPRING) {
                currentSeason = SPRING;
            }

        }

        TraceLog(LOG_DEBUG, std::to_string(dayTime).c_str());

        totalUpdates += 1; // 2x, 3x speed mode/upgrade ?
        accumulator -= tickTime;
    }

    // ------------------------------
    // |       INPUT UPDATE        |
    // ------------------------------



    // ------------------------------
    // |       VISUAL UPDATE        |
    // ------------------------------

    switch (currentTimeOfDay) {
        case DAYTIME:
            DrawTextureRec(textures[SKY_DAY], Rectangle{0, 0, scrDimensions.x, scrDimensions.y}, Vector2{0, 0}, WHITE);
            break;

        case NIGHTTIME:
            DrawTextureRec(textures[SKY_NIGHT], Rectangle{0, 0, scrDimensions.x, scrDimensions.y}, Vector2{0, 0}, WHITE);
            break;

        case SUNSET:
            DrawTextureRec(textures[SKY_NIGHT], Rectangle{0, 0, scrDimensions.x, scrDimensions.y}, Vector2{0, 0}, WHITE);
            DrawTexture(textures[CONKER], 0, 0, WHITE); // placeholder to identify it changed
            break;

        case SUNRISE:
            DrawTextureRec(textures[SKY_NIGHT], Rectangle{0, 0, scrDimensions.x, scrDimensions.y}, Vector2{0, 0}, WHITE);
            DrawTexture(textures[CLOUD1], 0, 0, WHITE); // placeholder to identify it changed
            break;

        default:
            break;
        }


}