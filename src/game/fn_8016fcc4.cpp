// Vexx (GJXP51) - fn_8016fcc4
// Address: 0x8016FCC4 - 0x8017019C (size 0x4D8)
// Symbol: UnderwaterSwimAdvance__13CPlayerObjectFR6CActorf
//
// PS2 name: CPlayerObject::UnderwaterSwimAdvance(CActor&, float) (medium)
// Built with -mps-float. Owns .rodata 0x8027A234-0x8027A25C, so the float constants must stay literals.
// Member names are descriptive.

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
};

struct quaternion {
    float x, y, z, w;
};

struct CActor;
struct CPlayerObject;

struct CAnimation {
    int m_mode;     // 0
    int m_previous; // 4
    char pad8[16 - 8];
    float m_time;   // 16
};

struct CPhysics {
    char pad0[40];
    vector3 m_force; // 40

    void AddForce(const vector3& force) { m_force += force; }
};

extern "C" {
extern const float lbl_8026D6B8; // length of a tick

vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
vector3 ForwardInWorld__6CActorCFv(const CActor*);
void SetRotations__6CActorFRC7radian3(CActor*, const vector3&);
float x_ModAngle2__Ff(float);
void fn_80117474(float& value, int ticks, float from, float to, float rate); // blends an angle
float SwimForceScale__13CPlayerObjectFv(CPlayerObject*); // swim force scale
float SwimmingTurnRate__13CPlayerObjectFv(CPlayerObject*); // turn rate
bool fn_80196C74(CPlayerObject*);  // out of the water
void Bank__13CPlayerObjectFfff(CPlayerObject*, float, float, float); // banks the body
void UpdateSwimForce__13CPlayerObjectFv(CPlayerObject*); // updates the swim force
void GoFromSwimmingToStanding__13CPlayerObjectFv(CPlayerObject*); // goes from swimming to standing
}

static inline float ToRadians(float degrees) { return degrees * 0.017453292f; }
static inline float Abs(float v) { return v < 0.0f ? -v : v; }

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
    char pad0[244];
    int m_useQuaternion;     // 244
    quaternion m_quaternion; // 248
    vector3 m_angles;        // 264
    CPhysics* m_physics;     // 276
    char pad118[324 - 280];
    CAnimation* m_animation; // 324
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
    virtual void SetMode(int mode); // +608

    bool HasNoAnimation() const { return m_animation == 0; }
    int Mode() const { return m_animation ? m_animation->m_mode : 0; }
    int PreviousMode() const { return HasNoAnimation() ? 0 : m_animation->m_previous; }
    float ModeTime() const { return !HasNoAnimation() ? m_animation->m_time : 0.0f; }
    vector3 Rotations() const {
        if (m_useQuaternion) {
            return BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
};

struct CPlayerObject : CActor {
    char pad264[956 - 612];
    float m_bankRate;      // 956
    float m_pitchRate;     // 960
    float m_pitchRateMax;  // 964
    char pad3C8[996 - 968];
    float m_suitPitchRate;    // 996
    float m_suitPitchRateMax; // 1000
    char pad3EC[1436 - 1004];
    float m_turn;          // 1436
    int m_1440;
    float m_stickX;        // 1444
    float m_stickY;        // 1448
    char pad5AC[2220 - 1452];
    int m_suit;            // 2220
    char pad8B0[3144 - 2224];
    int m_leaveWater;      // 3144
    char padC4C[3236 - 3148];
    float m_swimForce;     // 3236
};

static inline void ApplyTurn(CPlayerObject* self, float limit) {
    if (self->m_turn != 0.0f) {
        vector3 rotations = self->Rotations();
        float yaw = rotations.y;
        float turn = x_ModAngle2__Ff(self->m_turn);
        self->m_turn = turn;
        if (limit != 0.0f) {
            if (Abs(turn) > limit) {
                if (turn < 0.0f) {
                    limit = -limit;
                }
                self->m_turn = turn - limit;
                yaw += limit;
            } else {
                yaw += turn;
                self->m_turn = 0.0f;
            }
        } else {
            yaw += turn;
        }
        rotations.y = yaw;
        SetRotations__6CActorFRC7radian3(self, rotations);
    }
}

static inline void BlendPitch(CPlayerObject* self, float pitch, float dt) {
        vector3 rotations = self->Rotations();
        float current = rotations.x;
        float x = current;
        bool suited = self->m_suit == 3;
        float low = self->m_pitchRate;
        if (suited) {
            low = self->m_suitPitchRate;
        }
        float high = self->m_pitchRateMax;
        if (suited) {
            high = self->m_suitPitchRateMax;
        }
        float range = high - low;
        range = low + range * SwimForceScale__13CPlayerObjectFv(self);
        fn_80117474(x, (int)(dt / lbl_8026D6B8), current, pitch, range);
        rotations.x = x;
        SetRotations__6CActorFRC7radian3(self, rotations);
}

// Maps a stick axis from -1..1 to low..high.
static inline float FromStick(float low, float high, float v) { return (high - low) * ((v + 1.0f) * 0.5f) + low; }

// Per-frame update while swimming under water: pitches with the stick, picks the matching animation,
// turns, banks and pushes the player forward, and leaves the water at the surface.
extern "C" void UnderwaterSwimAdvance__13CPlayerObjectFR6CActorf(CPlayerObject* self, float dt) {
    if (self->PreviousMode() == 92 && self->ModeTime() < 0.02f) {
        vector3 rotations = self->Rotations();
        rotations.x = -1.3962634f;
        SetRotations__6CActorFRC7radian3(self, rotations);
    }
    float pitch = ToRadians(FromStick(-80.0f, 80.0f, self->m_stickY));
    BlendPitch(self, pitch, dt);
    if (Abs(pitch) < 0.1f) {
        int mode = self->m_suit == 3 ? 216 : 66;
        if (self->Mode() != mode) {
            self->SetMode(mode);
            return;
        }
    } else if (pitch < 0.0f) {
        int mode = self->m_suit == 3 ? 218 : 67;
        if (self->Mode() != mode) {
            self->SetMode(mode);
            return;
        }
    } else {
        int mode = self->m_suit == 3 ? 217 : 68;
        if (self->Mode() != mode) {
            self->SetMode(mode);
            return;
        }
    }
    float rate = SwimmingTurnRate__13CPlayerObjectFv(self);
    if (self->m_stickX != 0.0f) {
        self->m_turn = ToRadians(rate) * -self->m_stickX * dt;
    } else {
        self->m_turn = 0.0f;
    }
    ApplyTurn(self, 0.0f);
    Bank__13CPlayerObjectFfff(self, self->m_bankRate, 0.03f, dt);
    UpdateSwimForce__13CPlayerObjectFv(self);
    if (self->m_swimForce != 0.0f) {
        CPhysics* physics = self->m_physics;
        physics->AddForce(ForwardInWorld__6CActorCFv(self) * self->m_swimForce);
    } else {
        int mode = self->m_suit == 3 ? 219 : 65;
        self->SetMode(mode);
    }
    if (fn_80196C74(self)) {
        if (self->m_suit == 3) {
            self->m_leaveWater = 1;
            self->SetMode(70);
        } else {
            self->SetMode(63);
        }
    } else {
        GoFromSwimmingToStanding__13CPlayerObjectFv(self);
    }
}
