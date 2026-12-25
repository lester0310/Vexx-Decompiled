// Vexx (GJXP51) - 0x80169CA0 - 0x80169F58 (size 0x2B8)
//
// Moves the speed along the heading towards the desired speed, using the grip
// of the surface underfoot. When sliding, the target is a standstill.
// PS2 name: CPlayerObject::AccelerateToDesiredHorizontalVelocity(float, float)
// Built with -mps-float. Owns .rodata 0x80279F6C-0x80279F78, so the float
// constants must stay literals.

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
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
    // Changes the length of the part that points along a direction.
    void SetComponent(const vector3& direction, float length) { *this += direction * (length - Dot(direction)); }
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

struct CCollision;

struct CPlayerObject : CActor {
    char pad118[680 - 280];
    float m_acceleration;       // 680
    char pad2AC[1184 - 684];
    float m_waterAcceleration;  // 1184
    char pad4A4[2120 - 1188];
    float m_desiredSpeed;       // 2120
    char pad84C[2220 - 2124];
    int m_surface;              // 2220
    char pad8B0[2248 - 2224];
    char m_ground[2356 - 2248]; // 2248, a CCollision
    vector3 m_heading;          // 2356

    const CCollision& Ground() const { return reinterpret_cast<const CCollision&>(m_ground); }
};

extern "C" {
float FrictionUnderfoot__13CPlayerObjectCFv(const CPlayerObject*); // friction underfoot
float CurrentRateOfDeceleration__13CPlayerObjectCFv(const CPlayerObject*); // current rate of deceleration
float CurrentMaxHorizontalVelocity__13CPlayerObjectCFv(const CPlayerObject*); // current maximum horizontal velocity
int SlidesOnSurface__13CPlayerObjectCFRC10CCollision(const CPlayerObject*, const CCollision&);
}

static inline float Min(float a, float b) { return a <= b ? a : b; }
static inline float Abs(float v) { return v < 0.0f ? -v : v; }

extern "C" void AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(CPlayerObject* self, float elapsed, float speed) {
    const CPlayerObject* player = self;
    float traction = FrictionUnderfoot__13CPlayerObjectCFv(self) * self->m_physics->m_traction;
    float forward = player->Velocity().Dot(self->m_heading);
    float current = speed;
    if (current <= 0.0f) {
        current = forward;
    }
    int slides = SlidesOnSurface__13CPlayerObjectCFRC10CCollision(self, self->Ground());
    float desired = slides ? 0.0f : self->m_desiredSpeed;
    float change = desired - current;
    float acceleration = self->m_surface == 2 ? self->m_waterAcceleration : self->m_acceleration;
    float deceleration = CurrentRateOfDeceleration__13CPlayerObjectCFv(self);
    float rate = change > 0.0f ? deceleration / acceleration : deceleration / CurrentMaxHorizontalVelocity__13CPlayerObjectCFv(self);
    float gain = rate * Min(traction, 1.0f);
    if (slides) {
        gain = rate * 0.3f;
    }
    float step = gain * elapsed;
    if (Abs(change) <= step) {
        self->Velocity().SetComponent(self->m_heading, desired);
    } else if (change > 0.0f) {
        self->Velocity().SetComponent(self->m_heading, current + step);
    } else {
        self->Velocity().SetComponent(self->m_heading, current - step);
    }
}
