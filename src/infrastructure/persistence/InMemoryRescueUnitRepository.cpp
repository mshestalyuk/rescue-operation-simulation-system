#include "infrastructure/persistence/InMemoryRescueUnitRepository.hpp"

namespace rescue::infrastructure {

using domain::RescueUnit;
using domain::UnitId;
using domain::UnitType;

void InMemoryRescueUnitRepository::save(const std::shared_ptr<RescueUnit>& unit) {
    store_[unit->id().value()] = unit;
}

std::shared_ptr<RescueUnit> InMemoryRescueUnitRepository::findById(const UnitId& id) const {
    auto it = store_.find(id.value());
    return it == store_.end() ? nullptr : it->second;
}

std::vector<std::shared_ptr<RescueUnit>> InMemoryRescueUnitRepository::findAll() const {
    std::vector<std::shared_ptr<RescueUnit>> result;
    result.reserve(store_.size());
    for (const auto& [id, unit] : store_) {
        result.push_back(unit);
    }
    return result;
}

std::vector<std::shared_ptr<RescueUnit>> InMemoryRescueUnitRepository::findAvailableByType(
    UnitType type) const {
    std::vector<std::shared_ptr<RescueUnit>> result;
    for (const auto& [id, unit] : store_) {
        if (unit->type() == type && unit->isAvailable()) {
            result.push_back(unit);
        }
    }
    return result;
}

} // namespace rescue::infrastructure
