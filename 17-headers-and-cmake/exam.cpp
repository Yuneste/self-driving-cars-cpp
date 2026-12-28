#include "training.h"
#include <print>

int main(int count, char** values) {
    SetTraceLogLevel(LOG_WARNING);
    try {
        Car champion = load("champion.txt");
        for (int i = 1; i < count; i++) {
            Track track(std::string("tracks/") + values[i] + ".png");
            Car run = drive_alone(champion, track);
            std::println("{} {:.0f}{}", values[i], run.distance, run.crashed ? " crashed" : "");
        }
    } catch (const std::exception& error) {
        std::println("{}", error.what());
        return 1;
    }
}
