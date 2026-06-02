#pragma once
#include "domain/repositories/IncidentRepository.hpp"

#include <map>

namespace rescue::infrastructure {

// In-memory implementation of the IncidentRepository port. Aggregates are held
// as shared_ptr keyed by id, so changes made through their behaviour methods
// are visible to everyone holding the same pointer (no explicit reload needed).
// Swap this for a database-backed repository without touching the domain.
class InMemoryIncidentRepository : public domain::IncidentRepository {
public:
    void save(const std::shared_ptr<domain::Incident>& incident) override;
    std::shared_ptr<domain::Incident> findById(const domain::IncidentId& id) const override;
    std::vector<std::shared_ptr<domain::Incident>> findAll() const override;
    std::vector<std::shared_ptr<domain::Incident>> findActive() const override;

private:
    std::map<int, std::shared_ptr<domain::Incident>> store_;
};

} // namespace rescue::infrastructure
