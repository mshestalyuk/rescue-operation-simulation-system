#include "application/SimulationEngine.hpp"

#include "application/commands/DispatchUnitCommand.hpp"
#include "domain/events/IncidentReported.hpp"
#include "domain/events/IncidentResolved.hpp"
#include "domain/events/UnitArrivedOnScene.hpp"
#include "domain/services/UnitRequirement.hpp"

#include <functional>
#include <queue>
#include <vector>

namespace rescue::application {

using namespace rescue::domain;

SimulationEngine::SimulationEngine(IncidentRepository& incidents,
                                   RescueUnitRepository& units,
                                   const DispatchStrategy& strategy,
                                   IncidentGenerator& generator,
                                   const RoutingService& routing,
                                   EventBus& bus)
    : incidents_(incidents),
      units_(units),
      strategy_(strategy),
      generator_(generator),
      routing_(routing),
      bus_(bus) {}

void SimulationEngine::tick() {
    ++currentTick_;
    generationPhase();
    movementPhase();
    resolutionPhase();
    dispatchPhase();
}

void SimulationEngine::generationPhase() {
    for (auto& incident : generator_.generateForTick(currentTick_)) {
        incidents_.save(incident);
        bus_.publish(IncidentReported(incident->id(), incident->type(),
                                      incident->location(), incident->priority(),
                                      currentTick_));
    }
}

void SimulationEngine::movementPhase() {
    for (auto& unit : units_.findAll()) {
        if (unit->status() != UnitStatus::EnRoute) {
            continue;
        }
        unit->advanceTravel();
        if (!unit->hasArrived()) {
            continue;
        }

        unit->arrive();
        units_.save(unit);

        auto incidentId = unit->assignedIncident();
        if (!incidentId.has_value()) {
            continue;
        }
        auto incident = incidents_.findById(*incidentId);
        if (incident && incident->status() == IncidentStatus::Dispatched) {
            incident->beginHandling(currentTick_);
            incidents_.save(incident);
            bus_.publish(UnitArrivedOnScene(unit->id(), incident->id(),
                                            incident->responseTicks().value_or(0),
                                            currentTick_));
        }
    }
}

void SimulationEngine::resolutionPhase() {
    for (auto& incident : incidents_.findActive()) {
        if (incident->status() != IncidentStatus::InProgress) {
            continue;
        }
        incident->advanceWork();
        if (!incident->isWorkComplete()) {
            continue;
        }

        incident->resolve(currentTick_);
        incidents_.save(incident);

        // Free every unit that worked this incident.
        for (const auto& unitId : incident->assignedUnits()) {
            if (auto unit = units_.findById(unitId)) {
                unit->release();
                units_.save(unit);
            }
        }

        bus_.publish(IncidentResolved(incident->id(), incident->type(),
                                      incident->responseTicks().value_or(0),
                                      incident->totalTicks().value_or(0),
                                      currentTick_));
    }
}

void SimulationEngine::dispatchPhase() {
    // Order incidents that still need a unit by urgency, most urgent first.
    // This std::priority_queue is the "kolejka priorytetowa" from the spec.
    auto lessUrgent = [](const std::shared_ptr<Incident>& a,
                         const std::shared_ptr<Incident>& b) {
        return static_cast<int>(a->priority()) < static_cast<int>(b->priority());
    };
    std::priority_queue<std::shared_ptr<Incident>,
                        std::vector<std::shared_ptr<Incident>>,
                        decltype(lessUrgent)>
        queue(lessUrgent);

    for (auto& incident : incidents_.findActive()) {
        if (incident->needsUnit()) {
            queue.push(incident);
        }
    }

    while (!queue.empty()) {
        auto incident = queue.top();
        queue.pop();

        const UnitType required = requiredUnitTypeFor(incident->type());
        auto candidates = units_.findAvailableByType(required);

        // STRATEGY decides which candidate to send.
        auto chosen = strategy_.selectUnit(*incident, candidates);
        if (!chosen) {
            continue; // no unit free right now; retry next tick
        }

        // COMMAND performs the dispatch (and is logged by the dispatcher).
        DispatchUnitCommand command(chosen, incident, units_, incidents_,
                                    routing_, bus_, currentTick_);
        commandDispatcher_.dispatch(command);
    }
}

} // namespace rescue::application
