// Vexx (GJXP51) - 0x8017416C - 0x801744CC (size 0x360)
//
// Returns the offset that keeps the player hanging midway between the two
// actors being gripped.
// Owns .rodata 0x8027A448-0x8027A44C, so 0.5f must stay a literal.

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3 operator+(const vector3& v) const { return vector3(x + v.x, y + v.y, z + v.z); }
    vector3 operator-(const vector3& v) const { return vector3(x - v.x, y - v.y, z - v.z); }
    vector3 operator*(float s) const { return vector3(x * s, y * s, z * s); }
};

struct matrix4 {
    float m[16];

    vector3 Transform(const vector3& v) const {
        return vector3(m[0] * v.x + m[4] * v.y + m[8] * v.z + m[12], m[1] * v.x + m[5] * v.y + m[9] * v.z + m[13],
                       m[2] * v.x + m[6] * v.y + m[10] * v.z + m[14]);
    }
};

struct CActor;
extern "C" CActor* Refresh__6CActorCFv(const CActor*);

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
    unsigned char m_flags;   // 50
    char pad33[72 - 51];
    vector3 m_position;      // 72
    char pad54[124 - 84];
    CActor* m_parent;        // 124
    char pad80[328 - 128];
    matrix4 m_transform;     // 328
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

struct CTwoActorGrip {
    CActor* m_left;        // 0
    CActor* m_right;       // 4
    int m_8;
    vector3 m_leftOffset;  // 12
    vector3 m_rightOffset; // 24

    vector3 Left() const { return m_left->WorldMatrix().Transform(m_leftOffset); }
    vector3 Right() const { return m_right->WorldMatrix().Transform(m_rightOffset); }
};

struct CPlayerObject : CActor {
    char pad264[14316 - 612];
    vector3 m_gripOffset;  // 14316
    char pad37F8[14340 - 14328];
    CTwoActorGrip m_grip;  // 14340
};

extern "C" vector3 fn_8017416C(CPlayerObject* self) {
    vector3 middle = (self->m_grip.Left() + self->m_grip.Right()) * 0.5f;
    vector3 result = middle + self->WorldMatrix().Transform(self->m_gripOffset) - self->Position();
    return result;
}
