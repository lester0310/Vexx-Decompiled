// Vexx (GJXP51) - 0x80183BD8 - 0x80183DDC (size 0x204)
//
// Sweeps a sphere down from the player's feet. Returns true when nothing is
// below, or when the actor that was hit cannot collide with the player.
// Owns .rodata 0x8027C1A4-0x8027C1AC, so the float constants must stay literals.

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};

struct CLevel;
struct CCollisionSet;

struct CActor {
    char pad0[46];
    unsigned char m_active;     // 46
    char pad2F[52 - 47];
    unsigned int m_categories;  // 52
    char pad38[64 - 56];
    unsigned int m_settings;    // 64
    char pad44[72 - 68];
    vector3 m_position;         // 72
    char pad54[88 - 84];
    CLevel* m_level;            // 88
    char pad5C[164 - 92];
    CCollisionSet* m_collision; // 164
    char padA8[544 - 168];
    unsigned int m_collideWith; // 544
    unsigned int m_ignore;      // 548

    const vector3& Position() const { return m_position; }
    bool HasSetting(unsigned int setting) const { return (m_settings & setting) != 0; }
    bool HasCollision() const { return m_collision != 0; }
    bool IsSolid() const { return HasSetting(128) && m_active && HasCollision(); }
    bool HasCategory(unsigned int mask) const { return (m_categories & mask) != 0; }
    bool CanCollide(const CActor* other) const {
        return IsSolid() && other->IsSolid() && (HasCategory(other->m_collideWith) || other->HasCategory(m_collideWith)) &&
               !HasCategory(other->m_ignore) && !other->HasCategory(m_ignore);
    }
};

struct CCollision {
    char pad0[52];
    CActor* m_actor; // 52
    char pad38[104 - 56];
};

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

extern "C" {
extern const float fPLAYER_COLL_SPHERE_FEET_RADIUS;
extern const float lbl_8031E3AC;

int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int, const vector3&, const vector3&, float);
}

static inline float BottomOffset() { return Abs(lbl_8031E3AC) + fPLAYER_COLL_SPHERE_FEET_RADIUS; }

extern "C" bool fn_80183BD8(const CActor* self) {
    bool clear = false;
    vector3 start = self->Position();
    start.y -= BottomOffset();
    vector3 direction(0.0f, -0.4f, 0.0f);
    CCollision hit;
    if (!FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->m_level, hit, self, 3, start, direction, 0.0f) || self->CanCollide(hit.m_actor)) {
        clear = true;
    }
    return clear;
}
