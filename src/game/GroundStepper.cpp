// Vexx (GJXP51) - CGroundStepper: how an actor steps over small heights
// INFERRED: the file name, from the class.
// Range: 0x80102330 - 0x801023BC (140 bytes, 2 functions)
#include "game/actor_parts.hpp"

extern "C" {
float x_cos__Ff(float);
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026C208[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026C234[] = "OS HALTED in DebugHalt()\n";
}

CGroundStepper::CGroundStepper() : m_isUsed(0) {
    m_up = 0.0f;
    m_down = 0.0f;
    m_height = 0.0f;
    SetMaxStepSlope(1.2217305f);
}

void CGroundStepper::SetMaxStepSlope(float angle) {
    m_slope = angle;
    m_slopeCosine = x_cos__Ff(angle);
}
