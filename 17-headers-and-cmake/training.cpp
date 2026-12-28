#include "training.h"
#include <algorithm>

Car drive_alone(const Car& car, const Track& track) {
    Car run;
    run.brain = car.brain;
    for (int step = 0; step < 1200 && !run.crashed; step++) {
        drive(run, track);
    }
    return run;
}

Training::Training(const std::map<std::string, Track>& tracks, int count, unsigned seed)
    : tracks(tracks), cars(count), dice(seed) {
    std::normal_distribution<float> roll(0, 1);
    for (Car& car : cars) {
        for (float& number : car.brain) {
            number = roll(dice);
        }
    }
}

std::vector<Car> Training::new_cars() {
    std::normal_distribution<float> change(0, 0.2f);
    std::vector<Car> next(cars.size());
    next[0].brain = champion.brain;
    for (std::size_t i = 1; i < next.size(); i++) {
        next[i].brain = cars[i % (cars.size() / 10)].brain;
        for (float& number : next[i].brain) {
            number += change(dice);
        }
    }
    return next;
}

float Training::next_round() {
    for (Car& car : cars) {
        for (const auto& [name, track] : tracks) {
            car.distance += drive_alone(car, track).distance;
        }
    }
    std::sort(cars.begin(), cars.end(), [](const Car& a, const Car& b) {
        return a.distance > b.distance;
    });
    float best = cars[0].distance;
    if (best > champion.distance) {
        champion = cars[0];
    }
    cars = new_cars();
    return best;
}
