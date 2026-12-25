// Vexx (GJXP51) - 0x8016D0F8 - 0x8016D41C (size 0x324)
//
// First-person look state (mode 63): turns the player and the view pitch from
// the stick, then records the eye position for the camera. See also
// fn_8018988c, which shares most of this code.
// Built with -mps-float. Owns .rodata 0x8027A130-0x8027A148, so the float
// constants must stay literals.

struct quaternion {
    float x, y, z, w;
};

struct Color {
    unsigned char r, g, b, a;
    Color(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) { a = a_; r = r_; g = g_; b = b_; }
};

extern "C" void x_sincos__FfRfRf(float angle, float& s, float& c);

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3& operator+=(const vector3& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    void RotateX(float angle) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        float y0 = y;
        float z0 = z;
        y = c * y0 - s * z0;
        z = c * z0 + s * y0;
    }
    void RotateY(float angle) {
        float s, c;
        x_sincos__FfRfRf(angle, s, c);
        float x0 = x;
        float z0 = z;
        x = c * x0 + s * z0;
        z = c * z0 - s * x0;
    }
};

struct CActor;

extern "C" {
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
    char pad114[608 - 276];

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
};

struct CMiniGameAI {
    char pad0[1476];
    unsigned int m_flags; // 1476
};

struct CJinxedGame {
    char pad0[304];
    int m_debugText; // 304
};

struct CPlayerObject : CActor {
    char pad264[1232 - 612];
    float m_minPitch;      // 1232
    float m_pitchRate;     // 1236
    float m_4D8;
    float m_yawRate;       // 1244
    char pad4E0[1436 - 1248];
    float m_yawStep;       // 1436
    float m_pitchStep;     // 1440
    float m_stickX;        // 1444
    float m_stickY;        // 1448
    char pad5AC[3416 - 1452];
    float m_lookYaw;       // 3416
    float m_lookPitch;     // 3420
    char padD60[3456 - 3424];
    int m_lookLocked;      // 3456
    char padD84[3856 - 3460];
    vector3 m_eye;         // 3856
    int m_eyeValid;        // 3868

    void Look(float elapsed);
    void SetEye(vector3 point) {
        m_eye = point;
        m_eyeValid = 1;
    }
};

extern "C" {
extern CJinxedGame* _g_JinxedGame;
extern char lbl_80309C0C[];
extern const char lbl_8027A120[];
extern const vector3 lbl_8031E3C0; // eye offset

float x_ModAngle2__Ff(float);
void SetRotations__6CActorFRC7radian3(CActor*, const vector3&);
void CDebugI_PrintToScreen_802269B0(void*, const char*, float, float, ...);
void UpdateFPCameraPosition__13CPlayerObjectFv(CPlayerObject*);
CMiniGameAI* GetBlendedCamera__13CPlayerObjectFv(CPlayerObject*);
}

inline void CPlayerObject::Look(float elapsed) {
    float yawRate = m_yawRate;
    if (m_stickX == 0.0f) {
        m_yawStep = 0.0f;
    } else {
        m_yawStep = yawRate * 0.017453292f * -m_stickX * elapsed;
    }
    m_lookYaw = x_ModAngle2__Ff(m_lookYaw + m_yawStep);
    float pitchRate = m_pitchRate;
    if (m_stickY == 0.0f) {
        m_pitchStep = 0.0f;
    } else {
        m_pitchStep = pitchRate * 0.017453292f * m_stickY * elapsed;
    }
    m_lookPitch += m_pitchStep;
}

extern "C" void FirstPersonWaterAdvance__13CPlayerObjectFR6CActorf(CPlayerObject* self, float elapsed) {
    if (!self->m_lookLocked) {
        self->Look(elapsed);
    }
    const float forward = -1.0f;
    const float maxPitch = 1.4835298f;
    float minPitch = self->m_minPitch * 0.017453292f;
    if (self->m_lookPitch > maxPitch) {
        self->m_lookPitch = maxPitch;
    } else if (self->m_lookPitch < minPitch) {
        self->m_lookPitch = minPitch;
    }
    vector3 rotations = self->Rotations();
    rotations.y += self->m_yawStep;
    SetRotations__6CActorFRC7radian3(self, rotations);
    self->m_yawStep = 0.0f;
    vector3 eye(0.0f, 0.0f, forward);
    eye.RotateX(self->m_lookPitch);
    eye.RotateY(rotations.y);
    eye += lbl_8031E3C0;
    eye += self->Position();
    self->SetEye(eye);
    if (_g_JinxedGame->m_debugText) {
        Color color(255, 0, 255, 255);
        CDebugI_PrintToScreen_802269B0(lbl_80309C0C, lbl_8027A120, 10.0f, 300.0f, self->m_lookYaw);
    }
    UpdateFPCameraPosition__13CPlayerObjectFv(self);
    GetBlendedCamera__13CPlayerObjectFv(self)->m_flags |= 8;
    GetBlendedCamera__13CPlayerObjectFv(self)->m_flags |= 16;
    if (self->m_lookLocked) {
        self->SetState(63);
    }
}
