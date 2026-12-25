// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF58;
extern const float lbl_8027CF5C;
float x_ModAngle__Ff(float);

}

void CPlayerObject::AdvanceSwimBob(float dt) {
    float angle = dt * lbl_8027CF58 * lbl_8027CF5C + m_swimBobAngle;
    m_swimBobAngle = angle;
    m_swimBobAngle = x_ModAngle__Ff(angle);
}
