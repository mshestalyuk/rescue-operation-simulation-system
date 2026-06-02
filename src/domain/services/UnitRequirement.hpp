#pragma once
#include "domain/model/incident/IncidentType.hpp"
#include "domain/model/unit/UnitType.hpp"

namespace rescue::domain {

// ---------------------------------------------------------------------------
// Domain rule: which kind of unit is primarily needed for each incident type.
//
// This is deliberately SIMPLIFIED to a single required type per incident so the
// simulation has a clear, runnable dispatch rule (and so every unit type gets
// exercised in the demo):
//
//     Fire     -> Fire brigade
//     Accident -> Ambulance
//     Flood    -> Police        (evacuation / road closure / crowd control)
//
// >>> EXTENSION POINT <<<
// A realistic model would return a *set* of requirements - e.g. an accident
// needs BOTH an ambulance AND police, a flood needs fire + police + medical.
// Change the return type to std::vector<UnitType> and have the dispatch phase
// satisfy each requirement; nothing else in the architecture needs to move.
// ---------------------------------------------------------------------------
inline UnitType requiredUnitTypeFor(IncidentType type) {
    switch (type) {
        case IncidentType::Fire:     return UnitType::FireBrigade;
        case IncidentType::Accident: return UnitType::Ambulance;
        case IncidentType::Flood:    return UnitType::Police;
    }
    return UnitType::FireBrigade;
}

} // namespace rescue::domain
