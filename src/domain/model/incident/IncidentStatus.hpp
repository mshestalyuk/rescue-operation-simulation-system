#pragma once
#include <string>

namespace rescue::domain {

// ---------------------------------------------------------------------------
// Lifecycle of an Incident:
//
//   Reported --(unit assigned)--> Dispatched --(unit arrives)-->
//   InProgress --(work finished)--> Resolved
//
// The Incident aggregate enforces these transitions (see Incident.hpp).
// ---------------------------------------------------------------------------
enum class IncidentStatus {
    Reported,    // just happened, nobody assigned yet
    Dispatched,  // a unit is on the way
    InProgress,  // a unit is on scene, working
    Resolved     // done
};

inline std::string toString(IncidentStatus s) {
    switch (s) {
        case IncidentStatus::Reported:   return "REPORTED";
        case IncidentStatus::Dispatched: return "DISPATCHED";
        case IncidentStatus::InProgress: return "IN_PROGRESS";
        case IncidentStatus::Resolved:   return "RESOLVED";
    }
    return "UNKNOWN";
}

} // namespace rescue::domain
