// Vexx (GJXP51) - fn_8017d100
// Address: 0x8017D100 - 0x8017D548 (size 0x448)
// Symbol: ShouldGoToWallSneak__13CPlayerObjectCFR10CCollisionRC6CActor
//
// Built with -mps-float. Owns .rodata 0x8027A6F0-0x8027A700, so the float constants must stay literals.
// Member names are descriptive.

extern "C" float x_sqrt__Ff(float);

struct vector3 {
    float x, y, z;

    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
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

struct CActor;
struct CLevel;
struct CPlayerObject;

struct CFace {
    char pad0[25];
    unsigned char m_flags; // 25

    bool IsClear(unsigned int mask) const { return (m_flags & mask) == 0; }
};

struct CCollision {
    const CFace* m_face; // 0
    char pad4[36 - 4];
    vector3 m_normal;    // 36

    const vector3& Normal() const { return m_normal; }
    bool IsClimbable() const { bool climbable = true;
        if (m_face) {
            climbable = m_face->IsClear(32);
        }
        return climbable; }
};

extern "C" {
bool PlayerFacingWall__13CPlayerObjectCFRC7vector3RCf(const CPlayerObject*, const vector3& normal, const float& angle); // faces the wall
vector3 ForwardInWorld__6CActorCFv(const CActor*);
bool FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int, const vector3&, const vector3&, float);

extern float lbl_8031E3C4; // height of the wall probe
extern float lbl_8031E400; // steepest wall normal
}

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

struct CActor {
    char pad0[46];
    unsigned char m_isCollidable; // 46
    char pad2F[52 - 47];
    unsigned int m_category;      // 52
    unsigned int m_category2;     // 56
    char pad3C[64 - 60];
    unsigned int m_settings;      // 64
    unsigned int m_settings2;     // 68
    vector3 m_position;           // 72
    char pad54[88 - 84];
    CLevel* m_level;              // 88
    char pad5C[164 - 92];
    void* m_collision;            // 164
    char padA8[540 - 168];
    unsigned int m_collidesWith;  // 540
    unsigned int m_ignores;       // 544
    unsigned int m_ignoresToo;    // 548
    char pad228[608 - 552];

    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual int ShouldCollideWith(const CActor*) const; // +240

    const vector3& Position() const { return m_position; }
    bool HasCategory(unsigned int mask) const { return (m_category & mask) != 0; }
    bool HasCategory2(unsigned int mask) const { return (m_category2 & mask) != 0; }
    bool HasSetting(unsigned int mask) const { return (m_settings & mask) != 0; }
    bool HasSetting2(unsigned int mask) const { return (m_settings2 & mask) != 0; }
    bool HasCollision() const { return m_collision != 0; }
    bool IsCollidable() const { return HasSetting(128) && m_isCollidable && HasCollision(); }
    bool CollidesWith(const CActor* other) const { return HasCategory(other->m_collidesWith); }
    bool IsIgnoredBy(const CActor* other) const { return HasCategory(other->m_ignores | other->m_ignoresToo); }
    bool Accepts(const CActor* other) const { return !HasSetting2(2) || ShouldCollideWith(other); }
};

static inline bool CanCollide(const CActor* a, const CActor* b) {
    return a->IsCollidable() && b->IsCollidable() && b->CollidesWith(a) && !a->IsIgnoredBy(b) && !b->IsIgnoredBy(a) &&
           (!a->HasSetting2(2) || a->ShouldCollideWith(b)) && (!b->HasSetting2(2) || b->ShouldCollideWith(a));
}

struct CPlayerObject : CActor {
    char pad264[1320 - 612];
    float m_wallAngle;    // 1320
    char pad52C[1980 - 1324];
    int m_1980;
    char pad7C0[2220 - 1984];
    int m_suit;           // 2220
    char pad8B0[3376 - 2224];
    int m_carried;        // 3376

    bool IsCarrying() const { return m_carried != 0; }
};

static inline bool IsSteep(const vector3& normal) {
    if (Abs(normal.y) < lbl_8031E400) {
        return true;
    }
    return false;
}
static inline bool IsWall(vector3 normal) { return Abs(normal.y) < lbl_8031E400; }

static inline bool FindWall(const CPlayerObject* self, CCollision& collision, vector3 start, const vector3& forward, float radius) {
    bool found = false;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            self->m_level, collision, self, 3, start, forward, radius)) {
        vector3 normal = collision.Normal();
        if (IsSteep(normal)) {
            found = true;
        }
    }
    return found;
}

// Whether the player can use a wall it touched: the two actors collide, the player faces the wall, and
// a probe in front of it finds a steep enough surface.
extern "C" bool ShouldGoToWallSneak__13CPlayerObjectCFR10CCollisionRC6CActor(CPlayerObject* self, CCollision& collision, CActor* other) {
    bool result = false;
    if (collision.IsClimbable() && self->m_suit != 2 && CanCollide(other, self) && !other->HasCategory(32) && !self->IsCarrying() &&
        (other->HasCategory(2) || other->HasCategory(256)) && !other->HasCategory2(4) && self->m_1980 == 0) {
        if (PlayerFacingWall__13CPlayerObjectCFRC7vector3RCf(self, collision.Normal(), 0.17453292f)) {
            vector3 start = self->Position();
            start.y += lbl_8031E3C4;
            vector3 forward = ForwardInWorld__6CActorCFv(self);
            forward.SetLength(0.75f);
            if (FindWall(self, collision, start, forward, 0.0f)) {
                if (PlayerFacingWall__13CPlayerObjectCFRC7vector3RCf(self, collision.Normal(), self->m_wallAngle * 0.017453292f)) {
                    result = true;
                }
            }
        }
    }
    return result;
}
