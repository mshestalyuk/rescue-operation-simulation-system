#pragma once
#include "domain/repositories/RescueUnitRepository.hpp"

#include <map>

namespace rescue::infrastructure {

// In-memory implementation of the RescueUnitRepository port. See
// InMemoryIncidentRepository for notes on the shared_ptr storage approach.
class InMemoryRescueUnitRepository : public domain::RescueUnitRepository {
public:
    void save(const std::shared_ptr<domain::RescueUnit>& unit) override;
    std::shared_ptr<domain::RescueUnit> findById(const domain::UnitId& id) const override;
    std::vector<std::shared_ptr<domain::RescueUnit>> findAll() const override;
    std::vector<std::shared_ptr<domain::RescueUnit>> findAvailableByType(
        domain::UnitType type) const override;

private:
    std::map<int, std::shared_ptr<domain::RescueUnit>> store_;
};

} // namespace rescue::infrastructure
