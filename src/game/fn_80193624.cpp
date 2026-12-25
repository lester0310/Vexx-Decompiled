#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CCA8;
extern const float lbl_8027CCAC;
extern const float lbl_8027CCB0;
extern const float lbl_8027CCB4;
// The ABI passes current in f1 and the output pointer in r3.
void FloatBlend__FffRffi(float current, float* result, int steps, float target, float fraction);

}

void CPlayerObject::UpdateAirControlLockout(float elapsed) {
    const float* sentinel = &lbl_8027CCA8;
    float value = m_airControlLockoutTime;

    // Keep the sentinel test separate for ProDG register allocation.
    do {
        if (value == *sentinel)
            return;
    } while (0);

    if (value > lbl_8027CCAC) {
        float next = value - elapsed;
        m_airControlLockoutTime = next;
        if (next < lbl_8027CCAC) {
            next = lbl_8027CCAC;
            m_airControlLockoutTime = next;
        }
    }

    if (m_airControlLockoutTime <= lbl_8027CCAC)
        FloatBlend__FffRffi(m_airControl, &m_airControl, 1, lbl_8027CCB0, lbl_8027CCB4);
}
