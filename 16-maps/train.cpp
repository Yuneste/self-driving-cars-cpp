#include <raylib.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <map>
#include <print>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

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

class Track {
public:
    Track(const std::string& file) : picture(LoadImage(file.c_str())) {
        if (picture.data == nullptr) {
            throw std::runtime_error("can't open the track " + file);
        }
    }

    ~Track() {
        UnloadImage(picture);
    }

    Track(const Track&) = delete;
    Track& operator=(const Track&) = delete;

    bool on_road(float x, float y) const {
        if (x < 0 || y < 0 || x >= picture.width || y >= picture.height) {
            return false;
        }
        return GetImageColor(picture, x, y).g < 100;
    }

private:
    Image picture;
};

float feeler(const Track& track, float x, float y, float angle) {
    float distance = 0;
    while (distance < 200 && track.on_road(x + std::cos(angle) * distance, y + std::sin(angle) * distance)) {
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

void drive(Car& car, const Track& track) {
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
    car.crashed = !track.on_road(car.x, car.y);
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

void save(const Car& car, const std::string& file) {
    std::ofstream out(file);
    for (float number : car.brain) {
        std::println(out, "{}", number);
    }
}

int main() {
    SetTraceLogLevel(LOG_WARNING);

    std::map<std::string, Track> tracks;
    for (std::string name : {"track1", "track2", "track3", "track4", "track5", "track6", "track7", "track8", "track9", "track10", "track11", "track12"}) {
        tracks.try_emplace(name, name + ".png");
    }

    std::mt19937 dice(2);
    std::vector<Car> cars(1000);
    for (Car& car : cars) {
        random_brain(car, dice);
    }

    std::map<std::string, float> records;
    float record = 0;
    Car champion;

    for (int round = 1; round <= 40; round++) {
        for (Car& car : cars) {
            float all = 0;
            for (const auto& [name, track] : tracks) {
                Car run;
                run.brain = car.brain;
                for (int step = 0; step < 1200 && !run.crashed; step++) {
                    drive(run, track);
                }
                records[name] = std::max(records[name], run.distance);
                all += run.distance;
            }
            car.distance = all;
        }
        std::sort(cars.begin(), cars.end(), [](const Car& a, const Car& b) {
            return a.distance > b.distance;
        });
        std::println("round {}: {:.0f}", round, cars[0].distance);
        if (cars[0].distance > record) {
            record = cars[0].distance;
            champion = cars[0];
        }
        cars = next_round(cars, dice);
        cars[0].brain = champion.brain;
    }

    for (const auto& [name, distance] : records) {
        std::println("{} {:.0f}", name, distance);
    }
    save(champion, "champion.txt");
}
