#include "training.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("every feeler can turn the wheel") {
    Image picture = GenImageColor(400, 400, DARKGREEN);
    ImageDrawRectangle(&picture, 100, 100, 200, 200, DARKGRAY);
    Track track(picture);
    for (int i = 0; i < FEELERS; i++) {
        Car car{200, 200};
        car.brain[i] = 1;
        drive(car, track);
        REQUIRE(car.angle > PI / 2);
    }
}

TEST_CASE("a feeler stops at the edge of the road") {
    Image picture = GenImageColor(400, 400, DARKGREEN);
    ImageDrawRectangle(&picture, 100, 100, 200, 200, DARKGRAY);
    Track track(picture);
    int looks = 0;
    REQUIRE(feeler(track, 200, 200, 0, looks) == 0.5f);
}

TEST_CASE("outside the picture there is no road") {
    Image picture = GenImageColor(400, 400, DARKGREEN);
    ImageDrawRectangle(&picture, 100, 100, 200, 200, DARKGRAY);
    Track track(picture);
    REQUIRE_FALSE(track.on_road(-5, 200));
    REQUIRE_FALSE(track.on_road(4000, 200));
}

TEST_CASE("a saved brain comes back exactly") {
    Car car;
    car.brain[3] = 1.0f / 3;
    save(car, "test_brain.txt");
    REQUIRE(load("test_brain.txt").brain == car.brain);
    REQUIRE_THROWS(load("no_such_file.txt"));
}

TEST_CASE("the best distance never gets worse") {
    std::map<std::string, Track> tracks;
    tracks.try_emplace("open field", GenImageColor(1280, 720, DARKGRAY));
    Training training(tracks, 50, 1, 1);
    float before = 0;
    for (int round = 0; round < 5; round++) {
        float best = training.next_round();
        REQUIRE(best >= before);
        before = best;
    }
}
