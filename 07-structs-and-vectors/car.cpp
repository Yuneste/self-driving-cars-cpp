#include <raylib.h>
#include <cmath>
#include <vector>

struct Car {
    float x = 1070;
    float y = 360;
    float angle = PI / 2;
    float speed = 300;
    float distance = 0;
    bool crashed = false;
};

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

    std::vector<Car> cars(1000);

    while (!WindowShouldClose()) {
        for (Car& car : cars) {
            if (feeler(track, car.x, car.y, car.angle - 0.6f) > feeler(track, car.x, car.y, car.angle + 0.6f)) {
                car.angle -= 0.05f;
            } else {
                car.angle += 0.05f;
            }

            if (!on_road(track, car.x, car.y)) {
                car.crashed = true;
            }
            if (!car.crashed) {
                car.x += std::cos(car.angle) * car.speed / 60;
                car.y += std::sin(car.angle) * car.speed / 60;
                car.distance += car.speed / 60;
            }
        }

        BeginDrawing();
        DrawTexture(picture, 0, 0, WHITE);
        for (const Car& car : cars) {
            DrawRectanglePro({car.x, car.y, 30, 16}, {15, 8}, car.angle * RAD2DEG, car.crashed ? GRAY : RED);
        }
        EndDrawing();
    }

    CloseWindow();
}
