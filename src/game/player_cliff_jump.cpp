// Vexx (GJXP51) - 0x8016A064 - 0x8016A2E8 (size 0x284)
//
// Slows the player down using the grip of the surface underfoot and removes any
// sideways speed. Returns the speed along the heading before slowing.
// PS2 name: CPlayerObject::ReduceVelocity(float)
// Built with -mps-float. Owns .rodata 0x80279F84-0x80279F90, so the float
// constants must stay literals.

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    vector3 operator*(float s) const { return vector3(x * s, y * s, z * s); }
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
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
};

struct CActor;

extern "C" {
extern const vector3 m_ZeroVector__6CActor;
void AddPhysics__6CActorFv(CActor*);
}

struct CPhysics {
    char pad0[20];
    float m_traction;   // 20
    float m_18;
    vector3 m_velocity; // 28
};

struct CActor {
    char pad0[276];
    CPhysics* m_physics; // 276

    const vector3& Velocity() const { return m_physics != 0 ? m_physics->m_velocity : m_ZeroVector__6CActor; }
    vector3& Velocity() {
        if (m_physics == 0) {
            AddPhysics__6CActorFv(this);
        }
        return m_physics->m_velocity;
    }
};

struct CPlayerObject : CActor {
    char pad118[1428 - 280];
    float m_horizontalSpeed; // 1428
    char pad598[2356 - 1432];
    vector3 m_heading;       // 2356
    vector3 m_sideways;      // 2368

    void StopSideways() {
        vector3& velocity = Velocity();
        velocity += m_sideways * (0.0f - velocity.Dot(m_sideways));
    }
};

extern "C" {
float FrictionUnderfoot__13CPlayerObjectCFv(const CPlayerObject*); // friction underfoot
float CurrentRateOfDeceleration__13CPlayerObjectCFv(const CPlayerObject*); // current rate of deceleration
float CurrentMaxHorizontalVelocity__13CPlayerObjectCFv(const CPlayerObject*); // current maximum horizontal velocity
}

static inline float Min(float a, float b) { return a <= b ? a : b; }
static inline float Max(float a, float b) { return a >= b ? a : b; }
static inline float Abs(float v) { return v < 0.0f ? -v : v; }

// Moves a speed towards zero by at most step.
static inline float Decay(float speed, float step) {
    if (Abs(speed) <= 0.001f) {
        return 0.0f;
    }
    if (speed > 0.0f) {
        return Max(speed - step, 0.0f);
    }
    return Min(speed + step, 0.0f);
}

extern "C" float ReduceVelocity__13CPlayerObjectFf(CPlayerObject* self, float elapsed) {
    const CPlayerObject* player = self;
    float speed = player->Velocity().Dot(self->m_heading);
    float traction = FrictionUnderfoot__13CPlayerObjectCFv(self) * self->m_physics->m_traction;
    float rate = CurrentRateOfDeceleration__13CPlayerObjectCFv(self) / CurrentMaxHorizontalVelocity__13CPlayerObjectCFv(self);
    float step = rate * Min(traction, 1.0f) * elapsed;
    if (traction >= 1.0f) {
        vector3& velocity = self->Velocity();
        velocity.x = velocity.y = velocity.z = 0.0f;
    } else {
        float after = Decay(self->m_horizontalSpeed, step);
        float scale = after != 0.0f ? after / self->m_horizontalSpeed : 0.0f;
        self->Velocity() *= scale;
        self->StopSideways();
    }
    return speed;
}
