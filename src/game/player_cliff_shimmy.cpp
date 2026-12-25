// Vexx (GJXP51) - 0x80168B1C - 0x80168DB8 (size 0x29C)
//
// Per-frame camera handling: relaxes the height tracking rate and carries the
// camera along when the player stands on a moving platform or is being pushed.
// PS2 name: CPlayerObject::ManageCamera(float) (medium confidence)
// Built with -mps-float. Owns .rodata 0x80279EF8-0x80279F10, so the float
// constants must stay literals.

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3 operator-(const vector3& v) const { return vector3(x - v.x, y - v.y, z - v.z); }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
};

struct CAction {
    int m_type; // 0
};

struct CActor;

struct safe_ptr {
    int m_links[2];
    CActor* m_actor; // 8
};

extern "C" CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const safe_ptr*);

struct CPlatform {
    int m_0;
    safe_ptr m_actor; // 4
};

struct CActor {
    char pad0[52];
    unsigned int m_categories;  // 52
    char pad38[68 - 56];
    unsigned int m_state;       // 68
    vector3 m_position;         // 72
    char pad54[196 - 84];
    vector3 m_lastPosition;     // 196
    char padD0[324 - 208];
    CAction* m_action;          // 324
    char pad148[520 - 328];
    CPlatform* m_platform;      // 520

    const vector3& Position() const { return m_position; }
    const vector3& LastPosition() const { return m_lastPosition; }
    bool HasCategory(unsigned int mask) const { return (m_categories & mask) != 0; }
    bool HasState(unsigned int mask) const { return (m_state & mask) != 0; }
    int ActionType() const { return m_action != 0 ? m_action->m_type : 0; }
    CActor* Platform() const { return m_platform != 0 ? __opP6CActor__Ct8safe_ptr1Z6CActor(&m_platform->m_actor) : 0; }
};

struct CJinxedCamera {
    char pad0[72];
    vector3 m_position;   // 72
    char pad54[1320 - 84];
    float m_blendTime;    // 1320
    char pad52C[1476 - 1324];
    unsigned int m_flags; // 1476
};

struct CPlayerObject : CActor {
    char pad20C[1428 - 524];
    float m_horizontalSpeed;  // 1428
    char pad598[2124 - 1432];
    int m_carried;            // 2124
    char pad850[2172 - 2128];
    float m_lookAtOffset;     // 2172
    float m_carryOffset;      // 2176
    float m_trackingY;        // 2180
    float m_slowTrackingTime; // 2184
    float m_trackingRate;     // 2188
};

extern "C" {
extern const float lbl_8026D6B8; // length of one tick

void FloatBlend__FffRffi(float* value, int ticks, float current, float target, float rate);
int HasAnyModeFlags__6CActorCFi(const CActor*, int);
void AddFollowAdditionalMovement(CJinxedCamera*, const vector3&);
float DesiredLookAtYCoordinateOffset__13CPlayerObjectCFf(const CPlayerObject*, float); // desired look-at height
CJinxedCamera* GetBlendedCamera__13CPlayerObjectFv(CPlayerObject*);     // blended camera
CJinxedCamera* GetJinxedCamera__13CPlayerObjectFv(CPlayerObject*);     // game camera
int UserMovingCamera__13CJinxedCameraCFv(CJinxedCamera*);
float RunningDownhill__13CPlayerObjectCFv(const CPlayerObject*);
float RunningUphill__13CPlayerObjectCFv(const CPlayerObject*);
int IsOnWaterSurface__13CPlayerObjectCFv(const CPlayerObject*);
float CurrentRateOfDeceleration__13CPlayerObjectCFv(const CPlayerObject*); // current rate of deceleration
void UpdateCameraTrackingPosition__13CPlayerObjectFf(CPlayerObject*, float); // update the tracking position
void fn_801AC6D0(CJinxedCamera*, float);
}

static inline void Approach(float& value, float target, float rate, int ticks) { FloatBlend__FffRffi(&value, ticks, value, target, rate); }
static inline float Min(float a, float b) { return a <= b ? a : b; }

extern "C" void ManageCamera__13CPlayerObjectFf(CPlayerObject* self, float elapsed) {
    if (self->HasState(0x80000)) {
        CJinxedCamera* camera = GetBlendedCamera__13CPlayerObjectFv(self);
        if (camera) {
            camera->m_blendTime = 0.07f;
        }
    }
    if (self->m_slowTrackingTime > 0.0f || HasAnyModeFlags__6CActorCFi(self, 0x200000)) {
        self->m_trackingRate = 0.1f;
    } else {
        Approach(self->m_trackingRate, 1.0f, 0.2f, (int)(elapsed / lbl_8026D6B8));
    }
    self->m_slowTrackingTime -= elapsed;
    UpdateCameraTrackingPosition__13CPlayerObjectFf(self, elapsed);
    if (self->Platform() && !self->Platform()->HasCategory(2)) {
        vector3 movement = self->Position();
        movement -= self->LastPosition();
        AddFollowAdditionalMovement(GetJinxedCamera__13CPlayerObjectFv(self), movement);
        fn_801AC6D0(GetJinxedCamera__13CPlayerObjectFv(self), 0.5f);
    } else if (!IsOnWaterSurface__13CPlayerObjectCFv(self) && (RunningUphill__13CPlayerObjectCFv(self) > 0.1f || RunningDownhill__13CPlayerObjectCFv(self) > 0.1f) && !UserMovingCamera__13CJinxedCameraCFv(GetJinxedCamera__13CPlayerObjectFv(self))) {
        vector3 movement = self->Position();
        movement -= self->LastPosition();
        movement.x = 0.0f;
        movement.z = 0.0f;
        AddFollowAdditionalMovement(GetJinxedCamera__13CPlayerObjectFv(self), movement);
        fn_801AC6D0(GetJinxedCamera__13CPlayerObjectFv(self), 0.5f);
    }
}
