// Vexx (GJXP51) - CPlayerObject::CheckForGroundJustBelowFeet
// Address: 0x8017AEC8 - 0x8017B454 (size 0x58C)
// Symbol: CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision
//
// Built with -mps-float. Owns .rodata 0x8027A674-0x8027A684, so the float constants must stay literals.
// Member names are descriptive.

extern "C" float x_sqrt__Ff(float);

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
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
    bool SetLength(float newLength) {
        float length = Length();
        *this *= length > 0.0f ? newLength / length : 0.0f;
        return length > 0.0f;
    }
};

struct CLevel;

struct CCollision {
    char pad0[24];
    vector3 m_position; // 24
    vector3 m_normal;   // 36
    char pad30[104 - 48];

    CCollision() {}
};

struct CActor {
    char pad0[88];
    CLevel* m_level; // 88
};

struct CPlayerObject : CActor {};

extern "C" {
extern float lbl_802A7A20; // foot radius, 0.3
extern float lbl_802A7A3C; // foot height, 0.36
extern float lbl_8031E400; // smallest normal y of walkable ground
extern float lbl_8031E3AC; // height of the player's origin
int HasAnyModeFlags__6CActorCFi(const CActor*, int);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(const CLevel*, CCollision&, const CActor*, int flags, const vector3& start, const vector3& move, float radius);
vector3 FaceNormal__10CCollisionCFv(const CCollision*);
vector3 SourcePosition__10CCollisionCFv(const CCollision*);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
}

static inline float Abs(float value) { return value < 0.0f ? -value : value; }

static inline bool IsSteep(const vector3& normal) {
    float slope = Abs(normal.y);
    bool steep = false;
    if (slope < lbl_8031E400) {
        steep = true;
    }
    return steep;
}

// Looks for walkable ground a little way down the slope of the given collision. When there is some, stores
// the new collision and, in the mode 0x80000, moves the player onto it.
extern "C" int CheckForGroundJustBelowFeet__13CPlayerObjectFR10CCollision(CPlayerObject* self, CCollision& collision) {
    int found = 0;
    CCollision ground;
    const float gap = 0.03f;
    float distance = lbl_802A7A3C + lbl_802A7A20 + gap;
    vector3 normal = collision.m_normal;
    vector3 up(0.0f, 1.0f, 0.0f);
    vector3 across = up.Cross(normal);
    vector3 downhill = across.Cross(normal);
    if (HasAnyModeFlags__6CActorCFi(self, 0x80000)) {
        vector3 start = normal;
        start.SetLength(lbl_802A7A20);
        const vector3& foot = collision.m_position;
        start += foot;
        vector3 lift = normal;
        lift.SetLength(0.02f);
        vector3 move = downhill;
        move += lift;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->m_level, ground, self, 3, start, move, lbl_802A7A20)) {
            bool steep = IsSteep(FaceNormal__10CCollisionCFv(&ground));
            if (!steep) {
                vector3 position = SourcePosition__10CCollisionCFv(&ground);
                position.y += Abs(lbl_8031E3AC);
                SetPosition__6CActorFRC7vector3(self, position);
                collision = ground;
                found = 1;
            }
        }
    } else {
        vector3 lift = normal;
        lift.SetLength(gap);
        vector3 start = collision.m_position;
        start += lift;
        vector3 move = downhill;
        move.SetLength(distance);
        move += lift;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->m_level, ground, self, 3, start, move, 0.0f)) {
            bool steep = IsSteep(FaceNormal__10CCollisionCFv(&ground));
            if (!steep) {
                collision = ground;
                found = 1;
            }
        }
    }
    return found;
}
