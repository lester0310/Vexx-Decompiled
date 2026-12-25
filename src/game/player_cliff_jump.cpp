// Vexx (GJXP51) - 0x8016A064 - 0x8016A2E8 (size 0x284)
//
// Slows the player down using the grip of the surface underfoot and removes any
// sideways speed. Returns the speed along the heading before slowing.
// PS2 name: CPlayerObject::ReduceVelocity(float)
// Built with -mps-float. Owns .rodata 0x80279F84-0x80279F90, so the float
// constants must stay literals.

#include "game/player.hpp"

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

static inline float Max(float a, float b) { return a >= b ? a : b; }

static inline float Min(float a, float b) { return a <= b ? a : b; }

// Moves a speed towards zero by at most step.
static inline float Decay(float speed, float step) {
    if (Abs(speed) <= 0.001f) {
        return 0.0f;
    }
    if (speed > 0.0f) {
        return Max(speed - step, 0.0f);
    }
    return Min(speed + step, 0.0f);
}

static inline const vector3& Velocity(const CActor* actor) { return actor->m_physics != 0 ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }

static inline vector3& Velocity(CActor* actor) {
    if (actor->m_physics == 0) {
        actor->AddPhysics();
    }
    return actor->m_physics->m_velocity;
}

static inline void StopSideways(CPlayerObject* player) {
    vector3& velocity = Velocity(player);
    velocity += player->m_groundForward * (0.0f - velocity.Dot(player->m_groundForward));
}

float CPlayerObject::ReduceVelocity(float elapsed) {
    const CPlayerObject* player = this;
    float speed = Velocity(player).Dot(m_moveDirection);
    float traction = FrictionUnderfoot() * m_physics->m_friction;
    float rate = CurrentRateOfDeceleration() / CurrentMaxHorizontalVelocity();
    float step = rate * Min(traction, 1.0f) * elapsed;
    if (traction >= 1.0f) {
        vector3& velocity = Velocity(this);
        velocity.x = velocity.y = velocity.z = 0.0f;
    } else {
        float after = Decay(m_horizontalSpeed, step);
        float scale = after != 0.0f ? after / m_horizontalSpeed : 0.0f;
        Velocity(this) *= scale;
        StopSideways(this);
    }
    return speed;
}
