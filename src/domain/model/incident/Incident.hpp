#pragma once
#include "domain/model/incident/IncidentId.hpp"
#include "domain/model/incident/IncidentType.hpp"
#include "domain/model/incident/IncidentStatus.hpp"
#include "domain/model/shared/Location.hpp"
#include "domain/model/shared/Priority.hpp"
#include "domain/model/unit/UnitId.hpp"

#include <optional>
#include <vector>

namespace rescue::domain {

// ---------------------------------------------------------------------------
// Incident (DDD ENTITY / AGGREGATE ROOT)
// ---------------------------------------------------------------------------
// An Entity has identity (IncidentId): two incidents are "the same" if their
// ids match, even if every other field differs.
//
// As an Aggregate Root it is the single entry point for changing incident
// state. The outside world never flips the status field directly - it calls
// behaviour methods (assignUnit, beginHandling, resolve, ...) which keep the
// object in a valid state and enforce the lifecycle. This is the heart of the
// "rich domain model" idea: logic lives WITH the data, not in procedures
// scattered around the codebase.
// ---------------------------------------------------------------------------
class Incident {
public:
    // workTicks = how many simulation steps the responders need ON SCENE to
    //             clear the incident once they have arrived.
    Incident(IncidentId id,
             IncidentType type,
             Location location,
             Priority priority,
             int workTicks,
             int reportedAtTick);

    // --- behaviour (commands that change state) -----------------------------

    // Reported -> Dispatched. Records which unit is coming.
    void assignUnit(const UnitId& unit);

    // Dispatched -> InProgress. Called when the first unit reaches the scene;
    // this is when we can compute the response time.
    void beginHandling(int arrivedAtTick);

    // Burn down one tick of on-scene work. Only valid while InProgress.
    void advanceWork();

    // InProgress -> Resolved.
    void resolve(int resolvedAtTick);

    // --- queries (read-only) ------------------------------------------------

    const IncidentId& id() const { return id_; }
    IncidentType type() const { return type_; }
    const Location& location() const { return location_; }
    Priority priority() const { return priority_; }
    IncidentStatus status() const { return status_; }

    bool needsUnit() const { return status_ == IncidentStatus::Reported; }
    bool isWorkComplete() const { return remainingWork_ <= 0; }
    bool isResolved() const { return status_ == IncidentStatus::Resolved; }

    const std::vector<UnitId>& assignedUnits() const { return assignedUnits_; }

    // Ticks between the incident being reported and the first responder
    // arriving on scene. Empty until a unit has arrived.
    std::optional<int> responseTicks() const { return responseTicks_; }

    // Ticks between the incident being reported and being fully resolved.
    // Empty until resolved.
    std::optional<int> totalTicks() const { return totalTicks_; }

private:
    IncidentId       id_;
    IncidentType     type_;
    Location         location_;
    Priority         priority_;
    IncidentStatus   status_ = IncidentStatus::Reported;

    int              workTicks_;       // total work required on scene
    int              remainingWork_;   // work still to do
    int              reportedAtTick_;

    std::vector<UnitId>  assignedUnits_;
    std::optional<int>   responseTicks_;
    std::optional<int>   totalTicks_;
};

} // namespace rescue::domain
