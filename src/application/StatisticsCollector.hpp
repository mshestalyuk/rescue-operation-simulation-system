#pragma once
#include "application/events/IEventSubscriber.hpp"

namespace rescue::application {

// ---------------------------------------------------------------------------
// StatisticsCollector (an OBSERVER / read-model)
// ---------------------------------------------------------------------------
// Subscribes to the EventBus and builds up the run statistics required by the
// spec (response time, effectiveness) purely from domain events. It never
// touches the aggregates directly - it only listens. Add more metrics by
// handling more event types here, with no change anywhere else.
// ---------------------------------------------------------------------------
class StatisticsCollector : public IEventSubscriber {
public:
    void handle(const domain::DomainEvent& event) override;

    int totalReported() const { return reported_; }
    int totalResolved() const { return resolved_; }

    // Averages over resolved incidents (0 if none resolved yet).
    double averageResponseTicks() const;
    double averageResolutionTicks() const;

private:
    int reported_ = 0;
    int resolved_ = 0;
    long long sumResponseTicks_ = 0;
    long long sumResolutionTicks_ = 0;
};

} // namespace rescue::application
