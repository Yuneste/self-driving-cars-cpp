#include <raylib.h>

int main() {
    InitWindow(1280, 720, "cars");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(DARKGREEN);
        DrawRectangle(100, 350, 30, 16, RED);
        EndDrawing();
    }

    CloseWindow();
}
