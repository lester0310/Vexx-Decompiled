

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027C1D0; // -1.39626f
extern const float lbl_8027C1D4; // 5.0f
extern const float lbl_8027C1D8; // 0.0f

float x_sqrt__Ff(float x);

}

void CPlayerObject::DiveFromWaterSurface() {
    SetMode(66);

    radian3 rot = m_rotation.Angles();
    rot.x = lbl_8027C1D0;
    SetRotations(rot);

    CBasicPhysics* physics = m_physics;
    physics->m_force += ForwardInWorld() * m_parameters.fMaxUnderwaterSwimForce;

    vector3 vec = ForwardInWorld();
    float targetLen = lbl_8027C1D4;
    float len = x_sqrt__Ff(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
    float zero = lbl_8027C1D8;
    if (len > zero)
        len = targetLen / len;
    else
        len = zero;
    vec.x *= len;
    vec.y *= len;
    vec.z *= len;
    if (m_physics == 0)
        AddPhysics();
    int* dst = reinterpret_cast<int*>(&m_physics->m_velocity);
    int vx = *(int*)&vec.x;
    int vy = *(int*)&vec.y;
    int vz = *(int*)&vec.z;
    dst[0] = vx;
    dst[1] = vy;
    dst[2] = vz;
}
