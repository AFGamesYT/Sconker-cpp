#include "raylib.h"

#include "enums.h"
#include "texture_manager.h"
#include "handle_screens.h"

int main()
{
    // settings
    constexpr int screenWidth = 1920;
    constexpr int screenHeight = 1080;


    bool running = true;

    SetTargetFPS(144); // cap fps
    SetTraceLogLevel(LOG_ALL);

    SetConfigFlags(FLAG_VSYNC_HINT); // enables vsync
    InitWindow(screenWidth, screenHeight, "Sconker");
   scrDimensions = {(float)GetScreenWidth(), (float)GetScreenHeight()};

    load();

    SetExitKey(KEY_NULL);

    while (!WindowShouldClose() && running) {
        BeginDrawing();

        switch (currentLevel) {
            case MAIN_MENU:
                handleMenu();
                break;

            case GAME:
                handleGame();
                break;

            case SETTINGS:
                handleSettings();
                break;

            case EXIT_CONFIRMATION:
                running = false; // TODO - make this an actual exit confirmation

            case TEST:
                TraceLog(LOG_DEBUG, "tezt");

                handleTest();
                break;

            default:
                TraceLog(LOG_DEBUG, "huh");

                currentLevel = MAIN_MENU;
                handleMenu();
        }
    
        EndDrawing();
        lastFrameLevel = currentLevel;
    }

    unload();
    CloseWindow();

    return 0;
}
