#include "infrastructure/generation/RandomIncidentGenerator.hpp"

#include "domain/model/incident/Incident.hpp"

namespace rescue::infrastructure {

using namespace rescue::domain;

RandomIncidentGenerator::RandomIncidentGenerator(int mapWidth, int mapHeight,
                                                 unsigned int seed,
                                                 double spawnProbability)
    : mapWidth_(mapWidth),
      mapHeight_(mapHeight),
      spawnProbability_(spawnProbability),
      rng_(seed) {}

std::vector<std::shared_ptr<Incident>> RandomIncidentGenerator::generateForTick(int tick) {
    std::vector<std::shared_ptr<Incident>> result;

    std::bernoulli_distribution shouldSpawn(spawnProbability_);
    if (!shouldSpawn(rng_)) {
        return result; // quiet tick
    }

    // IncidentType has 3 values (Fire=0, Accident=1, Flood=2).
    std::uniform_int_distribution<int> typeDist(0, 2);
    // Priority values run 1..4 (Low..Critical).
    std::uniform_int_distribution<int> prioDist(1, 4);
    std::uniform_int_distribution<int> xDist(0, mapWidth_ - 1);
    std::uniform_int_distribution<int> yDist(0, mapHeight_ - 1);
    std::uniform_int_distribution<int> workDist(2, 5);

    const auto     type     = static_cast<IncidentType>(typeDist(rng_));
    const auto     priority = static_cast<Priority>(prioDist(rng_));
    const Location location(xDist(rng_), yDist(rng_));
    const int      workTicks = workDist(rng_);

    result.push_back(std::make_shared<Incident>(
        IncidentId(nextId_++), type, location, priority, workTicks, tick));

    return result;
}

} // namespace rescue::infrastructure
