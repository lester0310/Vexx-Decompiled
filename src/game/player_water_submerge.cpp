// Vexx (GJXP51) - 0x80178FF0 - 0x80179238 (size 0x248)
//
// Returns how far the actor is turned from the direction the pole faces.
// PS2 name: CPlayerObject::ComputeRelativeToPoleYaw(const CActor*) const
// Built with -mps-float. Owns .rodata 0x8027A5E8-0x8027A5F0, so the float
// constants must stay literals.

#include "game/player.hpp"

extern "C" {
float x_sqrt__Ff(float);
float x_atan2__Fff(float y, float x);
}

extern "C" {
void __ct__10quaternionFRC7radian3(quaternion*, const vector3&);
}

static inline vector3 Cross(const vector3& v_, const vector3& v) { return vector3(v_.y * v.z - v_.z * v.y, v_.z * v.x - v_.x * v.z, v_.x * v.y - v_.y * v.x); }

static inline vector3 Rotate(const quaternion& q, const vector3& v) {
    vector3 axis(q.x, q.y, q.z);
    vector3 uv, uuv;
    uv = Cross(axis, v);
    uuv = Cross(axis, uv);
    uv *= 2.0f * q.w;
    uuv *= 2.0f;
    axis = v + uv;
    axis += uuv;
    return axis;
}

static inline float Yaw(const vector3& v) { return x_atan2__Fff(v.x, v.z); }
static inline float Yaw(const quaternion& q) { return Yaw(Rotate(q, vector3(0.0f, 0.0f, 1.0f))); }

static inline quaternion Orientation(const CActor* actor) {
    if (actor->m_rotation.m_isQuaternion) {
        return actor->m_rotation.m_quaternion;
    }
    return quaternion(actor->m_rotation.m_angles);
}

static inline radian3 Rotations(const CActor* actor) {
    if (actor->m_rotation.m_isQuaternion) {
        return CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    }
    return actor->m_rotation.m_angles;
}

float CPlayerObject::ComputeRelativeToPoleYaw(const CActor* pole) const {
    float yaw = Yaw(Orientation(pole));
    return yaw - Rotations(this).y;
}
