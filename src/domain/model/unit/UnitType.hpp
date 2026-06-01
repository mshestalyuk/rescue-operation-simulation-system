#pragma once
#include <string>

namespace rescue::domain {

// Kinds of rescue units. (PL: straż pożarna / pogotowie / policja)
enum class UnitType {
    FireBrigade,  // straż pożarna
    Ambulance,    // pogotowie
    Police        // policja
};

inline std::string toString(UnitType t) {
    switch (t) {
        case UnitType::FireBrigade: return "FIRE_BRIGADE";
        case UnitType::Ambulance:   return "AMBULANCE";
        case UnitType::Police:      return "POLICE";
    }
    return "UNKNOWN";
}

// Single-character glyph used by the console map renderer.
inline char glyph(UnitType t) {
    switch (t) {
        case UnitType::FireBrigade: return 'f';
        case UnitType::Ambulance:   return 'a';
        case UnitType::Police:      return 'p';
    }
    return '?';
}

} // namespace rescue::domain
