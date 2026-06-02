// ===========================================================================
// main.cpp  --  COMPOSITION ROOT
// ===========================================================================
// This is the ONLY place that knows about concrete classes from every layer.
// It builds the object graph (dependency injection by hand), wires the
// observers to the event bus, seeds the world, and runs the tick loop. Every
// other file depends only on interfaces - which is what makes the pieces
// swappable (different strategy, router, generator, view, storage...).
// ===========================================================================
#include "application/SimulationConfig.hpp"
#include "application/SimulationEngine.hpp"
#include "application/StatisticsCollector.hpp"
#include "application/events/EventBus.hpp"

#include "domain/services/FirstAvailableStrategy.hpp"
#include "domain/services/NearestAvailableStrategy.hpp"

#include "infrastructure/generation/RandomIncidentGenerator.hpp"
#include "infrastructure/persistence/InMemoryIncidentRepository.hpp"
#include "infrastructure/persistence/InMemoryRescueUnitRepository.hpp"
#include "infrastructure/routing/StraightLineRouting.hpp"

#include "presentation/ConsoleView.hpp"

#include <iostream>
#include <memory>

namespace {

using namespace rescue;

// Create the initial fleet of rescue units (2 of each type) and store them.
// Stations are spread around the map so distance-based dispatch is meaningful.
void seedFleet(infrastructure::InMemoryRescueUnitRepository& units) {
    using domain::Location;
    using domain::RescueUnit;
    using domain::UnitId;
    using domain::UnitType;

    auto add = [&units](int id, UnitType type, int x, int y) {
        units.save(std::make_shared<RescueUnit>(UnitId(id), type, Location(x, y)));
    };

    add(1, UnitType::FireBrigade,  2,  2);
    add(2, UnitType::FireBrigade, 17,  9);
    add(3, UnitType::Ambulance,    2,  9);
    add(4, UnitType::Ambulance,   17,  2);
    add(5, UnitType::Police,       9,  5);
    add(6, UnitType::Police,       9, 10);
}

} // namespace

int main() {
    using namespace rescue;

    application::SimulationConfig config; // sensible defaults (see header)

    // ---- Infrastructure (concrete adapters) --------------------------------
    infrastructure::InMemoryIncidentRepository   incidents;
    infrastructure::InMemoryRescueUnitRepository units;
    infrastructure::StraightLineRouting          routing(/*cellsPerTick=*/3.0);
    infrastructure::RandomIncidentGenerator      generator(
        config.mapWidth, config.mapHeight, config.seed);

    // ---- Domain policy: SWAP THIS LINE to change dispatch behaviour --------
    domain::NearestAvailableStrategy strategy;
    // domain::FirstAvailableStrategy strategy;   // <- naive baseline alternative

    // ---- Observers wired to the event bus ----------------------------------
    application::EventBus            bus;
    application::StatisticsCollector stats;
    presentation::ConsoleView        view(config.mapWidth, config.mapHeight);
    bus.subscribe(&stats);
    bus.subscribe(&view);

    // ---- Initial world state -----------------------------------------------
    seedFleet(units);

    // ---- The engine sequences the domain; it talks only to interfaces ------
    application::SimulationEngine engine(
        incidents, units, strategy, generator, routing, bus);

    std::cout << "Emergency Rescue Simulation\n"
              << "Map " << config.mapWidth << "x" << config.mapHeight
              << " | ticks " << config.totalTicks
              << " | strategy " << strategy.name()
              << " | seed " << config.seed << "\n";

    // ---- Main loop: one tick == one simulation step ------------------------
    for (int i = 0; i < config.totalTicks; ++i) {
        engine.tick();
        view.renderMap(engine.currentTick(), incidents.findAll(), units.findAll());
    }

    // ---- End-of-run report --------------------------------------------------
    view.renderStatistics(stats);
    view.renderCommandLog(engine.commands());

    return 0;
}
