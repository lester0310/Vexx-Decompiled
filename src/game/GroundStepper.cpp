// Vexx (GJXP51) - CGroundStepper: how an actor steps over small heights
// INFERRED: the file name, from the class.
// Range: 0x80102330 - 0x801023BC (140 bytes, 2 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const float lbl_8026C250; // 0.0
extern const float lbl_8026C254; // 70 degrees
float x_cos__Ff(float);
}

CGroundStepper::CGroundStepper() : m_isUsed(0) {
    m_up = lbl_8026C250;
    m_down = lbl_8026C250;
    m_height = lbl_8026C250;
    SetMaxStepSlope(lbl_8026C254);
}

void CGroundStepper::SetMaxStepSlope(float angle) {
    m_slope = angle;
    m_slopeCosine = x_cos__Ff(angle);
}
