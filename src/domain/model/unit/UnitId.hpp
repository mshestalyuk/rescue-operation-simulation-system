#pragma once
#include <string>

namespace rescue::domain {

// UnitId (DDD Value Object - strongly typed identifier). See IncidentId for the
// rationale: the type system stops you mixing unit and incident identifiers.
class UnitId {
public:
    UnitId() = default;
    explicit UnitId(int value) : value_(value) {}

    int value() const { return value_; }

    bool operator==(const UnitId& o) const { return value_ == o.value_; }
    bool operator!=(const UnitId& o) const { return value_ != o.value_; }
    bool operator<(const UnitId& o) const { return value_ < o.value_; }

    std::string toString() const { return "UNIT-" + std::to_string(value_); }

private:
    int value_ = 0;
};

} // namespace rescue::domain
