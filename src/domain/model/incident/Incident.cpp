#include "domain/model/incident/Incident.hpp"

#include <stdexcept>

namespace rescue::domain {

Incident::Incident(IncidentId id,
                   IncidentType type,
                   Location location,
                   Priority priority,
                   int workTicks,
                   int reportedAtTick)
    : id_(id),
      type_(type),
      location_(location),
      priority_(priority),
      workTicks_(workTicks),
      remainingWork_(workTicks),
      reportedAtTick_(reportedAtTick) {
    if (workTicks <= 0) {
        throw std::invalid_argument("Incident workTicks must be positive");
    }
}

void Incident::assignUnit(const UnitId& unit) {
    // Guard the transition: you may only assign while still unhandled.
    if (status_ != IncidentStatus::Reported && status_ != IncidentStatus::Dispatched) {
        throw std::logic_error("Cannot assign a unit to incident " + id_.toString() +
                               " in status " + toString(status_));
    }
    assignedUnits_.push_back(unit);
    status_ = IncidentStatus::Dispatched;
}

void Incident::beginHandling(int arrivedAtTick) {
    if (status_ != IncidentStatus::Dispatched) {
        throw std::logic_error("Incident " + id_.toString() +
                               " cannot begin handling from status " + toString(status_));
    }
    status_ = IncidentStatus::InProgress;
    if (!responseTicks_.has_value()) {
        responseTicks_ = arrivedAtTick - reportedAtTick_;
    }
}

void Incident::advanceWork() {
    if (status_ != IncidentStatus::InProgress) {
        return; // nothing to do unless someone is actively working
    }
    if (remainingWork_ > 0) {
        --remainingWork_;
    }
}

void Incident::resolve(int resolvedAtTick) {
    if (status_ != IncidentStatus::InProgress) {
        throw std::logic_error("Incident " + id_.toString() +
                               " cannot be resolved from status " + toString(status_));
    }
    status_ = IncidentStatus::Resolved;
    totalTicks_ = resolvedAtTick - reportedAtTick_;
}

} // namespace rescue::domain
