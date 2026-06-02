#pragma once
#include "domain/services/IncidentGenerator.hpp"

#include <random>

namespace rescue::infrastructure {

// ---------------------------------------------------------------------------
// RandomIncidentGenerator - concrete IncidentGenerator.
//
// Each tick it flips a weighted coin; on success it produces one incident with
// a random type, priority, location (within the map) and amount of on-scene
// work. The RNG is seeded so a given seed always yields the same run, which is
// invaluable for debugging and for comparing dispatch strategies fairly.
//
// Incident ids are handed out sequentially from an internal counter.
//
// >>> EXTENSION POINT <<<
// Write a ScenarioGenerator implementing the same interface to replay a fixed
// script of incidents (useful for training exercises or automated tests).
// ---------------------------------------------------------------------------
class RandomIncidentGenerator : public domain::IncidentGenerator {
public:
    RandomIncidentGenerator(int mapWidth, int mapHeight,
                            unsigned int seed,
                            double spawnProbability = 0.55);

    std::vector<std::shared_ptr<domain::Incident>> generateForTick(int tick) override;

private:
    int          mapWidth_;
    int          mapHeight_;
    double       spawnProbability_;
    int          nextId_ = 1;
    std::mt19937 rng_;
};

} // namespace rescue::infrastructure
