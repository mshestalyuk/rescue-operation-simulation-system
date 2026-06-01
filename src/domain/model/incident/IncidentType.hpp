#pragma once
#include <string>

namespace rescue::domain {

// Kinds of crisis events the simulation can generate.
// (PL: pożar / wypadek drogowy / powódź)
enum class IncidentType {
    Fire,      // pożar
    Accident,  // wypadek drogowy
    Flood      // powódź / katastrofa naturalna
};

inline std::string toString(IncidentType t) {
    switch (t) {
        case IncidentType::Fire:     return "FIRE";
        case IncidentType::Accident: return "ACCIDENT";
        case IncidentType::Flood:    return "FLOOD";
    }
    return "UNKNOWN";
}

// Single-character glyph used by the console map renderer.
inline char glyph(IncidentType t) {
    switch (t) {
        case IncidentType::Fire:     return 'F';
        case IncidentType::Accident: return 'A';
        case IncidentType::Flood:    return 'W'; // Water
    }
    return '?';
}

} // namespace rescue::domain
