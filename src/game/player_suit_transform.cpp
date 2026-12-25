// Vexx (GJXP51) - 0x80188810 - 0x80188AF4 (size 0x2E4)
//
// Per-frame handling while hanging from a ledge: lets go when the grip is lost,
// starts shimmying from the stick, or drops when pulled back.
// PS2 name: CPlayerObject::LedgeHangAdvance(CActor&, float) (medium confidence)
// Built with -mps-float. Owns .rodata 0x8027C2D8-0x8027C2E8, so the float
// constants must stay literals.

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
};

struct CActor;
struct CLevel;

struct CCollision {
    char pad0[52];
    CActor* m_actor; // 52
    char pad38[104 - 56];
};

struct CAction {
    char pad0[16];
    float m_progress; // 16
};

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

extern "C" void AddPhysics__6CActorFv(CActor*);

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
    vector3 m_position;  // 72
    char pad54[88 - 84];
    CLevel* m_level;     // 88
    char pad5C[276 - 92];
    CPhysics* m_physics; // 276
    char pad118[324 - 280];
    CAction* m_action;   // 324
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

    const vector3& Position() const { return m_position; }
    float ActionProgress() const { return m_action != 0 ? m_action->m_progress : 0.0f; }
    vector3& Velocity() {
        if (m_physics == 0) {
            AddPhysics__6CActorFv(this);
        }
        return m_physics->m_velocity;
    }
    void SetVelocity(const vector3& velocity) { Velocity() = velocity; }
};

struct CTwoActorGrip {
    CActor* m_left;  // 0
    CActor* m_right; // 4
};

struct CPlayerObject : CActor {
    char pad264[1076 - 612];
    vector3 m_letGoVelocity; // 1076
    char pad440[1444 - 1088];
    float m_stickX;       // 1444
    float m_stickY;       // 1448
    char pad5AC[2664 - 1452];
    int m_shimmySide;     // 2664
    char padA6C[3944 - 2668];
    char m_timer[14340 - 3944]; // 3944
    CTwoActorGrip m_grip; // 14340
};

// Object with its vtable pointer at 88.
struct CPlayerSounds {
    char pad0[88];

    SLOTS10(1_)
    SLOTS10(11_)
    SLOTS10(21_)
    virtual void slot31();
    virtual int IsIdle(); // +256
};

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

extern "C" {
int CheckHandsAreNotTooFarApartReleaseIfTheyAre__12CPlayerClimbFv(void* timer);
CPlayerSounds* Mesh__6CActorFv(CPlayerObject*);
void PlayAnyModeAnimationFrom__6CActorFi(CPlayerObject*, int sound);
int JinxCanStandHere__13CPlayerObjectFv(CPlayerObject*, float);
int Validate__12CShimmyProbeFv(CTwoActorGrip*);
void fn_801966B8(CPlayerObject*);
void fn_80174920(CPlayerObject*); // face away from the ledge
vector3 ForwardInWorld__6CActorCFv(const CActor*);
vector3 WorldDirection__6CActorCFRC7vector3(const CActor*, const vector3&);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int, const vector3&, const vector3&, float);
int GrabCliff__13CPlayerObjectFP6CActorRC10CCollision(CPlayerObject*, CActor*, const CCollision&, float);
}

static inline bool HasGrip(CTwoActorGrip* grip) {
    bool holding = true;
    if (!Validate__12CShimmyProbeFv(grip)) {
        holding = false;
    }
    return holding;
}
static inline bool UpdateGrip(CPlayerObject* self) {
    bool holding = HasGrip(&self->m_grip);
    if (holding) {
        fn_801966B8(self);
        fn_80174920(self);
    }
    return holding;
}

extern "C" void LedgeHangAdvance__13CPlayerObjectFR6CActorf(CPlayerObject* self) {
    if (CheckHandsAreNotTooFarApartReleaseIfTheyAre__12CPlayerClimbFv(self->m_timer) || self->ActionProgress() < 0.25f) {
        return;
    }
    if (Mesh__6CActorFv(self)->IsIdle()) {
        PlayAnyModeAnimationFrom__6CActorFi(self, 38);
    }
    if (JinxCanStandHere__13CPlayerObjectFv(self, 0.0f) || !UpdateGrip(self)) {
        self->SetState(30);
        vector3 velocity = ForwardInWorld__6CActorCFv(self);
        velocity.x = -velocity.x * self->m_letGoVelocity.x;
        velocity.y = self->m_letGoVelocity.y;
        velocity.z = -velocity.z * self->m_letGoVelocity.z;
        self->SetVelocity(velocity);
        return;
    }
    if (Abs(self->m_stickX) >= 0.5f) {
        if (self->m_stickX < 0.0f) {
            self->m_shimmySide = 1;
            self->SetState(39);
        } else {
            self->m_shimmySide = 2;
            self->SetState(40);
        }
    }
    if (self->m_stickY > 0.5f) {
        vector3 start = self->Position();
        vector3 direction = WorldDirection__6CActorCFRC7vector3(self, vector3(0.0f, 0.0f, -0.5f));
        CCollision hit;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                self->m_level, hit, self, 3, start, direction, 0.0f) &&
            GrabCliff__13CPlayerObjectFP6CActorRC10CCollision(self, hit.m_actor, hit, 0.0f)) {
            return;
        }
    }
    vector3& velocity = self->Velocity();
    velocity.x = velocity.y = velocity.z = 0.0f;
}
