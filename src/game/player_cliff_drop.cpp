// Vexx (GJXP51) - 0x80169CA0 - 0x80169F58 (size 0x2B8)
//
// Moves the speed along the heading towards the desired speed, using the grip
// of the surface underfoot. When sliding, the target is a standstill.
// PS2 name: CPlayerObject::AccelerateToDesiredHorizontalVelocity(float, float)
// Built with -mps-float. Owns .rodata 0x80279F6C-0x80279F78, so the float
// constants must stay literals.

#include "game/player.hpp"

struct CCollision;

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

static inline float Min(float a, float b) { return a <= b ? a : b; }

static inline const CCollision& Ground(const CPlayerObject* player) { return reinterpret_cast<const CCollision&>(player->m_ground); }

static inline void SetComponent(vector3& v, const vector3& direction, float length) { v += direction * (length - v.Dot(direction)); }

static inline const vector3& Velocity(const CActor* actor) { return actor->m_physics != 0 ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }

static inline vector3& Velocity(CActor* actor) {
    if (actor->m_physics == 0) {
        actor->AddPhysics();
    }
    return actor->m_physics->m_velocity;
}

void CPlayerObject::AccelerateToDesiredHorizontalVelocity(float elapsed, float speed) {
    const CPlayerObject* player = this;
    float traction = FrictionUnderfoot() * m_physics->m_friction;
    float forward = Velocity(player).Dot(m_moveDirection);
    float current = speed;
    if (current <= 0.0f) {
        current = forward;
    }
    int slides = SlidesOnSurface(Ground(this));
    float desired = slides ? 0.0f : m_desiredSpeed;
    float change = desired - current;
    float acceleration = m_powerup == 2 ? m_parameters.fStoneAccelerateToFullRunTime : m_parameters.fAccelerateToFullRunTime;
    float deceleration = CurrentRateOfDeceleration();
    float rate = change > 0.0f ? deceleration / acceleration : deceleration / CurrentMaxHorizontalVelocity();
    float gain = rate * Min(traction, 1.0f);
    if (slides) {
        gain = rate * 0.3f;
    }
    float step = gain * elapsed;
    if (Abs(change) <= step) {
        SetComponent(Velocity(this), m_moveDirection, desired);
    } else if (change > 0.0f) {
        SetComponent(Velocity(this), m_moveDirection, current + step);
    } else {
        SetComponent(Velocity(this), m_moveDirection, current - step);
    }
}
