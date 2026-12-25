// Vexx (GJXP51) - fn_80189d38
// Address: 0x80189D38 - 0x8018A288 (size 0x550)
// Symbol: SlideDownSlope__13CPlayerObjectFv
//
// PS2 name: CPlayerObject::SlideDownSlope (medium)
// Built with -mps-float. Owns .rodata 0x8027C354-0x8027C37C, so the float constants must stay literals.
// Member names are descriptive.

extern "C" {
float x_sqrt__Ff(float);
void x_sincos__FfRfRf(float angle, float& s, float& c);
}

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3 operator-(const vector3& v) const { return vector3(x - v.x, y - v.y, z - v.z); }
    vector3 operator*(float s) const { return vector3(x * s, y * s, z * s); }
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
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
    void RotateY(float angle) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        float oldX = x;
        x = c * oldX + s * z;
        z = c * z - s * oldX;
    }
};

struct vector2 {
    float x, y;

    vector2(float x_, float y_) : x(x_), y(y_) {}
    float Length() const { return x_sqrt__Ff(x * x + y * y); }
    vector2& operator*=(float s) {
        x *= s;
        y *= s;
        return *this;
    }
    void Normalize() { *this *= 1.0f / Length(); }
};

struct matrix4 {
    float m[4][4];

    vector3 Rotate(const vector3& v) const {
        return vector3(m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z, m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z,
                       m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z);
    }
};

struct quaternion {
    float x, y, z, w;
};

struct CActor;
struct CPlayerObject;

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

struct CCollision;

struct CAnimation {
    int m_mode; // 0
};

extern "C" {
extern const vector3 m_ZeroVector__6CActor;

float x_acos__Ff(float);
float x_atan2__Fff(float y, float x);
float x_ModAngle2__Ff(float);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
CActor* Refresh__6CActorCFv(const CActor*);
void AddPhysics__6CActorFv(CActor*);
vector3 FaceNormal__10CCollisionCFv(const CCollision*);
void DropCarriedActor__13CPlayerObjectFv(CPlayerObject*); // drops the carried object
}

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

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
    char pad33[124 - 51];
    CActor* m_parent;        // 124
    char pad80[244 - 128];
    int m_useQuaternion;     // 244
    quaternion m_quaternion; // 248
    vector3 m_angles;        // 264
    CPhysics* m_physics;     // 276
    char pad118[324 - 280];
    CAnimation* m_animation; // 324
    matrix4 m_transform;     // 328
    char pad188[608 - 392];

    SLOTS10(1_)
    SLOTS10(11_)
    SLOTS10(21_)
    SLOTS10(31_)
    SLOTS10(41_)
    SLOTS10(51_)
    SLOTS10(61_)
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void SetMode(int mode); // +608
    SLOTS10(77_)
    SLOTS10(87_)
    virtual void UpdateTransform(CActor* parent); // +776

    bool HasNoAnimation() const { return m_animation == 0; }
    int CurrentMode() const { return HasNoAnimation() ? 0 : m_animation->m_mode; }
    int Mode() const { return m_animation ? m_animation->m_mode : 0; }
    const vector3& Velocity() const { return m_physics ? m_physics->m_velocity : m_ZeroVector__6CActor; }
    CActor* Parent() const { return m_parent != 0 ? Refresh__6CActorCFv(m_parent) : 0; }
    const matrix4& WorldMatrix() {
        if (m_flags != 0) {
            UpdateTransform(Parent());
            m_flags = 0;
        }
        return m_transform;
    }
    vector3 Rotations() const {
        if (m_useQuaternion) {
            return BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
    CPhysics& Physics() {
        if (m_physics == 0) {
            AddPhysics__6CActorFv(this);
        }
        return *m_physics;
    }
    void SetVelocity(const vector3& v) { Physics().m_velocity = v; }
};

struct CPlayerObject : CActor {
    char pad264[1128 - 612];
    float m_slideSpeed;  // 1128
    char pad46C[2248 - 1132];
    int m_ground;        // 2248, start of a CCollision
    char pad8CC[3376 - 2252];
    int m_carried;       // 3376

    const CCollision* Ground() const { return (const CCollision*)&m_ground; }
    bool IsCarrying() const { return m_carried != 0; }
};

// Slides the player down a slope: turns the slope angle into a speed, points the velocity downhill and
// picks the forward or backward sliding animation.
extern "C" void SlideDownSlope__13CPlayerObjectFv(CPlayerObject* self) {
    if (self->CurrentMode() == 86 || self->CurrentMode() == 87) {
        return;
    }
    vector3 normal = FaceNormal__10CCollisionCFv(self->Ground());
    if (normal.x == 0.0f && normal.y == 0.0f) {
        return;
    }
    if (self->IsCarrying()) {
        DropCarriedActor__13CPlayerObjectFv(self);
    }
    float slope = x_acos__Ff(normal.y) * 57.295776f;
    float speed = (slope - 10.0f) / 60.0f * 5.0f + 1.0f;
    if (slope > 60.0f) {
        slope = 60.0f;
    }
    float downhill = x_atan2__Fff(normal.x, normal.z);
    float turn = x_ModAngle2__Ff(self->Rotations().y + 3.1415927f - downhill);
    if (Abs(turn) > 1.5707964f && slope > 5.0f) {
        int mode = self->Mode();
        int first = 2; // keeps the two limits as separate signed compares
        if (mode >= first && mode <= 5 && self->Velocity().Length() > 2.0f) {
            return;
        }
    }
    vector3 velocity;
    if (slope > 5.0f) {
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = speed;
        velocity.RotateY(downhill);
        if (self->Velocity().Length() < velocity.Length()) {
            self->SetVelocity(velocity);
        }
    } else {
        velocity = self->Velocity();
        vector2 flat(velocity.x, velocity.z);
        float length = flat.Length();
        if (length < self->m_slideSpeed) {
            if (length > 0.01f) {
                flat.Normalize();
                flat *= self->m_slideSpeed;
                velocity.x = flat.x;
                velocity.z = flat.y;
            } else {
                velocity.Set(0.0f, 0.0f, -self->m_slideSpeed);
                velocity = self->WorldMatrix().Rotate(velocity);
            }
            self->SetVelocity(velocity);
        }
    }
    if (Abs(turn) > 1.5707964f && slope > 5.0f) {
        self->SetMode(87);
    } else {
        self->SetMode(86);
    }
}
