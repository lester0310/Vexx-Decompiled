// Vexx (GJXP51) - player_dive_strike
// Address: 0x8018228C - 0x80182754 (size 0x4C8)
// Symbol: UpdateCameraTrackingPosition__13CPlayerObjectFf
//
// PS2 name: CPlayerObject::UpdateCameraTrackingPosition (high). The unit name is historical.
// Built with -mps-float. Owns .rodata 0x8027BFF8-0x8027C014, so the float constants must stay literals.
// Member names are descriptive.

#include "game/player.hpp"

extern "C" {
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
extern const float lbl_8026D6B8; // length of one frame
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const ActorRef*);
vector3 LinearVector3Blend__FRC7vector3RC7vector3fi(const vector3& from, const vector3& to, float t, int steps); // LinearVector3Blend
}

static inline float Min(float a, float b) { return a <= b ? a : b; }

static inline float Max(float a, float b) { return a >= b ? a : b; }

static inline void Clear(vector3& v) { v.x = v.y = v.z = 0.0f; }

static inline bool SetLength(vector3& v, float newLength) {
    float length = v.Length();
    v *= length > 0.0f ? newLength / length : 0.0f;
    return length > 0.0f;
}

static inline bool Normalize(vector3& v) {
    float lengthSquared = v.LengthSquared();
    if (lengthSquared >= 1e-07f) {
        lengthSquared = x_1oversqrt__Ff(lengthSquared); // same variable, now the scale
        v *= lengthSquared;
        return true;
    }
    float bigX = v.x * 1e+06f;
    float bigY = v.y * 1e+06f;
    float bigZ = v.z * 1e+06f;
    lengthSquared = bigX * bigX + bigY * bigY + bigZ * bigZ;
    if (lengthSquared >= 1e-07f) {
        lengthSquared = x_1oversqrt__Ff(lengthSquared);
        v.Set(bigX * lengthSquared, bigY * lengthSquared, bigZ * lengthSquared);
        return true;
    }
    return false;
}

static inline const vector3& LastPosition(const CActor* actor) { return actor->m_lastPosition; }

static inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }

static inline const vector3& Velocity(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }

// Moves the point the camera tracks ahead of the player. The lead grows with speed and shrinks when the
// player runs towards the camera.
void CPlayerObject::UpdateCameraTrackingPosition(float dt) {
    if (GetJinxedCamera() && __opP6CActor__Ct8safe_ptr1Z6CActor(&GetJinxedCamera()->m_focusActor) != this) {
        Clear(m_trackingOffset);
    } else {
        float speed = Velocity(this).Length();
        float amount = 0.0f;
        if (unknown2460 == 0) {
            amount = speed > m_parameters.fMaxHVelocityRun ? 1.0f : speed / m_parameters.fMaxHVelocityRun;
        }
        if (RunningUphill() > 0.1f) {
            amount *= 1.0f - RunningUphill();
        } else if (RunningDownhill() > 0.1f) {
            amount *= 1.0f - RunningDownhill();
        }
        amount = Max(amount, 0.0f);
        amount = Min(amount, 1.0f);
        vector3 offset = PositionOf(this) - LastPosition(this);
        if (speed > 0.001f) {
            vector3 camera = PositionOf(GetBlendedCamera());
            vector3 view = camera - PositionOf(this);
            vector3 heading = Velocity(this);
            Normalize(view);
            Normalize(heading);
            amount *= 1.0f - Max(0.0f, heading.Dot(view));
        }
        SetLength(offset, amount * 2.0f);
        m_trackingOffset = LinearVector3Blend__FRC7vector3RC7vector3fi(m_trackingOffset, offset, 0.025f, (int)(dt / lbl_8026D6B8));
    }
    UpdateCameraTrackingYCoordinate(Velocity(this).y, dt);
}
