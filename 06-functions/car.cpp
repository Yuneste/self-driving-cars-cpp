#include <raylib.h>
#include <cmath>

bool on_road(Image track, float x, float y) {
    return GetImageColor(track, x, y).g < 100;
}

float feeler(Image track, float x, float y, float angle) {
    float distance = 0;
    while (distance < 200 && on_road(track, x + std::cos(angle) * distance, y + std::sin(angle) * distance)) {
        distance += 4;
    }
    return distance;
}

int main() {
    InitWindow(1280, 720, "cars");
    SetTargetFPS(60);

    Image track = LoadImage("track.png");
    Texture picture = LoadTextureFromImage(track);

    float x = 1070;
    float y = 360;
    float angle = PI / 2;
    float speed = 300;
    bool crashed = false;

    while (!WindowShouldClose()) {
        if (feeler(track, x, y, angle - 0.6f) > feeler(track, x, y, angle + 0.6f)) {
            angle -= 0.05f;
        } else {
            angle += 0.05f;
        }

        if (!on_road(track, x, y)) {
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
