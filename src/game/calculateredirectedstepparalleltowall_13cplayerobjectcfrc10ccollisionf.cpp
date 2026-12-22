// Vexx (GJXP51) - CPlayerObject::CalculateRedirectedStepParallelToWall
// Address: 0x8017C138 - 0x8017C5CC (size 0x494)
// Symbol: CalculateRedirectedStepParallelToWall__13CPlayerObjectCFRC10CCollisionf
//
// Built with -mps-float. Owns .rodata 0x8027A6B4-0x8027A6C4, so the float constants must stay literals.
// Member names are descriptive.

extern "C" {
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
}

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    vector3 Cross(const vector3& v) const { return vector3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x); }
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void Negate() { Set(-x, -y, -z); }
    bool SetLength(float newLength) {
        float length = Length();
        *this *= length > 0.0f ? newLength / length : 0.0f;
        return length > 0.0f;
    }
    // Falls back to a scaled copy when the vector is too short to normalise directly.
    bool Normalize() {
        float lengthSquared = LengthSquared();
        if (lengthSquared >= 1e-07f) {
            lengthSquared = x_1oversqrt__Ff(lengthSquared); // same variable, now the scale
            *this *= lengthSquared;
            return true;
        }
        float bigX = x * 1e+06f;
        float bigY = y * 1e+06f;
        float bigZ = z * 1e+06f;
        lengthSquared = bigX * bigX + bigY * bigY + bigZ * bigZ;
        if (lengthSquared >= 1e-07f) {
            lengthSquared = x_1oversqrt__Ff(lengthSquared);
            Set(bigX * lengthSquared, bigY * lengthSquared, bigZ * lengthSquared);
            return true;
        }
        return false;
    }
};

struct CActor;
struct CCollision;

extern "C" {
extern const vector3 m_ZeroVector__6CActor;
vector3 FaceNormal__10CCollisionCFv(const CCollision*);
vector3 ForwardInWorld__6CActorCFv(const CActor*);
vector3 UpwardInWorld__6CActorCFv(const CActor*);
}

struct CCollision {
    char pad0[36];
    vector3 m_normal; // 36
};

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

struct CActor {
    char pad0[276];
    CPhysics* m_physics; // 276

    const vector3& Velocity() const { return m_physics ? m_physics->m_velocity : m_ZeroVector__6CActor; }
};

struct CPlayerObject : CActor {};

// Turns a blocked step into one along the wall: the horizontal wall tangent nearest to the facing, scaled by
// how much of the current velocity runs along it, plus a small push away from the wall.
extern "C" vector3 CalculateRedirectedStepParallelToWall__13CPlayerObjectCFRC10CCollisionf(
    const CPlayerObject* self, const CCollision& collision, float dt) {
    vector3 normal = FaceNormal__10CCollisionCFv(&collision);
    normal.y = 0.0f;
    if (normal.x == 0.0f && normal.z == 0.0f) {
        normal = collision.m_normal;
        normal.y = 0.0f;
        if (normal.x == 0.0f && normal.z == 0.0f) {
            return ForwardInWorld__6CActorCFv(self);
        }
    }
    vector3 step = normal.Cross(UpwardInWorld__6CActorCFv(self));
    if (step.Dot(ForwardInWorld__6CActorCFv(self)) < 0.0f) {
        step.Negate();
    }
    step.Normalize();
    vector3 direction = self->Velocity();
    if (!direction.Normalize()) {
        direction = ForwardInWorld__6CActorCFv(self);
    }
    float along = direction.Dot(step);
    float distance = self->Velocity().Length() * along * dt;
    normal.SetLength(0.05f);
    step += normal;
    step.SetLength(distance);
    return step;
}
