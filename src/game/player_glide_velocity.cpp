// Vexx (GJXP51) - 0x8016AAAC - 0x8016ADB8 (size 0x30C)
// CPlayerObject::CalculateGlidingVelocity(float)
//
// Built with -mps-float. Owns .rodata 0x8027A004-0x8027A014 (0, 10, 300, 320),
// so those constants must stay literals.

#include "game/player.hpp"

extern "C" float x_sqrt__Ff(float);

extern "C" {
extern char lbl_80309C0C[];
extern const char lbl_80279FE8[];
extern const char lbl_80279FF4[];

void CDebugI_PrintToScreen_802269B0(void*, const char*, float, float, ...);
}

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

static inline float Max(float a, float b) { return a >= b ? a : b; }

static inline float Min(float a, float b) { return a <= b ? a : b; }

static inline radian3 Rotations(const CPlayerObject* player) {
    if (player->m_rotation.m_isQuaternion != 0) {
        return CSchizoRotation::BuildAngles(player->m_rotation.m_quaternion);
    }
    return player->m_rotation.m_angles;
}

static inline const vector3& Velocity(const CPlayerObject* player) { return player->m_physics ? player->m_physics->m_velocity : CActor::m_ZeroVector; }

static inline vector3& SetLength(vector3& v, float target) {
    float length = v.Length();
    float scale = length > 0.0f ? target / length : 0.0f;
    return v *= scale;
}

void CPlayerObject::CalculateGlidingVelocity(float elapsed) {
    float zero = 0.0f;
    if (m_stickY < zero) {
        m_glideSpeed += -m_stickY * m_parameters.fGlidingForwardAcceleration * elapsed;
    } else if (m_stickY > zero) {
        m_glideSpeed -= Abs(m_stickY) * m_parameters.fGlidingForwardAcceleration * elapsed;
    } else if (m_glideSpeed < 10.0f) {
        float speed = m_glideSpeed + elapsed;
        elapsed = speed;
        m_glideSpeed = elapsed;
        m_glideSpeed = Min(elapsed, 10.0f);
    }
    m_glideSpeed = Max(m_glideSpeed, zero);
    m_glideSpeed = Min(m_glideSpeed, m_parameters.fGlidingMaximumForwardSpeed);
    CDebugI_PrintToScreen_802269B0(lbl_80309C0C, lbl_80279FE8, 10.0f, 300.0f, m_glideSpeed);

    vector3 forward = ForwardInWorld();
    SetLength(forward, m_glideSpeed);
    vector3 velocity = forward;

    CDebugI_PrintToScreen_802269B0(lbl_80309C0C, lbl_80279FF4, 10.0f, 320.0f, Rotations(this).x);
    if (Rotations(this).x <= 0.0f) {
        velocity.y = Min(m_parameters.fGlidingMinFallSpeed, forward.y);
    } else if (m_glideSpeed <= 0.0f) {
        velocity.y = Max(Velocity(this).y, m_parameters.fGlidingMinFallSpeed);
    }
    if (m_physics == 0) {
        AddPhysics();
    }
    m_physics->m_velocity = velocity;
}
