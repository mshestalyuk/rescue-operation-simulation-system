#pragma once
#include "domain/model/incident/Incident.hpp"
#include "domain/model/incident/IncidentId.hpp"

#include <memory>
#include <vector>

namespace rescue::domain {

// ---------------------------------------------------------------------------
// IncidentRepository (DDD REPOSITORY - interface only)
// ---------------------------------------------------------------------------
// A Repository gives the illusion of an in-memory collection of aggregates,
// hiding HOW they are stored. The domain depends only on this interface; the
// concrete store (in-memory now, a database later) lives in infrastructure.
// This is the Dependency Inversion Principle: high-level policy does not depend
// on low-level details.
// ---------------------------------------------------------------------------
class IncidentRepository {
public:
    virtual ~IncidentRepository() = default;

    virtual void save(const std::shared_ptr<Incident>& incident) = 0;
    virtual std::shared_ptr<Incident> findById(const IncidentId& id) const = 0;
    virtual std::vector<std::shared_ptr<Incident>> findAll() const = 0;

    // Everything not yet resolved (Reported / Dispatched / InProgress).
    virtual std::vector<std::shared_ptr<Incident>> findActive() const = 0;
};

} // namespace rescue::domain
