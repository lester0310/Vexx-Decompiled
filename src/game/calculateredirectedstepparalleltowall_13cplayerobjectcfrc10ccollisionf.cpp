// Vexx (GJXP51) - CPlayerObject::CalculateRedirectedStepParallelToWall
// Address: 0x8017C138 - 0x8017C5CC (size 0x494)
// Symbol: CalculateRedirectedStepParallelToWall__13CPlayerObjectCFRC10CCollisionf
//
// Built with -mps-float. Owns .rodata 0x8027A6B4-0x8027A6C4, so the float constants must stay literals.
// Member names are descriptive.

#include "game/player.hpp"

extern "C" {
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
}

static inline vector3 Cross(const vector3& v_, const vector3& v) { return vector3(v_.y * v.z - v_.z * v.y, v_.z * v.x - v_.x * v.z, v_.x * v.y - v_.y * v.x); }

static inline void Negate(vector3& v) { v.Set(-v.x, -v.y, -v.z); }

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

static inline const vector3& Velocity(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }

// Turns a blocked step into one along the wall: the horizontal wall tangent nearest to the facing, scaled by
// how much of the current velocity runs along it, plus a small push away from the wall.
vector3 CPlayerObject::CalculateRedirectedStepParallelToWall(const CCollision& collision, float dt) const {
    vector3 normal = collision.FaceNormal();
    normal.y = 0.0f;
    if (normal.x == 0.0f && normal.z == 0.0f) {
        normal = collision.m_contact.m_normal;
        normal.y = 0.0f;
        if (normal.x == 0.0f && normal.z == 0.0f) {
            return ForwardInWorld();
        }
    }
    vector3 step = Cross(normal, UpwardInWorld());
    if (step.Dot(ForwardInWorld()) < 0.0f) {
        Negate(step);
    }
    Normalize(step);
    vector3 direction = Velocity(this);
    if (!Normalize(direction)) {
        direction = ForwardInWorld();
    }
    float along = direction.Dot(step);
    float distance = Velocity(this).Length() * along * dt;
    SetLength(normal, 0.05f);
    step += normal;
    SetLength(step, distance);
    return step;
}
