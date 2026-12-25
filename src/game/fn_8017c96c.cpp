// Vexx (GJXP51) - 0x8017C96C - 0x8017CC58 (size 0x2EC)
//
// Probes the wall in four places (eye, right, left, foot) and accepts it for a
// grab only when every probe hits.
// PS2 name: CPlayerObject::FeelAboutForWallGrabSuitability(const CCollision&) const
// Built with -mps-float. Owns .rodata 0x8027A6E0-0x8027A6E8, so the float
// constants must stay literals.

extern "C" float x_sqrt__Ff(float);

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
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
    float Length() const { return x_sqrt__Ff(x * x + y * y + z * z); }
    void Negate() {
        x = -x;
        y = -y;
        z = -z;
    }
    void SetLength(float length) {
        float current = Length();
        float scale;
        if (current > 0.0f)
            scale = length / current;
        else
            scale = 0.0f;
        *this *= scale;
    }
};

struct CActor;

struct CCollision {
    char pad0[36];
    vector3 m_normal; // 36
    char pad30[104 - 48];
};

struct CLevel;

struct CPlayerObject {
    char pad0[72];
    vector3 m_position; // 72
    char pad54[88 - 84];
    CLevel* m_level;    // 88

    const vector3& Position() const { return m_position; }
    CLevel* Level() const { return m_level; }
};

extern "C" {
extern const vector3 lbl_8031E3A8; // foot offset
extern const vector3 lbl_8031E3C0; // eye offset
extern float lbl_802A7A24;         // player radius

vector3 RightwardInWorld__6CActorCFv(const CPlayerObject*);
vector3 LeftwardInWorld__6CActorCFv(const CPlayerObject*);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CPlayerObject*, int, const vector3&, const vector3&, float);
}

extern "C" int FeelAboutForWallGrabSuitability__13CPlayerObjectCFRC10CCollision(const CPlayerObject* self, const CCollision& collision) {
    CCollision hit;
    vector3 start;
    vector3 direction = collision.m_normal;
    direction.Negate();
    direction.SetLength(0.75f);
    float radius = 0.0f;
    start = lbl_8031E3C0;
    start += self->Position();
    if (!FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            self->m_level, hit, self, 3, start, direction, radius)) {
        return 0;
    }
    start = RightwardInWorld__6CActorCFv(self);
    start *= lbl_802A7A24;
    start += self->Position();
    if (!FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            self->m_level, hit, self, 3, start, direction, radius)) {
        return 0;
    }
    start = LeftwardInWorld__6CActorCFv(self);
    start *= lbl_802A7A24;
    start += self->Position();
    if (!FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            self->m_level, hit, self, 3, start, direction, radius)) {
        return 0;
    }
    start = lbl_8031E3A8;
    start += self->Position();
    if (!FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
            self->m_level, hit, self, 3, start, direction, radius)) {
        return 0;
    }
    return 1;
}
