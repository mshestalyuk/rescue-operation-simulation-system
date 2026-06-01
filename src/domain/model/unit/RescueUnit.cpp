#include "domain/model/unit/RescueUnit.hpp"

#include <stdexcept>

namespace rescue::domain {

RescueUnit::RescueUnit(UnitId id, UnitType type, Location station)
    : id_(id), type_(type), location_(station), target_(station) {}

void RescueUnit::dispatchTo(const IncidentId& incident, const Location& target, int travelTicks) {
    if (status_ != UnitStatus::Available) {
        throw std::logic_error("Unit " + id_.toString() +
                               " is not available (status " + toString(status_) + ")");
    }
    assignedIncident_ = incident;
    target_ = target;
    remainingTravel_ = travelTicks < 0 ? 0 : travelTicks;
    status_ = UnitStatus::EnRoute;
}

void RescueUnit::advanceTravel() {
    if (status_ != UnitStatus::EnRoute) {
        return;
    }
    if (remainingTravel_ > 0) {
        --remainingTravel_;
    }
}

void RescueUnit::arrive() {
    if (status_ != UnitStatus::EnRoute) {
        throw std::logic_error("Unit " + id_.toString() + " cannot arrive from status " +
                               toString(status_));
    }
    location_ = target_;   // teleport to scene; a graph router would walk edges
    status_ = UnitStatus::OnScene;
}

void RescueUnit::release() {
    // Returning to base. We keep the current location for simplicity; a future
    // version could send the unit EnRoute back to its station.
    status_ = UnitStatus::Available;
    assignedIncident_.reset();
    remainingTravel_ = 0;
}

} // namespace rescue::domain
