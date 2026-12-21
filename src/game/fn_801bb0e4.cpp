// Vexx (GJXP51) - Span Area 1: fn_801bb0e4
// Address: 0x801BB0E4 - 0x801BB498 (size 0x3B4)
// Symbol: fn_801BB0E4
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
float fn_801D3288(CTracker*);
CBoss* Player__6CLevelCFi(void*, int);
}

struct CBoss {
    char pad0[72];
    vector3 m_position;      // 72
    char pad54[4];
    void* m_level;           // 88
    char pad5C[16];
    unsigned char m_animDone; // 108
    char pad6D[167];
    CPhysics* m_physics;     // 276
    char pad118[44];
    char* m_motion;          // 324
    char pad148[196];
    CTargetRef* m_targetRef; // 524
    char pad210[80];
    char* m_vtable;          // 608
    char pad264[1052];
    CTracker m_tracker;      // 1664
    char pad690[200];
    unsigned char m_attackQueued; // 1880
    unsigned char m_interrupted;  // 1881
    char pad75A;
    unsigned char m_retaliate; // 1883

    float Speed() const { return m_motion ? *(float*)(m_motion + 16) : 0.0f; }
    int SetState(int state) {
        char* entry = m_vtable + 608;
        return (*(int (**)(void*, int))(entry + 4))((char*)this + *(short*)entry, state);
    }
    bool HasNoTarget() const { return m_targetRef == 0; }
    CTarget* Target() const { return HasNoTarget() ? 0 : m_targetRef->m_target; }
    void OnStopped() {
        char* entry = m_vtable + 928;
        (*(void (**)(void*))(entry + 4))((char*)this + *(short*)entry);
    }
    CPhysics* Physics() {
        if (m_physics == 0)
            AddPhysics__6CActorFv(this);
        return m_physics;
    }
    float PlayerAngle() {
        CTracker* t = &m_tracker;
        float angle = t->m_angle;
        return (angle < 0.0f) ? fn_801D3288(t) : angle;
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

extern "C" void fn_801BB0E4(CBoss* self) {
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
