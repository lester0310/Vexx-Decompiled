// Vexx (GJXP51) - fn_8016b124
// Address: 0x8016B124 - 0x8016B604 (size 0x4E0)
// Symbol: CalculateAirborneMovement__13CPlayerObjectFfi
//
// PS2 name: CPlayerObject::CalculateAirborneMovement (high)
// Built with -mps-float. Owns .rodata 0x8027A040-0x8027A04C, so the float constants must stay literals.
// Member names are descriptive.

#include "game/player.hpp"

extern "C" {
float x_sqrt__Ff(float);
void x_sincos__FfRfRf(float angle, float& s, float& c);
}

extern "C" {

float fn_8016A95C(const CPlayerObject*); // sideways control in the air
}

// Scales the part of a vector that points along an axis.
static inline void ScaleAlong(vector3& v, const vector3& axis, float scale) {
    float along = v.Dot(axis);
    v += axis * (along * scale - along);
}

static inline bool IsStickCentered(const CPlayerObject* player) { return player->m_stickX == 0.0f && player->m_stickY == 0.0f; }

static inline bool IsAutoRunning(const CPlayerObject* player) { return player->m_miniGameAI != 0; }

static inline float TopSpeed(const CPlayerObject* player) { return player->unknown2808 != -1.0f ? player->unknown2808 : player->CurrentRateOfDeceleration(); }

static inline bool SetLength(vector3& v, float newLength) {
    float length = v.Length();
    v *= length > 0.0f ? newLength / length : 0.0f;
    return length > 0.0f;
}

static inline void RotateY(vector3& v, float angle) {
    float s, c;
    x_sincos__FfRfRf(angle, s, c);
    float oldX = v.x;
    v.x = c * oldX + s * v.z;
    v.z = c * v.z - s * oldX;
}

static inline const vector3& Velocity(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }

static inline radian3 Rotations(const CActor* actor) {
    if (actor->m_rotation.m_isQuaternion) {
        return CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    }
    return actor->m_rotation.m_angles;
}

static inline CBasicPhysics& PhysicsOf(CActor* actor) {
    if (actor->m_physics == 0) {
        actor->AddPhysics();
    }
    return *actor->m_physics;
}

// Accelerates the player towards the stick direction while in the air. Forward and sideways control are
// weighted separately, and the vertical speed is left alone.
void CPlayerObject::CalculateAirborneMovement(float dt, int useStick) {
    float speed = 0.0f;
    unknown2824 -= dt;
    if (m_airControlLockoutTime > speed) {
        return;
    }
    float topSpeed = TopSpeed(this);
    if (!IsStickCentered(this) || IsAutoRunning(this)) {
        speed = CalculateDesiredHorizontalVelocityScale() * topSpeed;
    }
    vector3 velocity = Velocity(this);
    float acceleration = topSpeed / m_parameters.fAirControlAccelerateToMaxTime;
    acceleration *= dt;
    velocity.y = 0.0f;
    vector3 direction = m_heading;
    if (useStick) {
        direction.x = m_stickX;
        direction.z = m_stickY;
        RotateY(direction, Rotations(this).y);
    }
    SetLength(direction, speed);
    vector3 delta = direction - velocity;
    if (delta.Length() > velocity.Length() / 50.0f) {
        SetLength(delta, acceleration);
        ScaleAlong(delta, ForwardInWorld(), AirControlSideAttenuation());
        ScaleAlong(delta, RightwardInWorld(), fn_8016A95C(this));
        velocity += delta;
        if (velocity.Length() > topSpeed) {
            SetLength(velocity, CurrentRateOfDeceleration());
        }
        velocity.y = Velocity(this).y;
        PhysicsOf(this).m_velocity = velocity;
    }
}
