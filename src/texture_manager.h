#pragma once

#include <raylib.h>
#include "enums.h"

Texture2D textures[TEXTURE_COUNT];

void load()
{
    textures[CONKER]           = LoadTexture("assets/conker/conker.png");
    textures[SHADOW]           = LoadTexture("assets/conker/shadow.png");

    textures[GROUND]           = LoadTexture("assets/environment/ground.png");
    textures[SUN]              = LoadTexture("assets/environment/sun.png");
    textures[TREE]             = LoadTexture("assets/environment/tree.png");

    textures[SKY_DAY]          = LoadTexture("assets/environment/sky/background_day.png");
    textures[SKY_NIGHT]        = LoadTexture("assets/environment/sky/background_night.png");

    textures[CONKER_BREAK_SPRITES] = LoadTexture("assets/conker/break_spritesheet.png");

    textures[MENU_BG]          = LoadTexture("assets/gui/menu_background.png");
    textures[LOGO]             = LoadTexture("assets/gui/sconker_logo_no_bg.png");
    textures[SETTINGS_BG]      = LoadTexture("assets/gui/settings_background.png");

    textures[PLAY_BUTTON]      = LoadTexture("assets/gui/buttons/play_button.png");
    textures[EXIT_BUTTON]      = LoadTexture("assets/gui/buttons/exit_button.png");
    textures[SETTINGS_BUTTON]  = LoadTexture("assets/gui/buttons/settings_button.png");

    textures[CLOUD1]           = LoadTexture("assets/environment/clouds/cloud1.png");
    textures[STUMP]            = LoadTexture("assets/gui/stump.png");
}

static void unload() {
    for (const auto & texture : textures) {
        UnloadTexture(texture);
    }
}

// TODO - redraw following textures:
// GROUND, TREE, SUN, SKY_DAY, SKY_NIGHT

// TODO - draw following textures:
// DAY_SKY_OVERLAY, NIGHT_SKY_OVERLAY, DNA