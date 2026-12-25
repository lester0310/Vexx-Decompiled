// Vexx (GJXP51) - player_dive_strike
// Address: 0x8018228C - 0x80182754 (size 0x4C8)
// Symbol: UpdateCameraTrackingPosition__13CPlayerObjectFf
//
// PS2 name: CPlayerObject::UpdateCameraTrackingPosition (high). The unit name is historical.
// Built with -mps-float. Owns .rodata 0x8027BFF8-0x8027C014, so the float constants must stay literals.
// Member names are descriptive.

extern "C" {
float x_sqrt__Ff(float);
float x_1oversqrt__Ff(float);
}

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3 operator-(const vector3& v) const { return vector3(x - v.x, y - v.y, z - v.z); }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    void Clear() { x = y = z = 0.0f; }
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    bool SetLength(float newLength) {
        float length = Length();
        *this *= length > 0.0f ? newLength / length : 0.0f;
        return length > 0.0f;
    }
    // Falls back to a scaled copy when the vector is too short to normalise directly.
    bool Normalize() {
        float lengthSquared = LengthSquared();
        if (lengthSquared >= 1e-07f) {
            lengthSquared = x_1oversqrt__Ff(lengthSquared); // same variable, now the scale
            *this *= lengthSquared;
            return true;
        }
        float bigX = x * 1e+06f;
        float bigY = y * 1e+06f;
        float bigZ = z * 1e+06f;
        lengthSquared = bigX * bigX + bigY * bigY + bigZ * bigZ;
        if (lengthSquared >= 1e-07f) {
            lengthSquared = x_1oversqrt__Ff(lengthSquared);
            Set(bigX * lengthSquared, bigY * lengthSquared, bigZ * lengthSquared);
            return true;
        }
        return false;
    }
};

struct CActor;
struct CPlayerObject;

struct safe_ptr {
    CActor* m_actor;
};

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

struct CActor {
    char pad0[72];
    vector3 m_position;     // 72
    char pad54[196 - 84];
    vector3 m_lastPosition; // 196
    char padD0[276 - 208];
    CPhysics* m_physics;    // 276

    const vector3& LastPosition() const { return m_lastPosition; }
    const vector3& Position() const { return m_position; }
    const vector3& Velocity() const;
};

struct CPlayerObject : CActor {
    char pad118[672 - 280];
    float m_runSpeed;         // 672
    char pad2A4[1784 - 676];
    safe_ptr m_cameraTarget;  // 1784
    char pad6FC[2160 - 1788];
    vector3 m_trackingOffset; // 2160
    char pad87C[2460 - 2172];
    int m_holdTracking;       // 2460
};

extern "C" {
extern const vector3 m_ZeroVector__6CActor;
extern const float lbl_8026D6B8; // length of one frame
CActor* __opP6CActor__Ct8safe_ptr1Z6CActor(const safe_ptr*);
CPlayerObject* GetJinxedCamera__13CPlayerObjectFv(const CPlayerObject*);
float RunningUphill__13CPlayerObjectCFv(const CPlayerObject*);
float RunningDownhill__13CPlayerObjectCFv(const CPlayerObject*);
CActor* GetBlendedCamera__13CPlayerObjectFv(const CPlayerObject*);           // the blended camera
void UpdateCameraTrackingYCoordinate__13CPlayerObjectFff(CPlayerObject*, float, float); // UpdateCameraTrackingYCoordinate
vector3 LinearVector3Blend__FRC7vector3RC7vector3fi(const vector3& from, const vector3& to, float t, int steps); // LinearVector3Blend
}

inline const vector3& CActor::Velocity() const { return m_physics ? m_physics->m_velocity : m_ZeroVector__6CActor; }

static inline float Max(float a, float b) { return a >= b ? a : b; }
static inline float Min(float a, float b) { return a <= b ? a : b; }

// Moves the point the camera tracks ahead of the player. The lead grows with speed and shrinks when the
// player runs towards the camera.
extern "C" void UpdateCameraTrackingPosition__13CPlayerObjectFf(CPlayerObject* self, float dt) {
    if (GetJinxedCamera__13CPlayerObjectFv(self) && __opP6CActor__Ct8safe_ptr1Z6CActor(&GetJinxedCamera__13CPlayerObjectFv(self)->m_cameraTarget) != self) {
        self->m_trackingOffset.Clear();
    } else {
        float speed = self->Velocity().Length();
        float amount = 0.0f;
        if (self->m_holdTracking == 0) {
            amount = speed > self->m_runSpeed ? 1.0f : speed / self->m_runSpeed;
        }
        if (RunningUphill__13CPlayerObjectCFv(self) > 0.1f) {
            amount *= 1.0f - RunningUphill__13CPlayerObjectCFv(self);
        } else if (RunningDownhill__13CPlayerObjectCFv(self) > 0.1f) {
            amount *= 1.0f - RunningDownhill__13CPlayerObjectCFv(self);
        }
        amount = Max(amount, 0.0f);
        amount = Min(amount, 1.0f);
        vector3 offset = self->Position() - self->LastPosition();
        if (speed > 0.001f) {
            vector3 camera = GetBlendedCamera__13CPlayerObjectFv(self)->Position();
            vector3 view = camera - self->Position();
            vector3 heading = self->Velocity();
            view.Normalize();
            heading.Normalize();
            amount *= 1.0f - Max(0.0f, heading.Dot(view));
        }
        offset.SetLength(amount * 2.0f);
        self->m_trackingOffset = LinearVector3Blend__FRC7vector3RC7vector3fi(self->m_trackingOffset, offset, 0.025f, (int)(dt / lbl_8026D6B8));
    }
    UpdateCameraTrackingYCoordinate__13CPlayerObjectFff(self, self->Velocity().y, dt);
}
