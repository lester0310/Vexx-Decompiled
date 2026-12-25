// Vexx (GJXP51) - 0x801892EC - 0x801895C8 (size 0x2DC)
//
// Leap state: looks behind the player for a wall, and when one is found pulls
// the player onto it and turns to face along its normal.
// PS2 name: CPlayerObject::LeapFindAndHugWall()
// Owns .rodata 0x8027C318-0x8027C324, so the float constants must stay literals.

struct quaternion {
    float x, y, z, w;
};

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3 operator+(const vector3& v) const { return vector3(x + v.x, y + v.y, z + v.z); }
    vector3 operator-(const vector3& v) const { return vector3(x - v.x, y - v.y, z - v.z); }
    vector3 operator*(float s) const { return vector3(x * s, y * s, z * s); }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
};

struct matrix4 {
    float m[16];

    vector3 Rotate(const vector3& v) const {
        return vector3(m[0] * v.x + m[4] * v.y + m[8] * v.z, m[1] * v.x + m[5] * v.y + m[9] * v.z,
                       m[2] * v.x + m[6] * v.y + m[10] * v.z);
    }
};

struct CCollision {
    char data[104];
};

struct CActor;
struct CLevel;

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

extern "C" {
CActor* Refresh__6CActorCFv(const CActor*);
void AddPhysics__6CActorFv(CActor*);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
extern const vector3 m_ZeroVector__6CActor;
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
    unsigned char m_flags;   // 50
    char pad33[72 - 51];
    vector3 m_position;      // 72
    char pad54[88 - 84];
    CLevel* m_level;         // 88
    char pad5C[124 - 92];
    CActor* m_parent;        // 124
    char pad80[244 - 128];
    int m_useQuaternion;     // 244
    quaternion m_quaternion; // 248
    vector3 m_angles;        // 264
    CPhysics* m_physics;     // 276
    char pad118[328 - 280];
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
    CLevel* Level() const { return m_level; }
    CActor* Parent() const { return m_parent != 0 ? Refresh__6CActorCFv(m_parent) : 0; }
    const matrix4& Transform() {
        if (m_flags != 0) {
            UpdateTransform(Parent());
            m_flags = 0;
        }
        return m_transform;
    }
    const vector3& Velocity() const { return m_physics != 0 ? m_physics->m_velocity : m_ZeroVector__6CActor; }
    void SetVelocity(const vector3& velocity) {
        if (m_physics == 0) {
            AddPhysics__6CActorFv(this);
        }
        m_physics->m_velocity = velocity;
        m_flags |= 2;
    }
    vector3& Angles() {
        if (m_useQuaternion) {
            m_useQuaternion = 0;
            m_angles = BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
};

extern "C" {
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int, const vector3&, const vector3&, float);
int IsCollisionClimbable__13CPlayerObjectCFRC10CCollision(CActor*, const CCollision&);
vector3 SourcePosition__10CCollisionCFv(const CCollision*);
vector3 FaceNormal__10CCollisionCFv(const CCollision*);
float x_atan2__Fff(float y, float x);
}

extern "C" int LeapFindAndHugWall__13CPlayerObjectFv(CActor* self) {
    CCollision hit;
    const float radius = 0.2f;
    vector3 v(0.0f, 0.0f, -1.6f);
    v = self->Transform().Rotate(v);
    vector3 position = self->Position();
    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->m_level, hit, self, 3,
                                                                                                position, v, radius) && IsCollisionClimbable__13CPlayerObjectCFRC10CCollision(self, hit)) {
        vector3 source = SourcePosition__10CCollisionCFv(&hit);
        v = source - position;
        self->SetVelocity(self->Velocity() + v * 2.0f);
        vector3& angles = self->Angles();
        vector3 normal = FaceNormal__10CCollisionCFv(&hit);
        angles.y = x_atan2__Fff(normal.x, normal.z);
        return 1;
    }
    return 0;
}
