// Vexx (GJXP51) - Span Area 1: fn_801bb0e4
// Address: 0x801BB0E4 - 0x801BB498 (size 0x3B4)
// Symbol: AdvanceJumpTurnMode__Q26Bosses12CMonsterYabuFf
//
// Boss idle/attack chooser: stops residual movement, then picks one of the
// ranged (21) or close (20) attack states, or returns to state 4.
// Built with -mps-float. Owns .rodata 0x80282A6C-0x80282A80, so the float
// constants must stay literals.

struct vector3 {
    float x, y, z;
    void Zero() { z = 0.0f; y = 0.0f; x = 0.0f; }
};

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

struct CMotion {
    char pad0[16];
    float m_speed; // 16
};

struct CTracker {
    char pad0[12];
    float m_angle; // 12 (negative until computed)
};

struct CTarget {
    char pad0[20];
    int m_active; // 20
};

struct CTargetRef {
    char pad0[12];
    CTarget* m_target; // 12
};

struct CBoss;

extern "C" {
extern float lbl_8031EB6C; // squared minimum range
extern float lbl_8031EB70; // squared maximum range
extern float lbl_8031EB74; // squared close range

void AddPhysics__6CActorFv(void*);
int x_rand2__Fii(int, int);
float ComputeAngleBetween__13CAngleBetweenCFv(CTracker*);
CBoss* Player__6CLevelCFi(void*, int);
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
    char pad54[4];
    void* m_level;           // 88
    char pad5C[16];
    unsigned char m_animDone; // 108
    char pad6D[167];
    CPhysics* m_physics;     // 276
    char pad118[44];
    CMotion* m_motion;       // 324
    char pad148[196];
    CTargetRef* m_targetRef; // 524
    char pad210[80];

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
    virtual int SetState(int state); // +608
    SLOTS10(77_)
    SLOTS10(87_)
    SLOTS10(97_)
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void slot115();
    virtual void OnStopped(); // +928
};

struct CBoss : CActor {
    char pad264[1052];
    CTracker m_tracker;      // 1664
    char pad690[200];
    unsigned char m_attackQueued; // 1880
    unsigned char m_interrupted;  // 1881
    char pad75A;
    unsigned char m_retaliate; // 1883

    float Speed() const { return m_motion ? m_motion->m_speed : 0.0f; }
    bool HasNoTarget() const { return m_targetRef == 0; }
    CTarget* Target() const { return HasNoTarget() ? 0 : m_targetRef->m_target; }
    CPhysics* Physics() {
        if (m_physics == 0)
            AddPhysics__6CActorFv(this);
        return m_physics;
    }
    float PlayerAngle() {
        CTracker* t = &m_tracker;
        float angle = t->m_angle;
        return (angle < 0.0f) ? ComputeAngleBetween__13CAngleBetweenCFv(t) : angle;
    }
    float PlayerDistSq() {
        CBoss* player = Player__6CLevelCFi(m_level, 0);
        float dx = m_position.x - player->m_position.x;
        float dz = m_position.z - player->m_position.z;
        return dx * dx + dz * dz;
    }
    int TryRanged(float maxAngle) {
        if (PlayerAngle() < maxAngle) {
            float d = PlayerDistSq();
            if (lbl_8031EB6C <= d && d <= lbl_8031EB70)
                return SetState(21);
        }
        return 0;
    }
    int TryClose() {
        if (PlayerAngle() < 1.0471975803375244f && PlayerDistSq() < lbl_8031EB74)
            return SetState(20);
        return 0;
    }
};

extern "C" void AdvanceJumpTurnMode__Q26Bosses12CMonsterYabuFf(CBoss* self) {
    if (self->Speed() > 0.5f && self->Target() != 0 && self->Target()->m_active != 0) {
        self->Physics()->m_velocity.Zero();
        self->OnStopped();
    }

    if (self->m_animDone == 0) {
        return;
    }

    if (self->m_interrupted != 0) {
        self->m_interrupted = 0;
        self->SetState(26);
    } else if (self->m_attackQueued != 0) {
        self->m_attackQueued = 0;
        switch (x_rand2__Fii(0, 1)) {
        case 0:
            if (self->TryRanged(0.39269909262657166f)) return;
            break;
        case 1:
            if (self->TryClose()) return;
            break;
        default:
            return;
        }
        self->SetState(4);
    } else if (self->m_retaliate != 0) {
        if (x_rand2__Fii(0, 1) == 0) {
            if (self->TryRanged(0.7853981852531433f)) return;
        } else {
            if (self->TryClose()) return;
        }
        self->SetState(4);
    } else {
        self->SetState(4);
    }
}
