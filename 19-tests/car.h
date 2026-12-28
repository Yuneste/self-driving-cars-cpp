#pragma once
#include "track.h"
#include <array>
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
    int looks = 0;
};

float feeler(const Track& track, float x, float y, float angle, int& looks);
void drive(Car& car, const Track& track);
void save(const Car& car, const std::string& file);
Car load(const std::string& file);
