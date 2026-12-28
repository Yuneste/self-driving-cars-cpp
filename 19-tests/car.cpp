#include "car.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <print>
#include <stdexcept>

float feeler(const Track& track, float x, float y, float angle, int& looks) {
    float distance = 0;
    while (distance < 200 && track.on_road(x + std::cos(angle) * distance, y + std::sin(angle) * distance)) {
        distance += 4;
        looks++;
    }
    return distance / 200;
}

void drive(Car& car, const Track& track) {
    float steering = car.brain[2 * FEELERS];
    float gas = car.brain[2 * FEELERS + 1];
    for (int i = 0; i < FEELERS; i++) {
        float free = feeler(track, car.x, car.y, car.angle + (i - 3) * 0.4f, car.looks);
        steering += free * car.brain[i];
        gas += free * car.brain[i + FEELERS];
    }
    car.angle += std::clamp(steering, -1.0f, 1.0f) * 4 / 60;
    car.speed = std::clamp(car.speed + std::clamp(gas, -1.0f, 1.0f) * 200 / 60, 0.0f, 300.0f);
    car.x += std::cos(car.angle) * car.speed / 60;
    car.y += std::sin(car.angle) * car.speed / 60;
    car.distance += car.speed / 60;
    car.crashed = !track.on_road(car.x, car.y);
}

void save(const Car& car, const std::string& file) {
    std::ofstream out(file);
    for (float number : car.brain) {
        std::println(out, "{}", number);
    }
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
