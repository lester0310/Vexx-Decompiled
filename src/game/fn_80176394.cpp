// Vexx (GJXP51) - 0x80176394 - 0x801766C0 (size 0x32C)
//
// Knocks the player away from a point: stops them, turns them to face along or
// against the push, and enters the matching knock-back mode (105 or 106).
// Built with -mps-float. Owns .rodata 0x8027A4EC-0x8027A500, so the float
// constants must stay literals.

#include "game/player.hpp"

extern "C" {
float x_1oversqrt__Ff(float);
float x_atan2__Fff(float y, float x);
}

static inline void Zero(vector3& v) { v.x = v.y = v.z = 0.0f; }

static inline float Yaw(const vector3& v) { return x_atan2__Fff(v.x, v.z); }

static inline void Normalize(vector3& v) {
    const float epsilon = 0.0000001f;
    float lengthSquared = v.x * v.x + v.y * v.y + v.z * v.z;
    if (lengthSquared >= epsilon) {
        v *= x_1oversqrt__Ff(lengthSquared);
    } else {
        float sx = v.x * 1000000.0f;
        float sy = v.y * 1000000.0f;
        float sz = v.z * 1000000.0f;
        lengthSquared = sx * sx + sy * sy + sz * sz;
        if (lengthSquared >= epsilon) {
            lengthSquared = x_1oversqrt__Ff(lengthSquared);
            v.x = sx * lengthSquared;
            v.y = sy * lengthSquared;
            v.z = sz * lengthSquared;
        }
    }
}

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

static inline radian3 Rotations(const CActor* actor) {
    if (actor->m_rotation.m_isQuaternion) {
        return CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    }
    return actor->m_rotation.m_angles;
}

static inline vector3& Velocity(CActor* actor) {
    if (actor->m_physics == 0) {
        actor->AddPhysics();
    }
    return actor->m_physics->m_velocity;
}

static inline bool NoMode(const CActor* actor) { return actor->m_mode.Get() == 0; }

static inline int ModeOf(const CActor* actor) {
    int id = 0;
    if (!NoMode(actor)) {
        id = actor->m_mode->m_current;
    }
    return id;
}

static inline bool IsKnockedBack(const CActor* actor) {
    bool result = false;
    if (ModeOf(actor) == 105 || ModeOf(actor) == 106) {
        result = true;
    }
    return result;
}

void CPlayerObject::HandleFlinch(const vector3& source) {
    if (IsKnockedBack(this) || IsOnWaterSurface()) {
        return;
    }
    vector3 direction = PositionOf(this);
    direction -= source;
    Normalize(direction);
    bool fromBehind = ForwardInWorld().Dot(direction) > 0.0f;
    Zero(Velocity(this));
    vector3 push = direction * m_parameters.fFlinchInitialZVelocity;
    int mode;
    if (fromBehind) {
        radian3 rotations = Rotations(this);
        rotations.y = Yaw(direction) + 3.1415927f;
        SetRotations(rotations);
        mode = 105;
    } else {
        radian3 rotations = Rotations(this);
        rotations.y = Yaw(direction);
        SetRotations(rotations);
        mode = 106;
    }
    SetVelocityOverride(push, m_parameters.fFlinchTimeToDecelerate, 1);
    m_pole = 0;
    unknown2708 = 0.5f;
    SetMode(mode);
}
