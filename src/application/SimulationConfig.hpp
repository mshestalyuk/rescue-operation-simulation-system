#pragma once

namespace rescue::application {

// Plain configuration bag for the simulation. Kept tiny on purpose; load it
// from a file/CLI in a later iteration.
struct SimulationConfig {
    int  mapWidth        = 20;   // city grid width  (x in [0, mapWidth))
    int  mapHeight       = 12;   // city grid height (y in [0, mapHeight))
    int  totalTicks      = 30;   // how many steps to simulate
    unsigned int seed    = 42;   // RNG seed for reproducible runs
};

} // namespace rescue::application
