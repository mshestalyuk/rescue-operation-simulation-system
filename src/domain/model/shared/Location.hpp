#pragma once
#include <cmath>
#include <string>

namespace rescue::domain {

// ---------------------------------------------------------------------------
// Location (DDD Value Object)
// ---------------------------------------------------------------------------
// A Value Object has NO identity: two locations with the same coordinates are
// considered equal. It is immutable - you never change a Location, you create
// a new one. This is the position of an incident or a unit on the city grid.
// ---------------------------------------------------------------------------
class Location {
public:
    Location() = default;
    Location(int x, int y) : x_(x), y_(y) {}

    int x() const { return x_; }
    int y() const { return y_; }

    // Straight-line (Euclidean) distance. The RoutingService decides how this
    // distance is turned into travel time; for graph-based routing (Dijkstra/A*)
    // this method would be replaced by a path cost on the city graph.
    double distanceTo(const Location& other) const {
        const double dx = static_cast<double>(x_ - other.x_);
        const double dy = static_cast<double>(y_ - other.y_);
        return std::sqrt(dx * dx + dy * dy);
    }

    bool operator==(const Location& other) const {
        return x_ == other.x_ && y_ == other.y_;
    }
    bool operator!=(const Location& other) const { return !(*this == other); }

    std::string toString() const {
        return "(" + std::to_string(x_) + "," + std::to_string(y_) + ")";
    }

private:
    int x_ = 0;
    int y_ = 0;
};

} // namespace rescue::domain
