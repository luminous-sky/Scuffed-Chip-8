#include "../config.h"
#include "../input.h"

#include <raylib.h>
#define RAYGUI_IMPLEMENTATION
#include <raygui.h>


// Window variables
const int WIDTH = 640;
const int HEIGHT = 240;
const int TARGET_FPS = 60;


int main() {
    // Create main Raylib window
    InitWindow(WIDTH, HEIGHT, "Chip-8 Configuration Editor");
    SetTargetFPS(TARGET_FPS);
    SetExitKey(KEY_NULL);

    // Main loop
    int arrowKeySwap = 0;
    int pressed = 0;
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Chip-8 Configurator (Saves on exit)", 30, 30, 24, BLACK);
        DrawText("Arrow keys instead of 2QES keys:", 30, 80, 20, BLACK);
        if (arrowKeySwap) {
            pressed = GuiButton((Rectangle) {30, 110, 120, 30}, "Disable");
        } else {
            pressed = GuiButton((Rectangle) {30, 110, 120, 30}, "Enable");
        }
        if (pressed) arrowKeySwap = !arrowKeySwap;

        EndDrawing();
    }

    if (arrowKeySwap) {
        inputMap[0x2] = SDL_SCANCODE_UP;
        inputMap[0x4] = SDL_SCANCODE_LEFT;
        inputMap[0x6] = SDL_SCANCODE_RIGHT;
        inputMap[0x8] = SDL_SCANCODE_DOWN;
    }

    writeConfig("bindings.conf");
    CloseWindow();

    return 0;
}
