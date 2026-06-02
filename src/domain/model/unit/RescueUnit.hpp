#pragma once
#include "domain/model/unit/UnitId.hpp"
#include "domain/model/unit/UnitType.hpp"
#include "domain/model/unit/UnitStatus.hpp"
#include "domain/model/incident/IncidentId.hpp"
#include "domain/model/shared/Location.hpp"

#include <optional>

namespace rescue::domain {

// ---------------------------------------------------------------------------
// RescueUnit (DDD ENTITY / AGGREGATE ROOT)
// ---------------------------------------------------------------------------
// A fire brigade / ambulance / police unit. Identity is the UnitId. As with
// Incident, all state changes go through behaviour methods that guard the
// lifecycle (Available -> EnRoute -> OnScene -> Available).
// ---------------------------------------------------------------------------
class RescueUnit {
public:
    RescueUnit(UnitId id, UnitType type, Location station);

    // --- behaviour ----------------------------------------------------------

    // Available -> EnRoute. Remembers the target incident and how many ticks
    // of travel remain (computed by the RoutingService).
    void dispatchTo(const IncidentId& incident, const Location& target, int travelTicks);

    // Burn down one tick of travel. Only meaningful while EnRoute.
    void advanceTravel();

    // EnRoute -> OnScene. Moves the unit onto the incident location.
    void arrive();

    // OnScene -> Available. Frees the unit for new work.
    void release();

    // --- queries ------------------------------------------------------------

    const UnitId& id() const { return id_; }
    UnitType type() const { return type_; }
    UnitStatus status() const { return status_; }
    const Location& location() const { return location_; }

    bool isAvailable() const { return status_ == UnitStatus::Available; }
    bool hasArrived() const { return status_ == UnitStatus::EnRoute && remainingTravel_ <= 0; }

    std::optional<IncidentId> assignedIncident() const { return assignedIncident_; }

private:
    UnitId      id_;
    UnitType    type_;
    UnitStatus  status_ = UnitStatus::Available;
    Location    location_;       // current position
    Location    target_;         // where it is heading (when EnRoute)
    int         remainingTravel_ = 0;

    std::optional<IncidentId> assignedIncident_;
};

} // namespace rescue::domain
