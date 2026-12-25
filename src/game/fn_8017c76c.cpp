

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A6D4; // 0.0f
extern const float lbl_8027A6D8; // 1e-7f
extern const float lbl_8027A6DC; // 1e6f

float x_atan2__Fff(float y, float x);
float x_sqrt__Ff(float x);
float x_1oversqrt__Ff(float x);

static inline void Zero(vector3& v, float f) {
    v.z = f;
    v.y = f;
    v.x = f;
}

}

void CPlayerObject::GrabWall(const CCollision& col) {
    radian3 rot = m_rotation.Angles();

    if (m_physics == 0)
        AddPhysics();
    float zero = lbl_8027A6D4;
    Zero(*(&m_physics->m_velocity), zero);

    unknown2584 = ForwardInWorld();
    unknown2584.y = zero;

    vector3* normal = &unknown2596;
    const vector3* colNorm = &col.m_contact.m_normal;
    *normal = *colNorm;

    rot.y = x_atan2__Fff(colNorm->x, colNorm->z);
    float len = x_sqrt__Ff(normal->x * normal->x + normal->z * normal->z);
    rot.x = -x_atan2__Fff(normal->y, len);
    SetRotations(rot);

    unknown2596.y = zero;

    float inv = 0.0f;
    float x = normal->x;
    float y = normal->y;
    float z = normal->z;
    float t = x * x;
    t += y * y;
    float sq = t + z * z;
    float eps = lbl_8027A6D8;
    if (sq >= eps) {
        inv = x_1oversqrt__Ff(sq);
        normal->x *= inv;
        normal->y *= inv;
        normal->z *= inv;
    } else {
        float scale = lbl_8027A6DC;
        float sx = x * scale;
        float sy = y * scale;
        float sz = z * scale;
        float sq2 = sx * sx + sy * sy + sz * sz;
        if (sq2 >= eps) {
            inv = x_1oversqrt__Ff(sq2);
            normal->x = sx * inv;
            normal->y = sy * inv;
            normal->z = sz * inv;
        }
    }

    SetMode(82);
}
