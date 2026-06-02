#pragma once
#include "domain/model/incident/Incident.hpp"

#include <memory>
#include <vector>

namespace rescue::domain {

// ---------------------------------------------------------------------------
// IncidentGenerator (domain service interface)
// ---------------------------------------------------------------------------
// Models "the world throwing crises at us". Each tick the engine asks the
// generator what (if anything) just happened. Keeping this behind an interface
// lets us swap a random generator for a scripted/scenario generator (e.g. for
// reproducible tests or training exercises) without changing the engine.
// ---------------------------------------------------------------------------
class IncidentGenerator {
public:
    virtual ~IncidentGenerator() = default;

    // Return zero or more brand-new incidents that occur on the given tick.
    virtual std::vector<std::shared_ptr<Incident>> generateForTick(int tick) = 0;
};

} // namespace rescue::domain
