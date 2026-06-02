#pragma once
#include "domain/services/DispatchStrategy.hpp"

namespace rescue::domain {

// Concrete STRATEGY: send the first available unit found, ignoring distance.
// A naive baseline - useful to compare against NearestAvailable in reports,
// and a clear demonstration that strategies are interchangeable.
class FirstAvailableStrategy : public DispatchStrategy {
public:
    std::shared_ptr<RescueUnit> selectUnit(
        const Incident& /*incident*/,
        const std::vector<std::shared_ptr<RescueUnit>>& candidates) const override {
        return candidates.empty() ? nullptr : candidates.front();
    }

    std::string name() const override { return "FirstAvailable"; }
};

} // namespace rescue::domain
