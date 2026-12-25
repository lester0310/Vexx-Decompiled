// Vexx (GJXP51) - Span Area 1: GrabCliff__13CPlayerObjectFP6CActorRC10CCollision
// Address: 0x80175754 - 0x80175974 (size 0x220)
// Symbol: GrabCliff__13CPlayerObjectFP6CActorRC10CCollision
// PS2 counterpart (suggested): CPlayerObject::GrabCliff(CActor*, const CCollision&)
//   at 0x00170FE0 (tools/ref/vexx_ps2). The GC build ignores its CActor* arg.

// Built with -mps-float (one saved FPR takes 16 bytes). Owns .rodata
// 0x8027A4A8-0x8027A4B0 (0.0f, 0.5f), so the constants must stay literals.

struct vector3 {
    float x, y, z;
    vector3() {}
    vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

static inline vector3 operator-(const vector3& a, const vector3& b) {
    return vector3(a.x - b.x, a.y - b.y, a.z - b.z);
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

struct CStateInfo {
    int m_state; // 0
};

struct CPolygon {
    char pad0[25];
    unsigned char m_flags; // 25
};

struct CMaterial {
    char pad0[12];
    int m_flags; // 12
};

struct CCollision {
    CPolygon* m_polygon;   // 0
    char pad4[80 - 4];
    CMaterial* m_material; // 80
};

struct CWallClimber;

struct CActor {
    char pad0[72];
    vector3 m_position;  // 72
    char pad54[324 - 84];
    CStateInfo* m_state; // 324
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
    char pad264[2124 - 612];
    int m_carrying;            // 2124
    char pad850[2196 - 2128];
    float m_grabDelay;         // 2196
    char pad898[2484 - 2200];
    CWallClimber* m_leftHand;  // 2484
    CWallClimber* m_rightHand; // 2488
    char pad9BC[2660 - 2492];
    int m_hand;                // 2660
    char padA68[2832 - 2664];
    int m_leftGrabbed;         // 2832
    int m_rightGrabbed;        // 2836
    char padB18[3944 - 2840];
    int m_wallGrab[1];         // 3944

    int State() const { return m_state ? m_state->m_state : 0; }
};

extern "C" {
extern const float lbl_802A7A7C;   // 0.5f (.data)
extern const vector3 lbl_8031ECF4; // zeroed vector (.bss)

int JinxCanStandHere__13CPlayerObjectFv(void*);                                // JinxCanStandHere
void SetCollides__6CActorFi(void*, int);
int CanIGrabAWall__12CPlayerClimbFv(void*);                                // CanIGrabAWall
int Start__12CWallClimberFRC10CCollision(void*, const void*);                   // CWallClimber::Start
int Move__12CWallClimberFffRC7vector3(void*, float, float, const vector3&);  // CWallClimber::Move
void OrientPlayerOnCliff__13CPlayerObjectFv(void*);
vector3 GetPositionBetweenClimbers__13CPlayerObjectFv(void* self);                       // GetPositionBetweenClimbers
void Move__6CActorFRC7vector3P18CCollisionSubspacei(void*, const vector3&, void*, int);

int GrabCliff__13CPlayerObjectFP6CActorRC10CCollision(CPlayerObject* self, CActor* actor, CCollision* collision) {
    if (self->m_grabDelay > 0.0f) {
        return 0;
    }

    if (self->State() == 42 || self->m_carrying != 0) {
        return 0;
    }

    if (JinxCanStandHere__13CPlayerObjectFv(self) != 0) {
        return 0;
    }

    SetCollides__6CActorFi(self, 0);

    // Is this collision grabbable?
    CMaterial* material = collision->m_material;
    if (material != 0 &&
        ((material->m_flags & 4) != 0 ||
         (collision->m_polygon != 0 &&
          collision->m_polygon->m_flags & 8) != 0)) {
        if (CanIGrabAWall__12CPlayerClimbFv(self->m_wallGrab) != 0) {
            self->SetState(52);
        }
        SetCollides__6CActorFi(self, 1);
        return 1;
    }

    if (Start__12CWallClimberFRC10CCollision(self->m_leftHand, collision) == 0 ||
        Start__12CWallClimberFRC10CCollision(self->m_rightHand, collision) == 0) {
        SetCollides__6CActorFi(self, 1);
        return 0;
    }

    int grabbed = 1;
    float spread = lbl_802A7A7C * 0.5f;
    Move__12CWallClimberFffRC7vector3(self->m_leftHand, -spread, 0.0f, lbl_8031ECF4);
    Move__12CWallClimberFffRC7vector3(self->m_rightHand, spread, 0.0f, lbl_8031ECF4);

    self->m_hand = 2;
    OrientPlayerOnCliff__13CPlayerObjectFv(self);

    self->SetState(49);

    vector3 climberPos = GetPositionBetweenClimbers__13CPlayerObjectFv(self);
    const vector3& grabPos = climberPos;
    const vector3& playerPos = self->m_position;
    vector3 delta = grabPos - playerPos;
    Move__6CActorFRC7vector3P18CCollisionSubspacei(self, delta, 0, 0);

    SetCollides__6CActorFi(self, 1);
    self->m_leftGrabbed = grabbed;
    self->m_rightGrabbed = grabbed;
    return 1;
}
}
