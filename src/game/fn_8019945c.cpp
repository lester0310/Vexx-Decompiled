

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CFAC;
float x_sqrt__Ff(float);

}

void CPlayerObject::SetVelocityOverride(const vector3& vec, float time, int kind) {
    m_velocityOverrideTime = time;
    vector3* dst = &m_velocityOverride;
    *dst = vec;
    m_velocityOverrideKind = kind;
    if (kind != 0) {
        float x = dst->x;
        float y = dst->y;
        float z = dst->z;
        float len = x_sqrt__Ff(x * x + y * y + z * z);
        m_velocityOverrideDeceleration = len / m_velocityOverrideTime;
    } else {
        m_velocityOverrideDeceleration = lbl_8027CFAC;
    }
}
