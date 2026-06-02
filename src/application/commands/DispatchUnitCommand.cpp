#include "application/commands/DispatchUnitCommand.hpp"

#include "domain/events/UnitDispatched.hpp"

namespace rescue::application {

DispatchUnitCommand::DispatchUnitCommand(std::shared_ptr<domain::RescueUnit> unit,
                                         std::shared_ptr<domain::Incident> incident,
                                         domain::RescueUnitRepository& units,
                                         domain::IncidentRepository& incidents,
                                         const domain::RoutingService& routing,
                                         EventBus& bus,
                                         int currentTick)
    : unit_(std::move(unit)),
      incident_(std::move(incident)),
      units_(units),
      incidents_(incidents),
      routing_(routing),
      bus_(bus),
      currentTick_(currentTick) {}

void DispatchUnitCommand::execute() {
    const int travel = routing_.travelTicks(unit_->location(), incident_->location());

    // Mutate the two aggregates through their behaviour methods...
    unit_->dispatchTo(incident_->id(), incident_->location(), travel);
    incident_->assignUnit(unit_->id());

    // ...persist them...
    units_.save(unit_);
    incidents_.save(incident_);

    // ...and announce what happened.
    bus_.publish(domain::UnitDispatched(
        unit_->id(), unit_->type(), incident_->id(), travel, currentTick_));
}

std::string DispatchUnitCommand::describe() const {
    return "Dispatch " + unit_->id().toString() + " (" + toString(unit_->type()) +
           ") -> " + incident_->id().toString() + " (" + toString(incident_->type()) + ")";
}

} // namespace rescue::application
