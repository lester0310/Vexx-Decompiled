// Vexx (GJXP51) - 0x8016E2C8 - 0x8016E51C (size 0x254)
//
// Hangs the player 0.7 below the middle of the two points being gripped and
// clears the collision settings.
// Owns .rodata 0x8027A18C-0x8027A194, so the float constants must stay literals.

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
    char pad264[14340 - 612];
    CTwoActorGrip m_grip;  // 14340

    const CTwoActorGrip& Grip() const { return m_grip; }
};

extern "C" {
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(CActor*, int);
}

extern "C" void fn_8016E2C8(CPlayerObject* self) {
    vector3 position = (self->Grip().Left() + self->Grip().Right()) * 0.5f;
    position.y -= 0.7f;
    SetPosition__6CActorFRC7vector3(self, position);
    self->m_state |= 2;
    self->m_settings &= ~0x20;
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x40000);
}
