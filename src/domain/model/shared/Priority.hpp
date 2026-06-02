#pragma once
#include <string>

namespace rescue::domain {

// ---------------------------------------------------------------------------
// Priority (DDD Value Object, expressed as an enum)
// ---------------------------------------------------------------------------
// Higher underlying value == more urgent. Because the values are ordered we can
// feed incidents straight into a std::priority_queue in the dispatch phase
// (the "kolejka priorytetowa" required by the spec).
// ---------------------------------------------------------------------------
enum class Priority : int {
    Low      = 1,
    Medium   = 2,
    High     = 3,
    Critical = 4
};

inline std::string toString(Priority p) {
    switch (p) {
        case Priority::Low:      return "LOW";
        case Priority::Medium:   return "MEDIUM";
        case Priority::High:     return "HIGH";
        case Priority::Critical: return "CRITICAL";
    }
    return "UNKNOWN";
}

} // namespace rescue::domain
