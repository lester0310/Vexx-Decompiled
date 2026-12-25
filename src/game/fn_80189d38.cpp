// Vexx (GJXP51) - fn_80189d38
// Address: 0x80189D38 - 0x8018A288 (size 0x550)
// Symbol: SlideDownSlope__13CPlayerObjectFv
//
// PS2 name: CPlayerObject::SlideDownSlope (medium)
// Built with -mps-float. Owns .rodata 0x8027C354-0x8027C37C, so the float constants must stay literals.
// Member names are descriptive.

#include "game/player.hpp"

extern "C" {
float x_sqrt__Ff(float);
void x_sincos__FfRfRf(float angle, float& s, float& c);
}

struct vector2 {
    float x, y;

    vector2(float x_, float y_) : x(x_), y(y_) {}
    float Length() const { return x_sqrt__Ff(x * x + y * y); }
    vector2& operator*=(float s) {
        x *= s;
        y *= s;
        return *this;
    }
    void Normalize() { *this *= 1.0f / Length(); }
};

struct CCollision;

extern "C" {

float x_acos__Ff(float);
float x_atan2__Fff(float y, float x);
float x_ModAngle2__Ff(float);
}

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

static inline const CCollision* Ground(const CPlayerObject* player) { return (const CCollision*)&player->m_ground.m_face; }

static inline bool IsCarrying(const CPlayerObject* player) { return player->m_carried != 0; }

static inline vector3 Rotate(const matrix4& m, const vector3& v) {
    return vector3(m.M[0][0] * v.x + m.M[1][0] * v.y + m.M[2][0] * v.z, m.M[0][1] * v.x + m.M[1][1] * v.y + m.M[2][1] * v.z,
                   m.M[0][2] * v.x + m.M[1][2] * v.y + m.M[2][2] * v.z);
}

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

static inline bool HasNoAnimation(const CActor* actor) { return actor->m_mode.Get() == 0; }

static inline int CurrentMode(const CActor* actor) { return HasNoAnimation(actor) ? 0 : actor->m_mode->m_current; }

static inline int ModeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_current : 0; }

static inline const vector3& Velocity(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }

static inline const matrix4* Parent(const CActor* actor) { return actor->m_parent != 0 ? actor->m_parent->Refresh() : 0; }

static inline const matrix4& WorldMatrix(CActor* actor) {
    if (actor->m_oldParts != 0) {
        actor->RecomputeMatrices(Parent(actor));
        actor->m_oldParts = 0;
    }
    return actor->m_objectToWorld;
}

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

static inline void SetVelocity(CActor* actor, const vector3& v) { PhysicsOf(actor).m_velocity = v; }

// Slides the player down a slope: turns the slope angle into a speed, points the velocity downhill and
// picks the forward or backward sliding animation.
void CPlayerObject::SlideDownSlope() {
    if (CurrentMode(this) == 86 || CurrentMode(this) == 87) {
        return;
    }
    vector3 normal = Ground(this)->FaceNormal();
    if (normal.x == 0.0f && normal.y == 0.0f) {
        return;
    }
    if (IsCarrying(this)) {
        DropCarriedActor();
    }
    float slope = x_acos__Ff(normal.y) * 57.295776f;
    float speed = (slope - 10.0f) / 60.0f * 5.0f + 1.0f;
    if (slope > 60.0f) {
        slope = 60.0f;
    }
    float downhill = x_atan2__Fff(normal.x, normal.z);
    float turn = x_ModAngle2__Ff(Rotations(this).y + 3.1415927f - downhill);
    if (Abs(turn) > 1.5707964f && slope > 5.0f) {
        int mode = ModeOf(this);
        int first = 2; // keeps the two limits as separate signed compares
        if (mode >= first && mode <= 5 && Velocity(this).Length() > 2.0f) {
            return;
        }
    }
    vector3 velocity;
    if (slope > 5.0f) {
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = speed;
        RotateY(velocity, downhill);
        if (Velocity(this).Length() < velocity.Length()) {
            SetVelocity(this, velocity);
        }
    } else {
        velocity = Velocity(this);
        vector2 flat(velocity.x, velocity.z);
        float length = flat.Length();
        if (length < m_parameters.fMinSpeed) {
            if (length > 0.01f) {
                flat.Normalize();
                flat *= m_parameters.fMinSpeed;
                velocity.x = flat.x;
                velocity.z = flat.y;
            } else {
                velocity.Set(0.0f, 0.0f, -m_parameters.fMinSpeed);
                velocity = Rotate(WorldMatrix(this), velocity);
            }
            SetVelocity(this, velocity);
        }
    }
    if (Abs(turn) > 1.5707964f && slope > 5.0f) {
        SetMode(87);
    } else {
        SetMode(86);
    }
}
