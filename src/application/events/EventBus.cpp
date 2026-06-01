#include "application/events/EventBus.hpp"

namespace rescue::application {

void EventBus::subscribe(IEventSubscriber* subscriber) {
    if (subscriber != nullptr) {
        subscribers_.push_back(subscriber);
    }
}

void EventBus::publish(const domain::DomainEvent& event) const {
    for (auto* subscriber : subscribers_) {
        subscriber->handle(event);
    }
}

} // namespace rescue::application
