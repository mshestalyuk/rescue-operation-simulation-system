#pragma once
#include "domain/common/DomainEvent.hpp"
#include "domain/model/incident/IncidentId.hpp"
#include "domain/model/incident/IncidentType.hpp"
#include "domain/model/shared/Location.hpp"
#include "domain/model/shared/Priority.hpp"

namespace rescue::domain {

// Fact: a new crisis event appeared on the map.
class IncidentReported : public DomainEvent {
public:
    IncidentReported(IncidentId id, IncidentType type, Location location,
                     Priority priority, int tick)
        : id_(id), type_(type), location_(location), priority_(priority), tick_(tick) {}

    std::string name() const override { return "IncidentReported"; }
    int occurredAtTick() const override { return tick_; }

    const IncidentId& incidentId() const { return id_; }
    IncidentType type() const { return type_; }
    const Location& location() const { return location_; }
    Priority priority() const { return priority_; }

private:
    IncidentId   id_;
    IncidentType type_;
    Location     location_;
    Priority     priority_;
    int          tick_;
};

} // namespace rescue::domain
