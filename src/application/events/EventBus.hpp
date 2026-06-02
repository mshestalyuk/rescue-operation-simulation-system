#pragma once
#include "application/events/IEventSubscriber.hpp"
#include "domain/common/DomainEvent.hpp"

#include <vector>

namespace rescue::application {

// ===========================================================================
// EventBus  --  the SUBJECT / publisher of the OBSERVER PATTERN
// ===========================================================================
// Subscribers register once; thereafter every published event is delivered to
// all of them, in registration order. The bus does not own the subscribers
// (raw pointers): the composition root in main.cpp owns them and guarantees
// they outlive the bus.
// ===========================================================================
class EventBus {
public:
    void subscribe(IEventSubscriber* subscriber);
    void publish(const domain::DomainEvent& event) const;

private:
    std::vector<IEventSubscriber*> subscribers_;
};

} // namespace rescue::application
