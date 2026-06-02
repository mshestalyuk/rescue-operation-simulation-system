#pragma once
#include "domain/model/unit/RescueUnit.hpp"
#include "domain/model/unit/UnitId.hpp"
#include "domain/model/unit/UnitType.hpp"

#include <memory>
#include <vector>

namespace rescue::domain {

// RescueUnitRepository (DDD REPOSITORY - interface only). See
// IncidentRepository for the rationale.
class RescueUnitRepository {
public:
    virtual ~RescueUnitRepository() = default;

    virtual void save(const std::shared_ptr<RescueUnit>& unit) = 0;
    virtual std::shared_ptr<RescueUnit> findById(const UnitId& id) const = 0;
    virtual std::vector<std::shared_ptr<RescueUnit>> findAll() const = 0;

    // Available units of a given type - the candidate pool handed to a
    // DispatchStrategy.
    virtual std::vector<std::shared_ptr<RescueUnit>> findAvailableByType(UnitType type) const = 0;
};

} // namespace rescue::domain
