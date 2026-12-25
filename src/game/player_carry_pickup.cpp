

#include "game/player.hpp"

extern "C" {
extern float lbl_8027C190;
extern float lbl_8027C194;
extern float lbl_8027C198;
extern float fPLAYER_MIN_WALL_SLOPE_NORMAL_Y;

}

float CPlayerObject::RunningDownhill() const {
    float result = lbl_8027C190;
    CBasicPhysics* phys = m_physics;
    const vector3* src = phys != 0 ? &phys->m_velocity : &CActor::m_ZeroVector;
    vector3 v;
    vector3* vec = &v;
    *vec = *src;
    float zero = lbl_8027C190;

    v.y=zero;
    if (unknown2124 == 0) {
        return result;
    }

    float d = vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;
    if (d > lbl_8027C194) {
        float a = m_moveDirection.y;
        if (a < lbl_8027C198) {
            result = a;
            if (result < zero) {
                result = -result;
            }
            result = result / fPLAYER_MIN_WALL_SLOPE_NORMAL_Y;
        }
    }
    return result;
}
