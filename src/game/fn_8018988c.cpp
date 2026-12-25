// Vexx (GJXP51) - 0x8018988C - 0x80189BE4 (size 0x358)
//
// First-person look: turns the player and the view pitch from the stick.
// Built with -mps-float. Owns .rodata 0x8027C334-0x8027C350, so the float
// constants must stay literals.

struct dynamic_cast_info_type {
    const dynamic_cast_info_type* m_parent;
};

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
struct CLevel;

extern "C" {
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
CActor* Camera__6CLevelCFi(CLevel*, int);
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
    const dynamic_cast_info_type* target, const dynamic_cast_info_type* base);
extern const dynamic_cast_info_type m_dynamic_cast_info__13CJinxedCamera;
}

struct safe_ptr {
    int m_links[2];
    CActor* m_actor; // 8
    bool IsEmpty() const { return m_actor == 0; }
};

struct CActor {
    char pad0[72];
    vector3 m_position;      // 72
    char pad54[88 - 84];
    CLevel* m_level;         // 88
    char pad5C[244 - 92];
    int m_useQuaternion;     // 244
    quaternion m_quaternion; // 248
    vector3 m_angles;        // 264
    char pad114[608 - 276];

    virtual const dynamic_cast_info_type* GetInfo(); // +8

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
    char pad264[1236 - 612];
    float m_pitchRate;     // 1236
    float m_4D8;
    float m_yawRate;       // 1244
    char pad4E0[1436 - 1248];
    float m_yawStep;       // 1436
    float m_pitchStep;     // 1440
    float m_stickX;        // 1444
    float m_stickY;        // 1448
    char pad5AC[2148 - 1452];
    safe_ptr m_camera;     // 2148
    char pad870[3036 - 2160];
    int m_lookTimer;       // 3036
    char padBE0[3416 - 3040];
    float m_lookYaw;       // 3416
    float m_lookPitch;     // 3420
    char padD60[3456 - 3424];
    int m_lookLocked;      // 3456

    void Look(float elapsed);
    CActor* Camera();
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
void link__t8safe_ptr1Z6CActorP6CActor(safe_ptr*, CActor*);
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const safe_ptr*);
void fn_801AB574(CActor*);
}

template <const dynamic_cast_info_type* Type>
static inline bool IsKindOf(CActor* actor) {
    bool result = false;
    const dynamic_cast_info_type* info = actor->GetInfo();
    const dynamic_cast_info_type* type = Type;
    if (type == info ||
        (info != 0 &&
         dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(
             type, info->m_parent) != 0)) {
        result = true;
    }
    return result;
}

template <const dynamic_cast_info_type* Type>
static inline CActor* ActorCast(CActor* actor) {
    if (actor != 0 && IsKindOf<Type>(actor)) {
        return actor;
    }
    return 0;
}

inline CActor* CPlayerObject::Camera() {
    safe_ptr* camera = &m_camera;
    if (camera->m_actor == 0) {
        link__t8safe_ptr1Z6CActorP6CActor(camera, ActorCast<&m_dynamic_cast_info__13CJinxedCamera>(Camera__6CLevelCFi(m_level, 0)));
    }
    return __opP6CActor__Ct8safe_ptr1Z6CActor(&m_camera);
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

extern "C" void fn_8018988C(CPlayerObject* self, float elapsed) {
    if (!self->m_lookLocked) {
        self->Look(elapsed);
    }
    const float forward = -1.0f;
    if (self->m_lookPitch > 1.4835298f) {
        self->m_lookPitch = 1.4835298f;
    } else if (self->m_lookPitch < -1.3962634f) {
        self->m_lookPitch = -1.3962634f;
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
    if (_g_JinxedGame->m_debugText) {
        Color color(255, 0, 255, 255);
        CDebugI_PrintToScreen_802269B0(lbl_80309C0C, lbl_8027A120, 10.0f, 300.0f, self->m_lookYaw);
    }
    UpdateFPCameraPosition__13CPlayerObjectFv(self);
    GetBlendedCamera__13CPlayerObjectFv(self)->m_flags |= 8;
    GetBlendedCamera__13CPlayerObjectFv(self)->m_flags |= 16;
    if (self->m_lookLocked) {
        self->m_lookTimer = 0;
        fn_801AB574(self->Camera());
    }
}
