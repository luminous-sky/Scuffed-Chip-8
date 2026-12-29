#include <stdio.h>

#include <raylib.h>
#define RAYGUI_IMPLEMENTATION
#include <raygui.h>


// Window variables
const int WIDTH = 640;
const int HEIGHT = 480;
const int TARGET_FPS = 60;


int main() {
    // Create main Raylib window
    InitWindow(WIDTH, HEIGHT, "Chip-8 Configuration Editor");
    SetTargetFPS(TARGET_FPS);
    SetExitKey(KEY_NULL);

    // Main loop
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
