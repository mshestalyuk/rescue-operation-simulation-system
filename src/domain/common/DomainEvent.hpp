#pragma once
#include <string>

namespace rescue::domain {

// ---------------------------------------------------------------------------
// DomainEvent (DDD tactical building block)
// ---------------------------------------------------------------------------
// A Domain Event records "something interesting that happened in the domain".
// Events are immutable facts about the past (e.g. "an incident was reported").
//
// In this project the Domain Events are the messages that drive the OBSERVER
// pattern: the simulation publishes them, and observers (statistics, console
// view, ...) react. Concrete events live in domain/events/.
//
// Every event is polymorphic so it can be passed around as `const DomainEvent&`
// and identified at runtime via dynamic_cast in the subscribers.
// ---------------------------------------------------------------------------
class DomainEvent {
public:
    virtual ~DomainEvent() = default;

    // Human-readable name, used for logging / display.
    virtual std::string name() const = 0;

    // The simulation tick on which the event happened.
    virtual int occurredAtTick() const = 0;
};

} // namespace rescue::domain
