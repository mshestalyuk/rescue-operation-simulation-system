#pragma once
#include "application/commands/CommandDispatcher.hpp"
#include "application/events/EventBus.hpp"
#include "domain/repositories/IncidentRepository.hpp"
#include "domain/repositories/RescueUnitRepository.hpp"
#include "domain/services/DispatchStrategy.hpp"
#include "domain/services/IncidentGenerator.hpp"
#include "domain/services/RoutingService.hpp"

namespace rescue::application {

// ===========================================================================
// SimulationEngine (APPLICATION SERVICE / use-case orchestrator)
// ===========================================================================
// This is the conductor. It owns no business rules of its own - those live in
// the aggregates and domain services - it just sequences them. One call to
// tick() advances the whole world by one step, in four ordered phases:
//
//   1. generation  - the world produces new incidents
//   2. movement    - en-route units travel; arrivals start handling
//   3. resolution  - on-scene units do work; finished incidents close & free units
//   4. dispatch    - outstanding incidents get a unit (Strategy + Command + PQ)
//
// Dispatch runs LAST so that units freed in phase 3 can be re-used immediately,
// and so that a unit dispatched this tick only starts travelling next tick
// (which keeps response-time accounting correct).
//
// Everything it needs is injected through the constructor (dependency
// injection): the engine talks to interfaces, never to concrete classes.
// ===========================================================================
class SimulationEngine {
public:
    SimulationEngine(domain::IncidentRepository& incidents,
                     domain::RescueUnitRepository& units,
                     const domain::DispatchStrategy& strategy,
                     domain::IncidentGenerator& generator,
                     const domain::RoutingService& routing,
                     EventBus& bus);

    // Advance the simulation by exactly one step.
    void tick();

    int currentTick() const { return currentTick_; }

    // Audit log of every dispatch command executed (Command pattern payoff).
    const CommandDispatcher& commands() const { return commandDispatcher_; }

private:
    void generationPhase();
    void movementPhase();
    void resolutionPhase();
    void dispatchPhase();

    domain::IncidentRepository&     incidents_;
    domain::RescueUnitRepository&   units_;
    const domain::DispatchStrategy& strategy_;
    domain::IncidentGenerator&      generator_;
    const domain::RoutingService&   routing_;
    EventBus&                       bus_;

    CommandDispatcher commandDispatcher_;
    int               currentTick_ = 0;
};

} // namespace rescue::application
