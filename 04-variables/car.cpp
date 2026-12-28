#include <raylib.h>

int main() {
    InitWindow(1280, 720, "cars");
    SetTargetFPS(60);

    float x = 100;
    float speed = 50;

    while (!WindowShouldClose()) {
        x += speed / 60;

        BeginDrawing();
        ClearBackground(DARKGREEN);
        DrawRectangle(x, 350, 30, 16, RED);
        EndDrawing();
    }

    CloseWindow();
}
