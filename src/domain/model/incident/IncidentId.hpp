#pragma once
#include <string>

namespace rescue::domain {

// ---------------------------------------------------------------------------
// IncidentId (DDD Value Object - a strongly typed identifier)
// ---------------------------------------------------------------------------
// Wrapping the raw int in its own type means you can never accidentally pass a
// UnitId where an IncidentId is expected. The compiler protects you.
// ---------------------------------------------------------------------------
class IncidentId {
public:
    IncidentId() = default;
    explicit IncidentId(int value) : value_(value) {}

    int value() const { return value_; }

    bool operator==(const IncidentId& o) const { return value_ == o.value_; }
    bool operator!=(const IncidentId& o) const { return value_ != o.value_; }
    bool operator<(const IncidentId& o) const { return value_ < o.value_; }

    std::string toString() const { return "INC-" + std::to_string(value_); }

private:
    int value_ = 0;
};

} // namespace rescue::domain
