#include "game/player.hpp"

extern "C" void FloatBlend__FffRffi(float*, int, float, float, float);
extern "C" const float lbl_8027A598;
extern "C" const float lbl_8026D6B8;
extern "C" const float lbl_8027A59C;

void CPlayerObject::Bank(float magnitude, float smoothing, float elapsed) {
    float target = lbl_8027A598;
    if (m_yawStep != lbl_8027A598)
    {
        CBasicPhysics* physics = m_physics;
        const vector3* v = physics != 0 ? &physics->m_velocity : &CActor::m_ZeroVector;
        if (v->x * v->x + v->y * v->y + v->z * v->z != lbl_8027A598)
            target = m_yawStep < lbl_8027A598
                ? -magnitude : magnitude;
    }
    float* roll = &unknown2084;
    FloatBlend__FffRffi(roll, static_cast<int>(elapsed / lbl_8026D6B8),
                *roll, target, smoothing);
    m_oldParts |= 2;
    m_rotation.EditAngles().z = *roll * lbl_8027A59C;
}
