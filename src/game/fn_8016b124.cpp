// Vexx (GJXP51) - fn_8016b124
// Address: 0x8016B124 - 0x8016B604 (size 0x4E0)
// Symbol: CalculateAirborneMovement__13CPlayerObjectFfi
//
// PS2 name: CPlayerObject::CalculateAirborneMovement (high)
// Built with -mps-float. Owns .rodata 0x8027A040-0x8027A04C, so the float constants must stay literals.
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

struct quaternion {
    float x, y, z, w;
};

struct CActor;
struct CPlayerObject;

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

extern "C" {
extern const vector3 m_ZeroVector__6CActor;

vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
vector3 ForwardInWorld__6CActorCFv(const CActor*);
vector3 RightwardInWorld__6CActorCFv(const CActor*);
void AddPhysics__6CActorFv(CActor*);
float CurrentRateOfDeceleration__13CPlayerObjectCFv(const CPlayerObject*); // top speed in the air
float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(const CPlayerObject*); // how far the stick is pushed
float AirControlSideAttenuation__13CPlayerObjectFv(const CPlayerObject*); // forward control in the air
float fn_8016A95C(const CPlayerObject*); // sideways control in the air
}

struct CActor {
    char pad0[244];
    int m_useQuaternion;     // 244
    quaternion m_quaternion; // 248
    vector3 m_angles;        // 264
    CPhysics* m_physics;     // 276

    const vector3& Velocity() const { return m_physics ? m_physics->m_velocity : m_ZeroVector__6CActor; }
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
};

struct CPlayerObject : CActor {
    char pad118[648 - 280];
    int m_autoRun;            // 648
    char pad28C[772 - 652];
    float m_accelerationTime; // 772
    char pad308[1444 - 776];
    float m_stickX;           // 1444
    float m_stickY;           // 1448
    char pad5AC[1472 - 1452];
    vector3 m_moveDirection;  // 1472
    char pad5CC[2808 - 1484];
    float m_topSpeed;         // 2808
    char padAFC[2816 - 2812];
    float m_frozenTime;       // 2816
    int m_2820;
    float m_2824;

    bool IsStickCentered() const { return m_stickX == 0.0f && m_stickY == 0.0f; }
    bool IsAutoRunning() const { return m_autoRun != 0; }
    float TopSpeed() const { return m_topSpeed != -1.0f ? m_topSpeed : CurrentRateOfDeceleration__13CPlayerObjectCFv(this); }
};

// Scales the part of a vector that points along an axis.
static inline void ScaleAlong(vector3& v, const vector3& axis, float scale) {
    float along = v.Dot(axis);
    v += axis * (along * scale - along);
}

// Accelerates the player towards the stick direction while in the air. Forward and sideways control are
// weighted separately, and the vertical speed is left alone.
extern "C" void CalculateAirborneMovement__13CPlayerObjectFfi(CPlayerObject* self, bool useStick, float dt) {
    float speed = 0.0f;
    self->m_2824 -= dt;
    if (self->m_frozenTime > speed) {
        return;
    }
    float topSpeed = self->TopSpeed();
    if (!self->IsStickCentered() || self->IsAutoRunning()) {
        speed = CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(self) * topSpeed;
    }
    vector3 velocity = self->Velocity();
    float acceleration = topSpeed / self->m_accelerationTime;
    acceleration *= dt;
    velocity.y = 0.0f;
    vector3 direction = self->m_moveDirection;
    if (useStick) {
        direction.x = self->m_stickX;
        direction.z = self->m_stickY;
        direction.RotateY(self->Rotations().y);
    }
    direction.SetLength(speed);
    vector3 delta = direction - velocity;
    if (delta.Length() > velocity.Length() / 50.0f) {
        delta.SetLength(acceleration);
        ScaleAlong(delta, ForwardInWorld__6CActorCFv(self), AirControlSideAttenuation__13CPlayerObjectFv(self));
        ScaleAlong(delta, RightwardInWorld__6CActorCFv(self), fn_8016A95C(self));
        velocity += delta;
        if (velocity.Length() > topSpeed) {
            velocity.SetLength(CurrentRateOfDeceleration__13CPlayerObjectCFv(self));
        }
        velocity.y = self->Velocity().y;
        self->Physics().m_velocity = velocity;
    }
}
