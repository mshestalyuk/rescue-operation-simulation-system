#pragma once
#include "domain/services/DispatchStrategy.hpp"

namespace rescue::domain {

// Concrete STRATEGY: send the geographically closest available unit.
// This is the "sensible default" dispatcher policy.
class NearestAvailableStrategy : public DispatchStrategy {
public:
    std::shared_ptr<RescueUnit> selectUnit(
        const Incident& incident,
        const std::vector<std::shared_ptr<RescueUnit>>& candidates) const override {

        std::shared_ptr<RescueUnit> best = nullptr;
        double bestDistance = 0.0;

        for (const auto& unit : candidates) {
            const double d = unit->location().distanceTo(incident.location());
            if (best == nullptr || d < bestDistance) {
                best = unit;
                bestDistance = d;
            }
        }
        return best; // nullptr if candidates was empty
    }

    std::string name() const override { return "NearestAvailable"; }
};

} // namespace rescue::domain
