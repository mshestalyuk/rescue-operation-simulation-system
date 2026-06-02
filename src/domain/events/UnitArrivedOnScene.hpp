#pragma once
#include "domain/common/DomainEvent.hpp"
#include "domain/model/incident/IncidentId.hpp"
#include "domain/model/unit/UnitId.hpp"

namespace rescue::domain {

// Fact: a dispatched unit reached the incident.
class UnitArrivedOnScene : public DomainEvent {
public:
    UnitArrivedOnScene(UnitId unit, IncidentId incident, int responseTicks, int tick)
        : unit_(unit), incident_(incident), responseTicks_(responseTicks), tick_(tick) {}

    std::string name() const override { return "UnitArrivedOnScene"; }
    int occurredAtTick() const override { return tick_; }

    const UnitId& unitId() const { return unit_; }
    const IncidentId& incidentId() const { return incident_; }
    int responseTicks() const { return responseTicks_; }

private:
    UnitId     unit_;
    IncidentId incident_;
    int        responseTicks_;
    int        tick_;
};

} // namespace rescue::domain
