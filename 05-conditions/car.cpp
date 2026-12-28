#include <raylib.h>
#include <cmath>

int main() {
    InitWindow(1280, 720, "cars");
    SetTargetFPS(60);

    Image track = LoadImage("track.png");
    Texture picture = LoadTextureFromImage(track);

    float x = 1070;
    float y = 360;
    float angle = PI / 2;
    float speed = 150;
    bool crashed = false;

    while (!WindowShouldClose()) {
        if (IsKeyDown(KEY_LEFT)) angle -= 0.05f;
        if (IsKeyDown(KEY_RIGHT)) angle += 0.05f;

        if (GetImageColor(track, x, y).g > 100) {
            crashed = true;
        }
        if (!crashed) {
            x += std::cos(angle) * speed / 60;
            y += std::sin(angle) * speed / 60;
        }

        BeginDrawing();
        DrawTexture(picture, 0, 0, WHITE);
        DrawRectanglePro({x, y, 30, 16}, {15, 8}, angle * RAD2DEG, RED);
        EndDrawing();
    }

    CloseWindow();
}
