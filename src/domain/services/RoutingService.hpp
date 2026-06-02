#pragma once
#include "domain/model/shared/Location.hpp"

namespace rescue::domain {

// ---------------------------------------------------------------------------
// RoutingService (domain service interface)
// ---------------------------------------------------------------------------
// Converts "from here to there" into a number of simulation ticks of travel.
//
// The simple implementation (infrastructure/routing) just uses straight-line
// distance. This interface is the EXTENSION POINT for the graph-based routing
// the spec mentions: a CityMap modelled as a graph plus Dijkstra / A* would
// implement this same method and the rest of the system would not change.
// ---------------------------------------------------------------------------
class RoutingService {
public:
    virtual ~RoutingService() = default;

    // Estimated travel time, in whole ticks, between two map locations.
    virtual int travelTicks(const Location& from, const Location& to) const = 0;
};

} // namespace rescue::domain
