#include "car.h"
#include "track.h"
#include <print>
#include <stdexcept>

int main(int count, char** values) {
    SetTraceLogLevel(LOG_WARNING);
    try {
        const std::string file = count > 1 ? values[1] : "track.png";
        Track track(file);
        Car car = load("champion.txt");
        InitWindow(1280, 720, "cars");
        SetTargetFPS(60);
        Texture picture = LoadTexture(file.c_str());
        while (!WindowShouldClose()) {
            if (!car.crashed) {
                drive(car, track);
            }
            BeginDrawing();
            DrawTexture(picture, 0, 0, WHITE);
            DrawRectanglePro({car.x, car.y, 30, 16}, {15, 8}, car.angle * RAD2DEG, car.crashed ? GRAY : RED);
            EndDrawing();
        }
        UnloadTexture(picture);
        CloseWindow();
    } catch (const std::exception& error) {
        std::println("{}", error.what());
        return 1;
    }
}
