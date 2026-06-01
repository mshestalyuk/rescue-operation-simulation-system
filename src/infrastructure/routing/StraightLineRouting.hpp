#pragma once
#include "domain/services/RoutingService.hpp"

#include <algorithm>
#include <cmath>

namespace rescue::infrastructure {

// ---------------------------------------------------------------------------
// StraightLineRouting - the simplest possible RoutingService.
//
// Travel time = ceil(straight-line distance / speed), clamped to >= 1 tick.
// There are no roads, no obstacles, no graph. This is intentionally trivial so
// the simulation runs today.
//
// >>> EXTENSION POINT <<<
// Implement the graph-based routing from the spec by writing another class that
// implements RoutingService - e.g. DijkstraRouting / AStarRouting backed by a
// CityMap graph - and inject it instead. No other file needs to change.
// ---------------------------------------------------------------------------
class StraightLineRouting : public domain::RoutingService {
public:
    explicit StraightLineRouting(double cellsPerTick = 3.0)
        : cellsPerTick_(cellsPerTick <= 0.0 ? 1.0 : cellsPerTick) {}

    int travelTicks(const domain::Location& from, const domain::Location& to) const override {
        const double distance = from.distanceTo(to);
        const int ticks = static_cast<int>(std::ceil(distance / cellsPerTick_));
        return std::max(1, ticks);
    }

private:
    double cellsPerTick_;
};

} // namespace rescue::infrastructure
