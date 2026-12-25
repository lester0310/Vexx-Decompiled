// Vexx (GJXP51) - 0x80182058 - 0x8018228C (size 0x234)
//
// Updates the height the camera follows: blends the look-at and carry offsets,
// then lifts the camera when it is close above a moving player.
// PS2 name: CPlayerObject::UpdateCameraTrackingYCoordinate(float, float)
// Built with -mps-float. The constants stay in the shared .rodata.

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

extern "C" {
extern const float lbl_8027BFD8; // 0.035f
extern const float lbl_8027BFDC; // 0.25f
extern const float lbl_8027BFE0; // 0.75f
extern const float lbl_8027BFE4; // 0.0f
extern const float lbl_8027BFE8; // 0.1f
extern const float lbl_8027BFEC; // 1.0f
extern const float lbl_8027BFF0; // 5.0f
extern const float lbl_8027BFF4; // 0.2f
}

extern "C" void UpdateCameraTrackingYCoordinate__13CPlayerObjectFff(CPlayerObject* self, float desired, float elapsed) {
    float target = DesiredLookAtYCoordinateOffset__13CPlayerObjectCFf(self, desired);
    float rate = lbl_8027BFD8;
    if (self->ActionType() == 56) {
        rate = lbl_8027BFDC;
    }
    int ticks = (int)(elapsed / lbl_8026D6B8);
    Approach(self->m_lookAtOffset, target, rate, ticks);
    float carry = lbl_8027BFE0;
    if (!self->m_carried) {
        carry = lbl_8027BFE4;
    }
    Approach(self->m_carryOffset, carry, lbl_8027BFE8, ticks);
    if (self->m_trackingRate < lbl_8027BFEC) {
        Approach(self->m_trackingY, self->Position().y + self->m_lookAtOffset + self->m_carryOffset, self->m_trackingRate, 1);
    } else {
        self->m_trackingY = self->Position().y + self->m_lookAtOffset + self->m_carryOffset;
    }
    if (self->ActionType() == 27) {
        self->m_trackingY = self->Position().y;
        GetBlendedCamera__13CPlayerObjectFv(self)->m_flags |= 16;
    }
    if (GetJinxedCamera__13CPlayerObjectFv(self) && !UserMovingCamera__13CJinxedCameraCFv(GetJinxedCamera__13CPlayerObjectFv(self)) && RunningDownhill__13CPlayerObjectCFv(self) != lbl_8027BFE4) {
        const float& limit = lbl_8027BFF0;
        if (GetJinxedCamera__13CPlayerObjectFv(self)->m_position.y - self->Position().y < limit) {
            float speed = Min(self->m_horizontalSpeed / CurrentRateOfDeceleration__13CPlayerObjectCFv(self), lbl_8027BFEC);
            float height = speed * lbl_8027BFF4 * RunningDownhill__13CPlayerObjectCFv(self);
            AddFollowAdditionalMovement(GetJinxedCamera__13CPlayerObjectFv(self), vector3(lbl_8027BFE4, height, lbl_8027BFE4));
        }
    }
}
