#include <raylib.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <print>
#include <stdexcept>
#include <string>

constexpr int FEELERS = 7;

struct Car {
    float x = 1070;
    float y = 360;
    float angle = PI / 2;
    float speed = 0;
    float distance = 0;
    bool crashed = false;
    std::array<float, 2 * FEELERS + 2> brain{};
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

void drive(Car& car, Image track) {
    float steering = car.brain[2 * FEELERS];
    float gas = car.brain[2 * FEELERS + 1];
    for (int i = 0; i < FEELERS; i++) {
        float free = feeler(track, car.x, car.y, car.angle + (i - 3) * 0.4f);
        steering += free * car.brain[i];
        gas += free * car.brain[i + FEELERS];
    }
    car.angle += std::clamp(steering, -1.0f, 1.0f) * 4 / 60;
    car.speed = std::clamp(car.speed + std::clamp(gas, -1.0f, 1.0f) * 200 / 60, 0.0f, 300.0f);
    car.x += std::cos(car.angle) * car.speed / 60;
    car.y += std::sin(car.angle) * car.speed / 60;
    car.distance += car.speed / 60;
    car.crashed = !on_road(track, car.x, car.y);
}

Car load(const std::string& file) {
    std::ifstream in(file);
    if (!in) {
        throw std::runtime_error("can't open " + file);
    }
    Car car;
    for (float& number : car.brain) {
        in >> number;
    }
    return car;
}

int main() {
    SetTraceLogLevel(LOG_WARNING);
    try {
        Image track = LoadImage("track.png");

        Car car = load("champion.txt");
        for (int step = 0; step < 1200 && !car.crashed; step++) {
            drive(car, track);
        }
        std::println("the champion drives {:.0f}", car.distance);
    } catch (const std::exception& error) {
        std::println("{}", error.what());
        return 1;
    }
}
