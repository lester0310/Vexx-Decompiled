// Vexx (GJXP51) - fn_8017f34c
// Address: 0x8017F34C - 0x8017F78C (size 0x440)
// Symbol: fn_8017F34C
//
// Owns .rodata 0x8027A7C0-0x8027A7DC and .bss 0x8031D0D8-0x8031D138, so the float constants must stay
// literals and the offsets must stay function statics in this order. Member names are descriptive.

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
};

static inline vector3 operator+(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }

struct matrix4 {
    float m[4][4];

    vector3 Rotate(const vector3& v) const {
        return vector3(m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z, m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z,
                       m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z);
    }
};

struct CLevel;
struct CActor;

struct CCollision {
    char pad0[104];
};

extern "C" {
CActor* Refresh__6CActorCFv(const CActor*);
bool FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int, const vector3&, const vector3&, float);
}

// Reserves ten vtable slots.
#define SLOTS10(n) \
    virtual void slot##n##0(); \
    virtual void slot##n##1(); \
    virtual void slot##n##2(); \
    virtual void slot##n##3(); \
    virtual void slot##n##4(); \
    virtual void slot##n##5(); \
    virtual void slot##n##6(); \
    virtual void slot##n##7(); \
    virtual void slot##n##8(); \
    virtual void slot##n##9();

struct CActor {
    char pad0[50];
    unsigned char m_flags; // 50
    char pad33[72 - 51];
    vector3 m_position;    // 72
    char pad54[88 - 84];
    CLevel* m_level;       // 88
    char pad5C[124 - 92];
    CActor* m_parent;      // 124
    char pad80[328 - 128];
    matrix4 m_transform;   // 328
    char pad188[608 - 392];

    SLOTS10(1_)
    SLOTS10(11_)
    SLOTS10(21_)
    SLOTS10(31_)
    SLOTS10(41_)
    SLOTS10(51_)
    SLOTS10(61_)
    SLOTS10(71_)
    SLOTS10(81_)
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void UpdateTransform(CActor* parent); // +776

    const vector3& Position() const { return m_position; }
    CActor* Parent() const { return m_parent != 0 ? Refresh__6CActorCFv(m_parent) : 0; }
    const matrix4& WorldMatrix() {
        if (m_flags != 0) {
            UpdateTransform(Parent());
            m_flags = 0;
        }
        return m_transform;
    }
};

// True when three sphere sweeps around the actor find nothing in the way: straight up, up again from
// a point behind it, and backwards at chest height.
extern "C" bool fn_8017F34C(CActor* self) {
    static const vector3 unused(0.0f, 0.0f, 0.0f);
    static const vector3 up(0.0f, 1.6f, 0.0f);
    static const vector3 startOffset(0.0f, 0.8f, -0.3f);
    static const vector3 rise(0.0f, 0.8f, 0.0f);
    static const vector3 raised(0.0f, 0.9f, 0.0f);
    static const vector3 back(0.0f, 0.0f, -0.4f);
    CCollision collision;
    vector3 start = self->Position();
    bool clear = true;
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->m_level, collision, self, 3, start, up, 0.15f)) {
        clear = false;
    } else {
        {
            vector3 move = self->WorldMatrix().Rotate(startOffset);
            start += move;
            if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->m_level, collision, self, 3, start, rise, 0.15f)) {
                clear = false;
                goto done;
            }
        }
        start = self->Position() + raised;
        vector3 move = self->WorldMatrix().Rotate(back);
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->m_level, collision, self, 3, start, move, 0.15f)) {
            clear = false;
        }
    }
done:
    return clear;
}
