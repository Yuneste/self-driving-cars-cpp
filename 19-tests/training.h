#pragma once
#include "car.h"
#include <map>
#include <random>
#include <vector>

Car drive_alone(const Car& car, const Track& track);

class Training {
public:
    Training(const std::map<std::string, Track>& tracks, int count, int threads, unsigned seed);
    float next_round();
    const Car& best() const { return champion; }
    long long all_looks() const { return looks; }

private:
    std::vector<Car> new_cars();

    const std::map<std::string, Track>& tracks;
    std::vector<Car> cars;
    Car champion;
    long long looks = 0;
    int threads;
    std::mt19937 dice;
};
