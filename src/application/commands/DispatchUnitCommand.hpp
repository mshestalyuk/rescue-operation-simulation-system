#pragma once
#include "application/commands/ICommand.hpp"
#include "application/events/EventBus.hpp"
#include "domain/model/incident/Incident.hpp"
#include "domain/model/unit/RescueUnit.hpp"
#include "domain/repositories/IncidentRepository.hpp"
#include "domain/repositories/RescueUnitRepository.hpp"
#include "domain/services/RoutingService.hpp"

#include <memory>

namespace rescue::application {

// ---------------------------------------------------------------------------
// DispatchUnitCommand (concrete COMMAND)
// ---------------------------------------------------------------------------
// Encapsulates everything involved in sending one unit to one incident:
//   1. ask the RoutingService how long the trip takes,
//   2. tell the unit aggregate to go (Available -> EnRoute),
//   3. tell the incident aggregate a unit is assigned (Reported -> Dispatched),
//   4. persist both via their repositories,
//   5. publish a UnitDispatched domain event.
//
// The engine just builds and runs this command; it does not perform the steps
// itself.
// ---------------------------------------------------------------------------
class DispatchUnitCommand : public ICommand {
public:
    DispatchUnitCommand(std::shared_ptr<domain::RescueUnit> unit,
                        std::shared_ptr<domain::Incident> incident,
                        domain::RescueUnitRepository& units,
                        domain::IncidentRepository& incidents,
                        const domain::RoutingService& routing,
                        EventBus& bus,
                        int currentTick);

    void execute() override;
    std::string describe() const override;

private:
    std::shared_ptr<domain::RescueUnit> unit_;
    std::shared_ptr<domain::Incident>   incident_;
    domain::RescueUnitRepository&       units_;
    domain::IncidentRepository&         incidents_;
    const domain::RoutingService&       routing_;
    EventBus&                           bus_;
    int                                 currentTick_;
};

} // namespace rescue::application
