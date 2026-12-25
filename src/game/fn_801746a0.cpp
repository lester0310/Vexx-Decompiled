// Vexx (GJXP51) - Span Area 1: fn_801746a0
// Address: 0x801746A0 - 0x80174920 (size 0x280)
// Symbol: MovePlayerWhileShimmyingOrClimbing__13CPlayerObjectF7vector3f
// PS2 name suggestion (medium): CPlayerObject::MovePlayerWhileShimmyingOrClimbing
//
// MATCHED 160/160: CActor::LocalToWorld performs the dirty-flag UpdateTransform
// check inline and calls m_transform.Transform(point) directly rather than going
// through an extra WorldMatrix() accessor, reproducing retail's matrix-multiply
// schedule and FPR allocation.

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Negate() {
        x = -x;
        y = -y;
        z = -z;
    }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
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
    char pad33[64 - 51];
    unsigned int m_settings; // 64
    unsigned int m_state;    // 68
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
    void LocalToWorld(vector3& out, const vector3& v) {
        vector3 point = v;
        if (m_flags != 0) {
            UpdateTransform(Parent());
            m_flags = 0;
        }
        out = m_transform.Transform(point);
    }
};

struct CCollisionSubspace;

extern "C" {
extern const float lbl_8027A450; // 0.0f
int Move__6CActorFRC7vector3P18CCollisionSubspacei(CActor*, const vector3&, CCollisionSubspace*, int);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
}

extern "C" int MovePlayerWhileShimmyingOrClimbing__13CPlayerObjectF7vector3f(CActor* self, const vector3& target, float distance) {
    vector3 start = self->Position();
    vector3 world;
    vector3 step = target;
    vector3 out;
    vector3 local(lbl_8027A450, lbl_8027A450, distance);
    step -= self->Position();
    self->LocalToWorld(world, local);
    out = world;
    out -= self->Position();
    if (Move__6CActorFRC7vector3P18CCollisionSubspacei(self, out, 0, 0) &&
        Move__6CActorFRC7vector3P18CCollisionSubspacei(self, step, 0, 0)) {
        out.Negate();
        Move__6CActorFRC7vector3P18CCollisionSubspacei(self, out, 0, 0);
        return 1;
    }
    SetPosition__6CActorFRC7vector3(self, start);
    return 0;
}
