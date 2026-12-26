// Vexx (GJXP51) - CGroundStepper: how an actor steps over small heights
// INFERRED: the file name, from the class.
// Range: 0x80102330 - 0x801023BC (140 bytes, 2 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const float lbl_8026C250; // 0.0
extern const float lbl_8026C254; // 70 degrees
float x_cos__Ff(float);
}

class CGroundStepper : public CGameClassAllocator {
public:
    CGroundStepper();
    void SetMaxStepSlope(float angle);

private:
    int m_state;          // 4
    float m_values[3];    // 8
    float m_slope;        // 20
    float m_slopeCosine;  // 24
};

CGroundStepper::CGroundStepper() : m_state(0) {
    m_values[0] = lbl_8026C250;
    m_values[1] = lbl_8026C250;
    m_values[2] = lbl_8026C250;
    SetMaxStepSlope(lbl_8026C254);
}

void CGroundStepper::SetMaxStepSlope(float angle) {
    m_slope = angle;
    m_slopeCosine = x_cos__Ff(angle);
}
