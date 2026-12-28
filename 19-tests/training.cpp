#include "training.h"
#include <algorithm>
#include <thread>

Car drive_alone(const Car& car, const Track& track) {
    Car run;
    run.brain = car.brain;
    for (int step = 0; step < 1200 && !run.crashed; step++) {
        drive(run, track);
    }
    return run;
}

Training::Training(const std::map<std::string, Track>& tracks, int count, int threads, unsigned seed)
    : tracks(tracks), cars(count), threads(threads), dice(seed) {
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
    {
        std::vector<std::jthread> workers;
        for (int worker = 0; worker < threads; worker++) {
            workers.emplace_back([this, worker] {
                for (std::size_t i = worker; i < cars.size(); i += threads) {
                    for (const auto& [name, track] : tracks) {
                        Car run = drive_alone(cars[i], track);
                        cars[i].distance += run.distance;
                        cars[i].looks += run.looks;
                    }
                }
            });
        }
    }

    for (const Car& car : cars) {
        looks += car.looks;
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
