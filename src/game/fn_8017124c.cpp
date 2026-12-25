// Vexx (GJXP51) - 0x8017124C - 0x801715CC (size 0x380)
//
// Keeps the player seated on a pole: moves them onto its top and turns them to
// follow its heading. Returns 0 when the move is blocked.
// PS2 name: CPlayerObject::KeepOnPoleWhileSittingOnIt() (medium)
// Built with -mps-float. Owns .rodata 0x8027A2F0-0x8027A2F8, so the float
// constants must stay literals.

#include "game/player.hpp"

extern "C" {
float x_sqrt__Ff(float);
float x_atan2__Fff(float y, float x);
}

extern "C" {
}

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

static inline vector3 PolePoint(CPlayerObject* player) {
    vector3 point = PositionOf(player->m_pole);
    point.y = player->PoleTopExtent(player->m_pole);
    point.y += player->DistanceFromRootToBottomOfFeet();
    return point;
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

static inline radian3& Angles(CActor* actor) {
    actor->m_oldParts |= 2;
    if (actor->m_rotation.m_isQuaternion) {
        actor->m_rotation.m_isQuaternion = 0;
        actor->m_rotation.m_angles = CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    }
    return actor->m_rotation.m_angles;
}

int CPlayerObject::KeepOnPoleWhileSittingOnIt() {
    vector3 move = PolePoint(this);
    move -= PositionOf(this);
    if (move.Length() != 0.0f && !Move(move, 0, 0)) {
        return 0;
    }
    float yaw = Yaw(Orientation(m_pole));
    radian3 rotations = Rotations(this);
    if (yaw != rotations.y + m_poleYaw) {
        Angles(this).y = yaw - m_poleYaw;
    }
    return 1;
}
