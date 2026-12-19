#pragma once

enum Level {
    MAIN_MENU,
    SAVE_POPUP,
    GAME,
    PAUSED_GAME,
    SETTINGS,
    EXIT_CONFIRMATION,
    TEST // for beta, remove in release build
};

// ew
inline Level lastFrameLevel = MAIN_MENU;
inline Level currentLevel = MAIN_MENU;

// this is here for now to reduce redundant code, move this when settings will be persistent.
inline Vector2 scrDimensions;

enum TimeOfDay {
    SUNRISE,
    DAYTIME,
    SUNSET,
    NIGHTTIME
};

enum Season {
    SUMMER,
    AUTUMN,
    WINTER,
    SPRING
};

enum TextureID {
    CONKER,
    SHADOW,
    GROUND,
    SUN,
    TREE,
    SKY_DAY,
    SKY_NIGHT,
    CONKER_BREAK_SPRITES,
    MENU_BG,
    LOGO,
    SETTINGS_BG,
    STUMP,
    PLAY_BUTTON,
    SETTINGS_BUTTON,
    EXIT_BUTTON,
    CLOUD1,
    TEXTURE_COUNT
};