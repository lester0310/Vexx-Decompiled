// Vexx (GJXP51) - 0x80176394 - 0x801766C0 (size 0x32C)
//
// Knocks the player away from a point: stops them, turns them to face along or
// against the push, and enters the matching knock-back mode (105 or 106).
// Built with -mps-float. Owns .rodata 0x8027A4EC-0x8027A500, so the float
// constants must stay literals.

extern "C" {
float x_1oversqrt__Ff(float);
float x_atan2__Fff(float y, float x);
}

struct quaternion {
    float x, y, z, w;
};

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3 operator*(float s) const { return vector3(x * s, y * s, z * s); }
    void Zero() { x = y = z = 0.0f; }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    float Yaw() const { return x_atan2__Fff(x, z); }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    void Normalize() {
        const float epsilon = 0.0000001f;
        float lengthSquared = x * x + y * y + z * z;
        if (lengthSquared >= epsilon) {
            *this *= x_1oversqrt__Ff(lengthSquared);
        } else {
            float sx = x * 1000000.0f;
            float sy = y * 1000000.0f;
            float sz = z * 1000000.0f;
            lengthSquared = sx * sx + sy * sy + sz * sz;
            if (lengthSquared >= epsilon) {
                lengthSquared = x_1oversqrt__Ff(lengthSquared);
                x = sx * lengthSquared;
                y = sy * lengthSquared;
                z = sz * lengthSquared;
            }
        }
    }
};

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

struct CMode {
    int m_id;
};

struct CActor;

extern "C" {
void AddPhysics__6CActorFv(CActor*);
vector3 ForwardInWorld__6CActorCFv(const CActor*);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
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
    char pad0[72];
    vector3 m_position;      // 72
    char pad54[244 - 84];
    int m_useQuaternion;     // 244
    quaternion m_quaternion; // 248
    vector3 m_angles;        // 264
    CPhysics* m_physics;     // 276
    char pad118[324 - 280];
    CMode* m_mode;           // 324
    char pad148[608 - 328];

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
    virtual void SetState(int state); // +608

    const vector3& Position() const { return m_position; }
    vector3 Rotations() const {
        if (m_useQuaternion) {
            return BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
    vector3& Velocity() {
        if (m_physics == 0) {
            AddPhysics__6CActorFv(this);
        }
        return m_physics->m_velocity;
    }
    bool NoMode() const { return m_mode == 0; }
    int Mode() const {
        int id = 0;
        if (!NoMode()) {
            id = m_mode->m_id;
        }
        return id;
    }
    bool IsKnockedBack() const {
        bool result = false;
        if (Mode() == 105 || Mode() == 106) {
            result = true;
        }
        return result;
    }
};

struct CPlayerObject : CActor {
    char pad264[1104 - 612];
    float m_knockSpeed;  // 1104
    float m_knockTime;   // 1108
    char pad458[2704 - 1112];
    int m_hitCount;      // 2704
    float m_hitTimer;    // 2708
};

extern "C" {
int IsOnWaterSurface__13CPlayerObjectCFv(CPlayerObject*);
void SetRotations__6CActorFRC7radian3(CActor*, const vector3&);
void SetVelocityOverride__13CPlayerObjectFRC7vector3fi(CPlayerObject*, float, const vector3&, int);
}

extern "C" void HandleFlinch__13CPlayerObjectFRC7vector3(CPlayerObject* self, const vector3& source) {
    if (self->IsKnockedBack() || IsOnWaterSurface__13CPlayerObjectCFv(self)) {
        return;
    }
    vector3 direction = self->Position();
    direction -= source;
    direction.Normalize();
    bool fromBehind = ForwardInWorld__6CActorCFv(self).Dot(direction) > 0.0f;
    self->Velocity().Zero();
    vector3 push = direction * self->m_knockSpeed;
    int mode;
    if (fromBehind) {
        vector3 rotations = self->Rotations();
        rotations.y = direction.Yaw() + 3.1415927f;
        SetRotations__6CActorFRC7radian3(self, rotations);
        mode = 105;
    } else {
        vector3 rotations = self->Rotations();
        rotations.y = direction.Yaw();
        SetRotations__6CActorFRC7radian3(self, rotations);
        mode = 106;
    }
    SetVelocityOverride__13CPlayerObjectFRC7vector3fi(self, self->m_knockTime, push, 1);
    self->m_hitCount = 0;
    self->m_hitTimer = 0.5f;
    self->SetState(mode);
}
