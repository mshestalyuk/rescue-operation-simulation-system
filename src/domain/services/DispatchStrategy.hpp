#pragma once
#include "domain/model/incident/Incident.hpp"
#include "domain/model/unit/RescueUnit.hpp"

#include <memory>
#include <vector>

namespace rescue::domain {

// ===========================================================================
// DispatchStrategy  --  STRATEGY PATTERN (required by the spec)
// ===========================================================================
// The decision "given this incident and these free units, which unit do we
// send?" is exactly the kind of policy that benefits from the Strategy pattern:
// we want to swap dispatch algorithms without touching the simulation engine.
//
// Concrete strategies (in this folder) implement different dispatcher policies.
// The engine holds a reference to a DispatchStrategy and never knows which
// concrete one it is using - that is the whole point.
// ===========================================================================
class DispatchStrategy {
public:
    virtual ~DispatchStrategy() = default;

    // Choose one unit from `candidates` for `incident`, or return nullptr if
    // none is suitable. `candidates` are already filtered to the correct unit
    // type and known to be Available.
    virtual std::shared_ptr<RescueUnit> selectUnit(
        const Incident& incident,
        const std::vector<std::shared_ptr<RescueUnit>>& candidates) const = 0;

    // Name of the policy, for logging / reports.
    virtual std::string name() const = 0;
};

} // namespace rescue::domain
