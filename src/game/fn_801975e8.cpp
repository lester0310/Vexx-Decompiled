#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CEB0;

}

void CPlayerObject::UpdateInhibitorBreakValue(float step, int) {
    char pad[5];
    (void)pad;
    if (m_carried == 0 && TestForJoystickDirectionSnap() != 0) {
        float z = lbl_8027CEB0;
        m_inhibitorBreakValue = m_inhibitorBreakValue + m_parameters.fBreakIncrease;
        m_inhibitorDecayTime = z;
    } else {
        float val = m_inhibitorDecayTime + step;
        m_inhibitorDecayTime = val;
        if (val > m_parameters.fBreakDecreaseTimeout) {
            float sub = m_inhibitorBreakValue - m_parameters.fBreakDecrease;
            m_inhibitorBreakValue = sub;
            float z = lbl_8027CEB0;
            float clamped = z;
            if (sub >= z) clamped = sub;
            m_inhibitorBreakValue = clamped;
            m_inhibitorDecayTime = z;
        }
    }
}
