#pragma once
#include "domain/common/DomainEvent.hpp"
#include "domain/model/incident/IncidentId.hpp"
#include "domain/model/unit/UnitId.hpp"
#include "domain/model/unit/UnitType.hpp"

namespace rescue::domain {

// Fact: a unit was sent to an incident.
class UnitDispatched : public DomainEvent {
public:
    UnitDispatched(UnitId unit, UnitType unitType, IncidentId incident,
                   int travelTicks, int tick)
        : unit_(unit), unitType_(unitType), incident_(incident),
          travelTicks_(travelTicks), tick_(tick) {}

    std::string name() const override { return "UnitDispatched"; }
    int occurredAtTick() const override { return tick_; }

    const UnitId& unitId() const { return unit_; }
    UnitType unitType() const { return unitType_; }
    const IncidentId& incidentId() const { return incident_; }
    int travelTicks() const { return travelTicks_; }

private:
    UnitId     unit_;
    UnitType   unitType_;
    IncidentId incident_;
    int        travelTicks_;
    int        tick_;
};

} // namespace rescue::domain
