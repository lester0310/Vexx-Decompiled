// Vexx (GJXP51) - 0x80179238 - 0x80179508 (size 0x2D0)
//
// Grabs a pole from the water. Near the top the player leaps instead; otherwise
// this records both ends of the pole, turns the player and moves them onto it.
// PS2 name: CPlayerObject::GrabPole(CActor*)
// Owns .rodata 0x8027A5F0-0x8027A600, so the float constants must stay literals.

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    vector3& operator-=(const vector3& v) {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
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

struct CActor {
    char pad0[72];
    vector3 m_position; // 72
    char pad54[608 - 84];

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
};

struct CPlayerObject : CActor {
    char pad264[2220 - 612];
    int m_surface;       // 2220
    char pad8B0[2620 - 2224];
    int m_sound;         // 2620
    char padA40[2704 - 2624];
    CActor* m_pole;      // 2704
    int m_A94;
    vector3 m_poleTop;    // 2712
    vector3 m_poleBottom; // 2724
    char padAB0[2748 - 2736];
    float m_poleYaw;     // 2748
    char padAC0[2832 - 2752];
    int m_enteringWater; // 2832
    int m_inWater;       // 2836
};

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

extern "C" {
extern const vector3 lbl_8031E458; // hand offset

void LoseCurrentPowerup__13CPlayerObjectFv(CPlayerObject*);
float PoleTopExtent__13CPlayerObjectFP6CActor(CPlayerObject*, const CActor* pole); // height of the pole's top
void PlayAnyModeAnimationFrom__6CActorFi(CPlayerObject*, int sound);
float x_atan2__Fff(float y, float x);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
void GetRotations__6CActorCFP7radian3(const CActor*, vector3*);
void SetRotations__6CActorFRC7radian3(CActor*, const vector3&);
float ComputeRelativeToPoleYaw__13CPlayerObjectCFPC6CActor(const CActor*, const CActor* pole); // yaw relative to the pole
vector3 PositionBetweenHandsOnPole__13CPlayerObjectCFv(CPlayerObject*); // position on the pole
}

extern "C" void GrabPole__13CPlayerObjectFP6CActor(CPlayerObject* self, CActor* pole) {
    self->m_pole = pole;
    self->m_enteringWater = 1;
    self->m_inWater = 1;
    if (self->m_surface == 1) {
        self->SetState(129);
        LoseCurrentPowerup__13CPlayerObjectFv(self);
    }
    if (self->Position().y >= PoleTopExtent__13CPlayerObjectFP6CActor(self, pole) - 0.25f) {
        self->SetState(80);
        PlayAnyModeAnimationFrom__6CActorFi(self, 174);
        self->m_sound = 174;
        return;
    }
    vector3 position = self->Position();
    position.y += 0.3f;
    SetPosition__6CActorFRC7vector3(self, position);
    self->m_poleTop = pole->Position();
    self->m_poleTop.y = self->Position().y;
    self->m_poleTop.y += Abs(lbl_8031E458.y);
    self->m_poleBottom = pole->Position();
    self->m_poleBottom.y = self->Position().y;
    self->m_poleBottom.y += Abs(lbl_8031E458.y);
    self->m_poleTop -= self->m_pole->Position();
    self->m_poleBottom -= self->m_pole->Position();
    vector3 toPole = pole->Position();
    toPole -= self->Position();
    vector3 rotations;
    GetRotations__6CActorCFP7radian3(self, &rotations);
    rotations.y = x_atan2__Fff(toPole.x, toPole.z) + 3.1415927f;
    SetRotations__6CActorFRC7radian3(self, rotations);
    self->m_poleYaw = ComputeRelativeToPoleYaw__13CPlayerObjectCFPC6CActor(self, self->m_pole);
    SetPosition__6CActorFRC7vector3(self, PositionBetweenHandsOnPole__13CPlayerObjectCFv(self));
    self->SetState(77);
}
