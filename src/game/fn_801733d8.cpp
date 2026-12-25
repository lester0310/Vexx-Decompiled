// Vexx (GJXP51) - 0x801733D8 - 0x80173618 (size 0x240)
//
// Built with -mps-float. Owns .rodata 0x8027A408-0x8027A418, so those constants
// must stay literals.

#include "game/player.hpp"

extern "C" {
float x_1oversqrt__Ff(float);
float x_acos__Ff(float);
}

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

static inline bool IsStickCentered(const CPlayerObject* player) { return player->m_stickX == 0.0f && player->m_stickY == 0.0f; }

static inline void Negate(vector3& v) {
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
}

static inline bool Normalize(vector3& v) {
    float inv;
    float lengthSq = v.x * v.x + v.y * v.y + v.z * v.z;
    if (lengthSq >= 0.0000001f) {
        inv = x_1oversqrt__Ff(lengthSq);
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
        return true;
    }
    float sx = v.x * 1000000.0f;
    float sy = v.y * 1000000.0f;
    float sz = v.z * 1000000.0f;
    lengthSq = sx * sx + sy * sy + sz * sz;
    if (lengthSq >= 0.0000001f) {
        inv = x_1oversqrt__Ff(lengthSq);
        v.x = sx * inv;
        v.y = sy * inv;
        v.z = sz * inv;
        return true;
    }
    return false;
}

// Picks the player state for a push against a wall from the angle to it.
extern "C" int fn_801733D8(CPlayerObject* self, const CCollision* col) {
    int state = 1;
    if (!IsStickCentered(self)) {
        vector3 into = col->m_contact.m_normal;
        Negate(into);
        vector3 facing = self->m_heading;
        Normalize(facing);
        float angle = x_acos__Ff(facing.Dot(into));
        if (Abs(angle) < self->m_parameters.unknown1316[0] * 0.017453292f) {
            state = 230;
        } else if (Abs(angle) <= self->m_parameters.unknown1316[1] * 0.017453292f) {
            state = self->m_heading.Dot(self->RightwardInWorld()) < 0.0f ? 231 : 232;
        }
    }
    return state;
}
