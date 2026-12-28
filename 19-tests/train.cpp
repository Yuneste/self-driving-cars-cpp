#include "training.h"
#include <print>

int main(int count, char** values) {
    if (count < 5) {
        std::println("train <rounds> <threads> <dice> <track> ...");
        return 1;
    }
    SetTraceLogLevel(LOG_WARNING);
    try {
        std::map<std::string, Track> tracks;
        for (int i = 4; i < count; i++) {
            tracks.try_emplace(values[i], std::string("tracks/") + values[i] + ".png");
        }
        Training training(tracks, 1000, std::stoi(values[2]), std::stoi(values[3]));
        for (int round = 1; round <= std::stoi(values[1]); round++) {
            float best = training.next_round();
            std::println("round {}: {:.0f}, looks so far {}", round, best, training.all_looks());
        }
        save(training.best(), "champion.txt");
    } catch (const std::exception& error) {
        std::println("{}", error.what());
        return 1;
    }
}
