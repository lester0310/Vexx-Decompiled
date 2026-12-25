// Vexx (GJXP51) - 0x801B2708 - 0x801B2C84 (size 0x57C)
//
// Script/animation event handler of a boss actor (score, release, knock out and
// throw the player). Built with -mps-float. Owns .rodata 0x80281CE4 (0).

struct vector3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

struct CActor;
struct CLevel;

struct safe_ptr {
    int m_links[2];
    CActor* m_actor; // 8
    bool IsValid() const { return m_actor != 0; }
};

struct CStateInfo {
    int m_state;    // 0
    char pad4[32];
    int m_36;       // 36
};

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

struct CHealth {
    char pad0[4];
    float m_health; // 4
};

extern "C" {
extern const vector3 m_ZeroVector__6CActor;
extern const char* SUMO_SCORE__Q26Bosses18_unnamed_Sumo_cpp_;
extern const char* lbl_802A7BE4[];
extern const char* lbl_802A7C04;
extern const char* lbl_802A7C08;
extern const char* lbl_802A7C0C;
extern const char* lbl_802A7C10;
extern const char* lbl_802A7C14;
extern const char* lbl_802A7C18;
extern const char* lbl_802A7C1C;

CActor* Player__6CLevelCFi(CLevel*, int);
int x_strcmp__FPCcT0(const char*, const char*);
vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
void AddPhysics__6CActorFv(CActor*);
vector3 BackwardInWorld__6CActorCFv(const CActor*);
void HandleKnocked__13CPlayerObjectFv(CActor*);
CActor* __rf__17safe_ptrCFv(const safe_ptr*);
CActor* __cl__Ct8safe_ptr1Z6CActor(const safe_ptr*);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(CActor*, int);
void HandleHey__Q26Bosses5CSumoFR6CActorP6CActorPCcf(CActor*, void*, void*, const char*, float);
}

// Reserves ten vtable slots.
#define SLOTS10(n)           \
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

struct CActorBase {
    char pad0[50];
    unsigned char m_dirty;  // 50
    char pad33[88 - 51];
    CLevel* m_level;        // 88
    char pad5C[244 - 92];
    int m_useQuaternion;    // 244
    quaternion m_quaternion;// 248
    vector3 m_angles;       // 264
    CPhysics* m_physics;    // 276
    char pad118[324 - 280];
    CStateInfo* m_state;    // 324
    char pad148[512 - 328];
    CHealth* m_health;      // 512
    char pad204[540 - 516];
    unsigned int m_collide; // 540
    unsigned int m_220;     // 544
    unsigned int m_ignore;  // 548
    char pad228[608 - 552];

    SLOTS10(0)
    virtual void slot11();
    virtual void slot12();
    virtual void OnEvent(int code, CActor* sender, const char* text); // +104
    SLOTS10(2) SLOTS10(3) SLOTS10(4) SLOTS10(5)
    virtual void Attach(CActor* other, int a, int b, int c); // +432
    SLOTS10(6) SLOTS10(7)
    virtual void slot81();
    virtual void SetState(int state); // +608
    SLOTS10(9) SLOTS10(10) SLOTS10(11) SLOTS10(12) SLOTS10(13)
    SLOTS10(14) SLOTS10(15) SLOTS10(16) SLOTS10(17) SLOTS10(18)
    SLOTS10(19) SLOTS10(20) SLOTS10(21)
    virtual void slot220();
    virtual void slot221();
    virtual void slot222();
    virtual void slot223();
    virtual void slot224();
    virtual void slot225();
    virtual int HoldsPlayer();              // +1704
    virtual int IsThrowState(int state);    // +1712
};

struct CActor : CActorBase {
    char pad264[1488 - 612];
    int m_reaction;         // 1488
    char pad5D4[1572 - 1492];
    int m_active;           // 1572
    char pad628[1596 - 1576];
    int m_thrown;           // 1596
    char pad640[1608 - 1600];
    safe_ptr m_partner;     // 1608
    safe_ptr m_held;        // 1620
    char pad660[2652 - 1632];
    int m_holdTime;         // 2652

    const vector3& Velocity() const { return m_physics ? m_physics->m_velocity : m_ZeroVector__6CActor; }
    vector3& Velocity() {
        if (m_physics == 0) {
            AddPhysics__6CActorFv(this);
        }
        return m_physics->m_velocity;
    }
    vector3 Rotations() const {
        if (m_useQuaternion) {
            return BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
    vector3& Angles() {
        m_dirty |= 2;
        if (m_useQuaternion) {
            m_useQuaternion = 0;
            m_angles = BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
    int State() const { return m_state ? m_state->m_state : 0; }
    bool HasState() const { return m_state != 0; }
    bool IsDead() const { return m_health == 0 || m_health->m_health <= 0.0f; }
};

// Magnitude `v` with the sign of `sign`.
static inline float WithSign(float v, float sign) { return sign < 0.0f ? -v : v; }
extern "C" void HandleHey__Q26Bosses6CSumo1FR6CActorP6CActorPCcf(CActor* self, void* a, void* b, const char* event, float time) {
    if (event) {
        CActor* player = Player__6CLevelCFi(self->m_level, 0);
        if (x_strcmp__FPCcT0(event, lbl_802A7C04) == 0) {
            player->SetState(0);
            player->SetState(155);
        } else if (x_strcmp__FPCcT0(event, lbl_802A7C08) == 0) {
            CActor* held = Player__6CLevelCFi(self->m_level, 0);
            held->m_holdTime = 0x7FFFFFFF;
            held->Attach(self, 9, 0, 0);
            self->OnEvent(6, self, lbl_802A7C10);
            const CActor* reader = held;
            float speed = reader->Velocity().x;
            float up = reader->Velocity().y;
            held->Angles().x = 0.0f;
            held->Angles().z = 0.0f;
            held->Angles().y = self->Rotations().y;
            held->Velocity().x = WithSign(speed, BackwardInWorld__6CActorCFv(self).x);
            held->Velocity().z = WithSign(speed, BackwardInWorld__6CActorCFv(self).z);
            held->Velocity().y = up;
            HandleKnocked__13CPlayerObjectFv(held);
            self->OnEvent(6, self, lbl_802A7C14);
        } else if (x_strcmp__FPCcT0(event, SUMO_SCORE__Q26Bosses18_unnamed_Sumo_cpp_) == 0) {
            __rf__17safe_ptrCFv(&self->m_held)->m_collide |= 8;
            self->OnEvent(6, self, lbl_802A7C18);
        } else if (self->m_active && x_strcmp__FPCcT0(event, lbl_802A7C0C) == 0) {
            self->OnEvent(6, self, lbl_802A7C1C);
            self->m_ignore |= 8;
            if (!self->m_thrown && !self->IsThrowState(self->State())) {
                if (self->m_partner.IsValid()) {
                    __rf__17safe_ptrCFv(&self->m_partner)->OnEvent(6, __cl__Ct8safe_ptr1Z6CActor(&self->m_partner), lbl_802A7BE4[self->m_reaction]);
                }
                if (!player->IsDead()) {
                    self->m_thrown = 1;
                    if (self->HasState()) {
                        self->m_state->m_36 = 0;
                    }
                    self->SetState(25);
                    if (self->HoldsPlayer()) {
                        RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(player, 0x2000);
                    }
                }
            }
        }
    }
    HandleHey__Q26Bosses5CSumoFR6CActorP6CActorPCcf(self, a, b, event, time);
}
