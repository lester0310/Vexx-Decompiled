

#include "game/player.hpp"

extern "C" {
extern const float lbl_80279F90;
extern const float lbl_80279F94;
extern const float lbl_80279F98;
float x_1oversqrt__Ff(float);

}

void CPlayerObject::CalculateUnitForwardAlongGround(int useFacing, const vector3& n) {
    vector3* normal;
    if (useFacing) {
        const vector3* facing = &m_heading;
        if (facing->x * facing->x + facing->y * facing->y + facing->z * facing->z == lbl_80279F90) goto fallback;
        vector3* dst = &m_moveDirection;
        *dst = *facing;
        normal = dst;
    } else {
    fallback:
        vector3* dst = &m_moveDirection;
        *dst = n.Cross(RightwardInWorld());
        normal = dst;
    }

    float inv = 0.0f;
    float x = m_moveDirection.x;
    float y = normal->y;
    float z = normal->z;
    float sq = x * x + y * y + z * z;
    float eps = lbl_80279F94;
    if (sq >= eps) {
        inv = x_1oversqrt__Ff(sq);
        m_moveDirection.x *= inv;
        normal->y *= inv;
        normal->z *= inv;
    } else {
        float scale = lbl_80279F98;
        float sx = x * scale;
        float sy = y * scale;
        float sz = z * scale;
        float sq2 = sx * sx + sy * sy + sz * sz;
        if (sq2 >= eps) {
            inv = x_1oversqrt__Ff(sq2);
            m_moveDirection.x = sx * inv;
            normal->y = sy * inv;
            normal->z = sz * inv;
        }
    }
}
