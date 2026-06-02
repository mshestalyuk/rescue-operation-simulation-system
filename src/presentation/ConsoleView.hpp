#pragma once
#include "application/StatisticsCollector.hpp"
#include "application/commands/CommandDispatcher.hpp"
#include "application/events/IEventSubscriber.hpp"
#include "domain/model/incident/Incident.hpp"
#include "domain/model/unit/RescueUnit.hpp"

#include <memory>
#include <vector>

namespace rescue::presentation {

// ---------------------------------------------------------------------------
// ConsoleView (PRESENTATION layer)
// ---------------------------------------------------------------------------
// Two responsibilities, both pure output:
//
//   * As an OBSERVER (handle): print a one-line entry to a live event log as
//     each domain event is published. It is wired to the EventBus in main, so
//     it needs no direct knowledge of the engine.
//
//   * As a renderer (renderMap / renderStatistics / renderCommandLog): draw the
//     ASCII city map and the end-of-run report on demand.
//
// Keeping ALL console formatting here means the rest of the system has no I/O
// in it - you could drop in an SFML/SDL view (the spec's optional GUI) by
// writing another class with the same role and swapping it in main.
// ---------------------------------------------------------------------------
class ConsoleView : public application::IEventSubscriber {
public:
    ConsoleView(int mapWidth, int mapHeight);

    // OBSERVER hook: react to every published domain event.
    void handle(const domain::DomainEvent& event) override;

    // Draw the grid for the current tick.
    void renderMap(int tick,
                   const std::vector<std::shared_ptr<domain::Incident>>& incidents,
                   const std::vector<std::shared_ptr<domain::RescueUnit>>& units) const;

    // End-of-run report pieces.
    void renderStatistics(const application::StatisticsCollector& stats) const;
    void renderCommandLog(const application::CommandDispatcher& commands) const;

private:
    int width_;
    int height_;
};

} // namespace rescue::presentation
