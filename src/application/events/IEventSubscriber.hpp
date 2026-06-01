#pragma once
#include "domain/common/DomainEvent.hpp"

namespace rescue::application {

// ===========================================================================
// IEventSubscriber  --  the OBSERVER in the OBSERVER PATTERN (required)
// ===========================================================================
// Anything that wants to react to domain events implements this interface and
// registers with the EventBus. The publisher (EventBus) does not know or care
// what the subscribers do - statistics, console output, alerting, etc. are all
// added without changing the code that raises events.
// ===========================================================================
class IEventSubscriber {
public:
    virtual ~IEventSubscriber() = default;

    // React to one event. Implementations typically dynamic_cast the event to
    // the concrete type(s) they care about and ignore the rest.
    virtual void handle(const domain::DomainEvent& event) = 0;
};

} // namespace rescue::application
