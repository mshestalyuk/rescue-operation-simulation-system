#include "infrastructure/persistence/InMemoryIncidentRepository.hpp"

namespace rescue::infrastructure {

using domain::Incident;
using domain::IncidentId;

void InMemoryIncidentRepository::save(const std::shared_ptr<Incident>& incident) {
    store_[incident->id().value()] = incident;
}

std::shared_ptr<Incident> InMemoryIncidentRepository::findById(const IncidentId& id) const {
    auto it = store_.find(id.value());
    return it == store_.end() ? nullptr : it->second;
}

std::vector<std::shared_ptr<Incident>> InMemoryIncidentRepository::findAll() const {
    std::vector<std::shared_ptr<Incident>> result;
    result.reserve(store_.size());
    for (const auto& [id, incident] : store_) {
        result.push_back(incident);
    }
    return result;
}

std::vector<std::shared_ptr<Incident>> InMemoryIncidentRepository::findActive() const {
    std::vector<std::shared_ptr<Incident>> result;
    for (const auto& [id, incident] : store_) {
        if (!incident->isResolved()) {
            result.push_back(incident);
        }
    }
    return result;
}

} // namespace rescue::infrastructure
