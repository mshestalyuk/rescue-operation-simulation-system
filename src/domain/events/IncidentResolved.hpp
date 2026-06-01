#pragma once
#include "domain/common/DomainEvent.hpp"
#include "domain/model/incident/IncidentId.hpp"
#include "domain/model/incident/IncidentType.hpp"

namespace rescue::domain {

// Fact: an incident was fully handled and closed.
class IncidentResolved : public DomainEvent {
public:
    IncidentResolved(IncidentId incident, IncidentType type,
                     int responseTicks, int totalTicks, int tick)
        : incident_(incident), type_(type), responseTicks_(responseTicks),
          totalTicks_(totalTicks), tick_(tick) {}

    std::string name() const override { return "IncidentResolved"; }
    int occurredAtTick() const override { return tick_; }

    const IncidentId& incidentId() const { return incident_; }
    IncidentType type() const { return type_; }
    int responseTicks() const { return responseTicks_; }   // report -> first arrival
    int totalTicks() const { return totalTicks_; }          // report -> resolved

private:
    IncidentId   incident_;
    IncidentType type_;
    int          responseTicks_;
    int          totalTicks_;
    int          tick_;
};

} // namespace rescue::domain
