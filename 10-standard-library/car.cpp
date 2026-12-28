#include <raylib.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <print>
#include <random>
#include <vector>

struct Car {
    float x = 1070;
    float y = 360;
    float angle = PI / 2;
    float speed = 0;
    float distance = 0;
    bool crashed = false;
    std::array<float, 12> brain{};
};

bool on_road(Image track, float x, float y) {
    return GetImageColor(track, x, y).g < 100;
}

float feeler(Image track, float x, float y, float angle) {
    float distance = 0;
    while (distance < 200 && on_road(track, x + std::cos(angle) * distance, y + std::sin(angle) * distance)) {
        distance += 4;
    }
    return distance / 200;
}

void random_brain(Car& car, std::mt19937& dice) {
    std::normal_distribution<float> roll(0, 1);
    for (float& number : car.brain) {
        number = roll(dice);
    }
}

void drive(Car& car, Image track) {
    float steering = car.brain[10];
    float gas = car.brain[11];
    for (int i = 0; i < 5; i++) {
        float free = feeler(track, car.x, car.y, car.angle + (i - 2) * 0.6f);
        steering += free * car.brain[i];
        gas += free * car.brain[i + 5];
    }
    car.angle += std::clamp(steering, -1.0f, 1.0f) * 4 / 60;
    car.speed = std::clamp(car.speed + std::clamp(gas, -1.0f, 1.0f) * 200 / 60, 0.0f, 300.0f);
    car.x += std::cos(car.angle) * car.speed / 60;
    car.y += std::sin(car.angle) * car.speed / 60;
    car.distance += car.speed / 60;
    car.crashed = !on_road(track, car.x, car.y);
}

std::vector<Car> next_round(const std::vector<Car>& cars, std::mt19937& dice) {
    std::normal_distribution<float> change(0, 0.2f);
    std::vector<Car> next;
    for (int i = 0; i < 1000; i++) {
        Car car;
        car.brain = cars[i % 100].brain;
        for (float& number : car.brain) {
            number += change(dice);
        }
        next.push_back(car);
    }
    return next;
}

int main() {
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(1280, 720, "cars");
    SetTargetFPS(60);

    Image track = LoadImage("track.png");
    Texture picture = LoadTextureFromImage(track);

    std::mt19937 dice(2);
    std::vector<Car> cars(1000);
    for (Car& car : cars) {
        random_brain(car, dice);
    }

    int round = 1;
    int step = 0;

    while (!WindowShouldClose()) {
        for (Car& car : cars) {
            if (!car.crashed) {
                drive(car, track);
            }
        }

        step++;
        if (step == 1200) {
            std::sort(cars.begin(), cars.end(), [](const Car& a, const Car& b) {
                return a.distance > b.distance;
            });
            std::println("round {}: {:.0f}", round, cars[0].distance);
            cars = next_round(cars, dice);
            round++;
            step = 0;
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
