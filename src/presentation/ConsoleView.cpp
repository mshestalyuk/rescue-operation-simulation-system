#include "presentation/ConsoleView.hpp"

#include "domain/events/IncidentReported.hpp"
#include "domain/events/IncidentResolved.hpp"
#include "domain/events/UnitArrivedOnScene.hpp"
#include "domain/events/UnitDispatched.hpp"

#include <iomanip>
#include <iostream>
#include <string>

namespace rescue::presentation {

using namespace rescue::domain;

ConsoleView::ConsoleView(int mapWidth, int mapHeight)
    : width_(mapWidth), height_(mapHeight) {}

// --- OBSERVER: one log line per event ---------------------------------------
void ConsoleView::handle(const DomainEvent& event) {
    const std::string prefix = "  . [t=" + std::to_string(event.occurredAtTick()) + "] ";

    if (auto* e = dynamic_cast<const IncidentReported*>(&event)) {
        std::cout << prefix << "REPORTED   " << e->incidentId().toString() << " "
                  << toString(e->type()) << " at " << e->location().toString()
                  << " [" << toString(e->priority()) << "]\n";
    } else if (auto* e = dynamic_cast<const UnitDispatched*>(&event)) {
        std::cout << prefix << "DISPATCHED " << e->unitId().toString() << " ("
                  << toString(e->unitType()) << ") -> " << e->incidentId().toString()
                  << ", ETA " << e->travelTicks() << "t\n";
    } else if (auto* e = dynamic_cast<const UnitArrivedOnScene*>(&event)) {
        std::cout << prefix << "ARRIVED    " << e->unitId().toString() << " at "
                  << e->incidentId().toString() << " (response " << e->responseTicks()
                  << "t)\n";
    } else if (auto* e = dynamic_cast<const IncidentResolved*>(&event)) {
        std::cout << prefix << "RESOLVED   " << e->incidentId().toString() << " "
                  << toString(e->type()) << " (total " << e->totalTicks() << "t)\n";
    }
}

// --- ASCII city map ---------------------------------------------------------
void ConsoleView::renderMap(
    int tick,
    const std::vector<std::shared_ptr<Incident>>& incidents,
    const std::vector<std::shared_ptr<RescueUnit>>& units) const {

    auto inBounds = [this](const Location& l) {
        return l.x() >= 0 && l.x() < width_ && l.y() >= 0 && l.y() < height_;
    };

    std::vector<std::string> grid(height_, std::string(width_, '.'));

    // Units first...
    int available = 0;
    for (const auto& u : units) {
        if (u->isAvailable()) {
            ++available;
        }
        if (inBounds(u->location())) {
            grid[u->location().y()][u->location().x()] = glyph(u->type());
        }
    }
    // ...active incidents drawn on top so the "action" is always visible.
    int active = 0;
    for (const auto& inc : incidents) {
        if (inc->isResolved()) {
            continue;
        }
        ++active;
        if (inBounds(inc->location())) {
            grid[inc->location().y()][inc->location().x()] = glyph(inc->type());
        }
    }

    std::cout << "\n=== TICK " << tick << " ===  active incidents: " << active
              << " | units available: " << available << "/" << units.size() << "\n";

    std::cout << '+' << std::string(width_, '-') << "+\n";
    for (const auto& row : grid) {
        std::cout << '|' << row << "|\n";
    }
    std::cout << '+' << std::string(width_, '-') << "+\n";
    std::cout << "Legend: F=fire A=accident W=flood  |  f=fire-brigade "
                 "a=ambulance p=police\n";
}

// --- end-of-run statistics --------------------------------------------------
void ConsoleView::renderStatistics(const application::StatisticsCollector& stats) const {
    std::cout << "\n========== SIMULATION SUMMARY ==========\n";
    std::cout << "Incidents reported  : " << stats.totalReported() << "\n";
    std::cout << "Incidents resolved  : " << stats.totalResolved() << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Avg response time   : " << stats.averageResponseTicks() << " ticks\n";
    std::cout << "Avg resolution time : " << stats.averageResolutionTicks() << " ticks\n";
}

// --- end-of-run command log (Command pattern audit trail) -------------------
void ConsoleView::renderCommandLog(const application::CommandDispatcher& commands) const {
    const auto& history = commands.history();
    std::cout << "\n========== DISPATCH LOG (" << history.size()
              << " commands) ==========\n";
    int n = 1;
    for (const auto& entry : history) {
        std::cout << std::setw(3) << n++ << ". " << entry << "\n";
    }
}

} // namespace rescue::presentation
