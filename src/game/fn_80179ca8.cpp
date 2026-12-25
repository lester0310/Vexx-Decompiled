// Vexx (GJXP51) - fn_80179ca8
// Address: 0x80179CA8 - 0x8017A108 (size 0x460)
// Symbol: KeepOnPoleWhileClimbingIt__13CPlayerObjectFv
//
// Keeps the player attached to the side of a pole: moves them to their grip point and turns them with
// the pole. When the second move is blocked they are placed there directly, facing away from the pole.
// Returns 0 when the first move is blocked.
// Built with -mps-float. Owns .rodata 0x8027A634-0x8027A640, so the float constants must stay literals.

#include "game/player.hpp"

extern "C" {
float x_sqrt__Ff(float);
float x_atan2__Fff(float y, float x);
}

extern "C" {
void __ct__10quaternionFRC7radian3(quaternion*, const vector3&);
}

extern "C" {
float x_ModAngle__Ff(float);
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

static inline float YawFrom(const vector3& from, const vector3& to) {
    vector3 d = to;
    d -= from;
    return Yaw(d);
}

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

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

static inline radian3& Angles(CActor* actor) {
    actor->m_oldParts |= 2;
    if (actor->m_rotation.m_isQuaternion) {
        actor->m_rotation.m_isQuaternion = 0;
        actor->m_rotation.m_angles = CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    }
    return actor->m_rotation.m_angles;
}

int CPlayerObject::KeepOnPoleWhileClimbingIt(float) {
    vector3 move = PositionBetweenHandsOnPole();
    move -= PositionOf(this);
    if (move.Length() != 0.0f && !Move(move, 0, 0)) {
        return 0;
    }
    float yaw = Yaw(Orientation(m_pole));
    radian3 rotations = Rotations(this);
    if (yaw != rotations.y + m_poleYaw) {
        Angles(this).y = yaw - m_poleYaw;
        vector3 target = PositionBetweenHandsOnPole();
        vector3 step = target;
        step -= PositionOf(this);
        if (!Move(step, 0, 0)) {
            radian3 angles;
            GetRotations(&angles);
            angles.y = x_ModAngle__Ff(YawFrom(PositionOf(this), PositionOf(m_pole)) + 3.1415927f);
            SetRotations(angles);
            SetPosition(PositionBetweenHandsOnPole());
            m_poleYaw = ComputeRelativeToPoleYaw(m_pole);
        }
    }
    return 1;
}
