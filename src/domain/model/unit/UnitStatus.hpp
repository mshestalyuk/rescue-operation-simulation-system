#pragma once
#include <string>

namespace rescue::domain {

// ---------------------------------------------------------------------------
// Lifecycle of a RescueUnit:
//
//   Available --(dispatched)--> EnRoute --(arrives)--> OnScene
//        ^                                                 |
//        +----------------(released after resolve)---------+
//
// The RescueUnit aggregate enforces these transitions (see RescueUnit.hpp).
// ---------------------------------------------------------------------------
enum class UnitStatus {
    Available,  // at station, free to be dispatched
    EnRoute,    // travelling to an incident
    OnScene     // working at an incident
};

inline std::string toString(UnitStatus s) {
    switch (s) {
        case UnitStatus::Available: return "AVAILABLE";
        case UnitStatus::EnRoute:   return "EN_ROUTE";
        case UnitStatus::OnScene:   return "ON_SCENE";
    }
    return "UNKNOWN";
}

} // namespace rescue::domain
