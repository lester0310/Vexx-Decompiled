// Vexx (GJXP51) - 0x801733D8 - 0x80173618 (size 0x240)
//
// Built with -mps-float. Owns .rodata 0x8027A408-0x8027A418, so those constants
// must stay literals.

struct vector3 {
    float x, y, z;

    float LengthSquared() const { return x * x + y * y + z * z; }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    void Negate() {
        x = -x;
        y = -y;
        z = -z;
    }
    bool Normalize();
};

extern "C" {
float x_1oversqrt__Ff(float);
float x_acos__Ff(float);
}

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

inline bool vector3::Normalize() {
    float inv;
    float lengthSq = x * x + y * y + z * z;
    if (lengthSq >= 0.0000001f) {
        inv = x_1oversqrt__Ff(lengthSq);
        x *= inv;
        y *= inv;
        z *= inv;
        return true;
    }
    float sx = x * 1000000.0f;
    float sy = y * 1000000.0f;
    float sz = z * 1000000.0f;
    lengthSq = sx * sx + sy * sy + sz * sz;
    if (lengthSq >= 0.0000001f) {
        inv = x_1oversqrt__Ff(lengthSq);
        x = sx * inv;
        y = sy * inv;
        z = sz * inv;
        return true;
    }
    return false;
}

struct CCollision {
    char pad0[36];
    vector3 m_normal; // 36
};

struct CPlayerObject {
    char pad0[1316];
    float m_frontAngle; // 1316
    float m_sideAngle;  // 1320
    char pad52C[1444 - 1324];
    float m_stickX;     // 1444
    float m_stickY;     // 1448
    char pad5AC[1472 - 1452];
    vector3 m_facing;   // 1472

    bool IsStickCentered() const { return m_stickX == 0.0f && m_stickY == 0.0f; }
};

extern "C" vector3 RightwardInWorld__6CActorCFv(const CPlayerObject*);

// Picks the player state for a push against a wall from the angle to it.
extern "C" int fn_801733D8(CPlayerObject* self, const CCollision* col) {
    int state = 1;
    if (!self->IsStickCentered()) {
        vector3 into = col->m_normal;
        into.Negate();
        vector3 facing = self->m_facing;
        facing.Normalize();
        float angle = x_acos__Ff(facing.Dot(into));
        if (Abs(angle) < self->m_frontAngle * 0.017453292f) {
            state = 230;
        } else if (Abs(angle) <= self->m_sideAngle * 0.017453292f) {
            state = self->m_facing.Dot(RightwardInWorld__6CActorCFv(self)) < 0.0f ? 231 : 232;
        }
    }
    return state;
}
