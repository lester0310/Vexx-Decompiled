// Vexx (GJXP51) - 0x8016AAAC - 0x8016ADB8 (size 0x30C)
// CPlayerObject::CalculateGlidingVelocity(float)
//
// Built with -mps-float. Owns .rodata 0x8027A004-0x8027A014 (0, 10, 300, 320),
// so those constants must stay literals.

struct quaternion {
    float x, y, z, w;
};

static inline float Min(float a, float b) { return a <= b ? a : b; }
static inline float Max(float a, float b) { return a >= b ? a : b; }
static inline float Abs(float v) { return v < 0.0f ? -v : v; }

extern "C" float x_sqrt__Ff(float);

struct vector3 {
    float x, y, z;

    float Length() const { return x_sqrt__Ff(x * x + y * y + z * z); }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    vector3& SetLength(float target) {
        float length = Length();
        float scale = length > 0.0f ? target / length : 0.0f;
        return *this *= scale;
    }
};

extern "C" {
extern char lbl_80309C0C[];
extern const char lbl_80279FE8[];
extern const char lbl_80279FF4[];
extern const vector3 m_ZeroVector__6CActor;

vector3 ForwardInWorld__6CActorCFv(const void*);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion*);
void CDebugI_PrintToScreen_802269B0(void*, const char*, float, float, ...);
void AddPhysics__6CActorFv(void*);
}

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

struct CPlayerObject {
    void CalculateGlidingVelocity(float elapsed);

    char pad0[244];
    int m_useQuaternion;     // 244
    quaternion m_quaternion; // 248
    vector3 m_angles;        // 264
    CPhysics* m_physics;     // 276
    char pad118[924];
    float m_maxGlideSpeed;   // 1204
    float m_glideAccel;      // 1208
    float m_glideFall;       // 1212
    char pad4C0[232];
    float m_stickY;          // 1448
    char pad5AC[780];
    float m_glideSpeed;      // 2232

    vector3 Rotations() const {
        if (m_useQuaternion != 0) {
            return BuildAngles__15CSchizoRotationFRC10quaternion(&m_quaternion);
        }
        return m_angles;
    }
    const vector3& Velocity() const { return m_physics ? m_physics->m_velocity : m_ZeroVector__6CActor; }
};

void CPlayerObject::CalculateGlidingVelocity(float elapsed) {
    float zero = 0.0f;
    if (m_stickY < zero) {
        m_glideSpeed += -m_stickY * m_glideAccel * elapsed;
    } else if (m_stickY > zero) {
        m_glideSpeed -= Abs(m_stickY) * m_glideAccel * elapsed;
    } else if (m_glideSpeed < 10.0f) {
        float speed = m_glideSpeed + elapsed;
        elapsed = speed;
        m_glideSpeed = elapsed;
        m_glideSpeed = Min(elapsed, 10.0f);
    }
    m_glideSpeed = Max(m_glideSpeed, zero);
    m_glideSpeed = Min(m_glideSpeed, m_maxGlideSpeed);
    CDebugI_PrintToScreen_802269B0(lbl_80309C0C, lbl_80279FE8, 10.0f, 300.0f, m_glideSpeed);

    vector3 forward = ForwardInWorld__6CActorCFv(this);
    forward.SetLength(m_glideSpeed);
    vector3 velocity = forward;

    CDebugI_PrintToScreen_802269B0(lbl_80309C0C, lbl_80279FF4, 10.0f, 320.0f, Rotations().x);
    if (Rotations().x <= 0.0f) {
        velocity.y = Min(m_glideFall, forward.y);
    } else if (m_glideSpeed <= 0.0f) {
        velocity.y = Max(Velocity().y, m_glideFall);
    }
    if (m_physics == 0) {
        AddPhysics__6CActorFv(this);
    }
    m_physics->m_velocity = velocity;
}
