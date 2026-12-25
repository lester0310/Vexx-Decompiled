// Vexx (GJXP51) - 0x80170988 - 0x80170D80 (size 0x3F8)
// CPlayerObject::PoleDownAdvance(CActor&, float) by PS2 name match (medium)
//
// Built with -mps-float. Owns .rodata 0x8027A294-0x8027A2B4, so those constants
// must stay literals.

extern "C" float x_sqrt__Ff(float);

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

struct vector3 {
    float x, y, z;

    float Length() const { return x_sqrt__Ff(x * x + y * y + z * z); }
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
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

struct radian3 {
    float x, y, z;
};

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

struct CFalling {
    char pad0[16];
    float m_speed; // 16
};

struct CPole {
    char pad0[46];
    unsigned char m_active; // 46
};

struct CActor {
    char pad0[72];
    vector3 m_position;   // 72
    char pad54[324 - 84];
    CFalling* m_falling;  // 324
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
    virtual void SetState(int state); // +608
};

struct CPlayerObject : CActor {
    char pad264[1444 - 612];
    float m_stickX;       // 1444
    float m_stickY;       // 1448
    char pad5AC[2660 - 1452];
    int m_hand;           // 2660
    char padA68[2704 - 2664];
    CPole* m_pole;        // 2704
    float m_poleTimer;    // 2708
    vector3 m_grip[3];    // 2712
    float m_poleAngle;    // 2748
    char padAC0[2896 - 2752];
    int m_atPoleEnd;      // 2896

    float Speed() const { return m_falling ? m_falling->m_speed : 0.0f; }
    const vector3& Position() const { return m_position; }
};

extern "C" {
extern float lbl_802A7B04; // degrees per second

void KeepOnPoleWhileClimbingIt__13CPlayerObjectFv(CPlayerObject*);
void TurnPlayerByRadians__13CPlayerObjectFf(CPlayerObject*, float);
vector3 PositionBetweenHandsOnPole__13CPlayerObjectCFv(CPlayerObject*);
int Move__6CActorFRC7vector3P18CCollisionSubspacei(CPlayerObject*, const vector3&, void*, int);
void GetRotations__6CActorCFP7radian3(const CPlayerObject*, radian3*);
float fn_80196DEC(CPlayerObject*, CPole*);
void SetRotations__6CActorFRC7radian3(CPlayerObject*, const radian3&);
void SetPosition__6CActorFRC7vector3(CPlayerObject*, const vector3&);
float ComputeRelativeToPoleYaw__13CPlayerObjectCFPC6CActor(CPlayerObject*, CPole*);
void MoveActiveHandPoleClimbing__13CPlayerObjectFf(CPlayerObject*, float);
vector3 ForwardInWorld__6CActorCFv(const CPlayerObject*);
void SetVelocityOverride__13CPlayerObjectFRC7vector3fi(CPlayerObject*, float, const vector3&, int);

void PoleDownAdvance__13CPlayerObjectFR6CActorf(CPlayerObject* self, float elapsed) {
    KeepOnPoleWhileClimbingIt__13CPlayerObjectFv(self);
    if (self->Speed() < 0.01f) {
        return;
    }
    if (!self->m_pole->m_active) {
        self->SetState(1);
        return;
    }
    float startY = self->Position().y;
    if (Abs(self->m_stickX) > 0.3f) {
        TurnPlayerByRadians__13CPlayerObjectFf(self, self->m_stickX * (lbl_802A7B04 * 0.017453292f) * elapsed);
        vector3 grip = PositionBetweenHandsOnPole__13CPlayerObjectCFv(self);
        vector3 move = grip;
        move -= self->Position();
        if (!Move__6CActorFRC7vector3P18CCollisionSubspacei(self, move, 0, 0)) {
            if (self->m_pole == 0) {
                return;
            }
            radian3 rotations;
            GetRotations__6CActorCFP7radian3(self, &rotations);
            rotations.y = fn_80196DEC(self, self->m_pole);
            SetRotations__6CActorFRC7radian3(self, rotations);
            SetPosition__6CActorFRC7vector3(self, PositionBetweenHandsOnPole__13CPlayerObjectCFv(self));
        }
        self->m_poleAngle = ComputeRelativeToPoleYaw__13CPlayerObjectCFPC6CActor(self, self->m_pole);
    }
    if (self->m_stickY > 0.3f) {
        vector3 oldGrip = self->m_grip[self->m_hand];
        vector3 oldPosition = self->Position();
        MoveActiveHandPoleClimbing__13CPlayerObjectFf(self, elapsed);
        vector3 move = PositionBetweenHandsOnPole__13CPlayerObjectCFv(self);
        move -= self->Position();
        if (!Move__6CActorFRC7vector3P18CCollisionSubspacei(self, move, 0, 0)) {
            if (self->m_pole == 0) {
                return;
            }
            self->m_grip[self->m_hand] = oldGrip;
            SetPosition__6CActorFRC7vector3(self, oldPosition);
        }
        if (self->m_atPoleEnd) {
            TurnPlayerByRadians__13CPlayerObjectFf(self, 3.1415927f);
            vector3 forward = ForwardInWorld__6CActorCFv(self);
            forward.SetLength(6.0f);
            SetVelocityOverride__13CPlayerObjectFRC7vector3fi(self, 0.2f, forward, 1);
            self->SetState(1);
            self->m_poleTimer = 0.25f;
        } else if (startY == self->Position().y) {
            self->SetState(30);
        }
    } else if (self->m_hand == 0) {
        self->SetState(77);
    } else {
        self->SetState(78);
    }
}
}
