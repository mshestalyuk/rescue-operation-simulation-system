#include "application/StatisticsCollector.hpp"

#include "domain/events/IncidentReported.hpp"
#include "domain/events/IncidentResolved.hpp"

namespace rescue::application {

void StatisticsCollector::handle(const domain::DomainEvent& event) {
    // The OBSERVER identifies the events it cares about via dynamic_cast and
    // simply ignores everything else.
    if (dynamic_cast<const domain::IncidentReported*>(&event) != nullptr) {
        ++reported_;
    } else if (auto* resolved = dynamic_cast<const domain::IncidentResolved*>(&event)) {
        ++resolved_;
        sumResponseTicks_ += resolved->responseTicks();
        sumResolutionTicks_ += resolved->totalTicks();
    }
}

double StatisticsCollector::averageResponseTicks() const {
    return resolved_ == 0 ? 0.0
                          : static_cast<double>(sumResponseTicks_) / resolved_;
}

double StatisticsCollector::averageResolutionTicks() const {
    return resolved_ == 0 ? 0.0
                          : static_cast<double>(sumResolutionTicks_) / resolved_;
}

} // namespace rescue::application
