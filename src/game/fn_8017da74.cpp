// Vexx (GJXP51) - fn_8017da74
// Address: 0x8017DA74 - 0x8017DF58 (size 0x4E4)
// Symbol: HandleWallCollision__13CPlayerObjectFRC10CCollisionR6CActor
//
// Built with -mps-float. Owns .rodata 0x8027A710-0x8027A720, so the float constants must stay literals.
// Member names are descriptive.

extern "C" float x_sqrt__Ff(float);

struct vector3 {
    float x, y, z;

    float Dot(const vector3& v) const { return x * v.x + y * v.y + z * v.z; }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float Length() const { return x_sqrt__Ff(LengthSquared()); }
    vector3& operator*=(float s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    void Negate() {
        x = -x;
        y = -y;
        z = -z;
    }
    bool SetLength(float newLength) {
        float length = Length();
        *this *= length > 0.0f ? newLength / length : 0.0f;
        return length > 0.0f;
    }
};

struct quaternion {
    float x, y, z, w;
};

struct CActor;
struct CPlayerObject;

struct CFace {
    char pad0[25];
    unsigned char m_flags; // 25

    bool IsClear(unsigned int mask) const { return (m_flags & mask) == 0; }
};

struct CCollision {
    const CFace* m_face; // 0
    char pad4[36 - 4];
    vector3 m_normal;    // 36
    char pad30[52 - 48];
    CActor* m_actor;     // 52
    char pad38[80 - 56];
    int m_hasSurface;    // 80
    int m_surface;       // 84
    char pad58[104 - 88];

    const vector3& Normal() const { return m_normal; }
    int Surface() const { return m_hasSurface ? m_surface : 0; }
    bool IsClimbable() const {
        bool climbable = true;
        if (m_face) {
            climbable = m_face->IsClear(32);
        }
        return climbable;
    }
};

struct CPhysics {
    char pad0[28];
    vector3 m_velocity; // 28
};

struct CModeInfo {
    int m_mode;    // 0
    float m_speed; // 4
    char pad8[20 - 8];
};

struct CAnimation {
    int m_mode; // 0
};

extern "C" {
extern CModeInfo lbl_8031D470[194];

vector3 BuildAngles__15CSchizoRotationFRC10quaternion(const quaternion&);
vector3 ForwardInWorld__6CActorCFv(const CActor*);
bool HasAnyModeFlags__6CActorCFi(const CActor*, int);
void AddPhysics__6CActorFv(CActor*);
void SetRotations__6CActorFRC7radian3(CActor*, const vector3&);
void SetPosition__6CActorFRC7vector3(CActor*, const vector3&);
bool InGroundWalkingMode__13CPlayerObjectCFv(const CPlayerObject*);
bool GrabCliff__13CPlayerObjectFP6CActorRC10CCollision(CPlayerObject*, CActor*, CCollision&, float);
bool ShouldGrabWall__13CPlayerObjectCFRC10CCollisionRC6CActor(CPlayerObject*, CCollision&, CActor*);
void GrabWall__13CPlayerObjectFRC10CCollision(CPlayerObject*, CCollision&);
void ZeroPitchAndRoll__13CPlayerObjectFv(CPlayerObject*);
void fn_80197548(CPlayerObject*, float);
bool ShouldDoWallKnockback__13CPlayerObjectCFRC10CCollisionRC6CActor(CPlayerObject*, CCollision&, CActor*);
bool ShouldBeginPushing__13CPlayerObjectCFRC10CCollisionRC6CActor(CPlayerObject*, CCollision&, CActor*);
void BeginPushing__13CPlayerObjectFRC10CCollisionP6CActor(CPlayerObject*, CCollision&, CActor*);
bool ShouldGoToWallSneak__13CPlayerObjectCFR10CCollisionRC6CActor(CPlayerObject*, CCollision&, CActor*);
void GoToWallSneak__13CPlayerObjectFRC10CCollision(CPlayerObject*, CCollision&);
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
    char pad0[52];
    unsigned int m_category; // 52
    char pad38[244 - 56];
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

    bool HasCategory(unsigned int mask) const { return (m_category & mask) != 0; }
    bool IsCharacter() const { bool character = true;
        if (!HasCategory(2) && !HasCategory(256)) {
            character = false;
        }
        return character; }
    int Mode() const { return m_animation ? m_animation->m_mode : 0; }
    vector3 Rotations() const {
        if (m_useQuaternion) {
            return BuildAngles__15CSchizoRotationFRC10quaternion(m_quaternion);
        }
        return m_angles;
    }
    CPhysics& Physics() {
        if (m_physics == 0) {
            AddPhysics__6CActorFv(this);
        }
        return *m_physics;
    }
};

struct CPlayerObject : CActor {
    char pad264[2204 - 612];
    vector3 m_ledgePosition; // 2204
    char pad8A8[2220 - 2216];
    int m_suit;              // 2220
    char pad8B0[2608 - 2224];
    int m_surface;           // 2608
    char padA34[2668 - 2612];
    int m_2668;
};

// Looks up a mode in the table of player modes.
static inline const CModeInfo* FindModeInfo(int mode) {
    for (int i = 0; i < 194; i++) {
        if (lbl_8031D470[i].m_mode == mode) {
            return &lbl_8031D470[i];
        }
    }
    return 0;
}

// Reacts to a collision: grabs, bounces off a surface hit head-on while in modes 33 to 35, or starts one
// of the wall moves when walking. Returns whether the collision was handled.
extern "C" bool HandleWallCollision__13CPlayerObjectFRC10CCollisionR6CActor(CPlayerObject* self, CCollision& collision, CActor* other) {
    bool handled = false;
    if (collision.m_hasSurface) {
        self->m_surface = collision.m_surface;
    } else {
        self->m_surface = 0;
    }
    if (HasAnyModeFlags__6CActorCFi(self, 0x4000000) && collision.m_actor->IsCharacter() && GrabCliff__13CPlayerObjectFP6CActorRC10CCollision(self, other, collision, 1.0f)) {
        return true;
    }
    if (HasAnyModeFlags__6CActorCFi(self, 0x2000000) && ShouldGrabWall__13CPlayerObjectCFRC10CCollisionRC6CActor(self, collision, other)) {
        GrabWall__13CPlayerObjectFRC10CCollision(self, collision);
        return true;
    }
    switch (self->Mode()) {
    case 33:
    case 34:
    case 35: {
        bool climbable = collision.IsClimbable();
        bool headOn = false;
        vector3 forward = ForwardInWorld__6CActorCFv(self);
        if (forward.Dot(collision.Normal()) <= 0.0f && (other->HasCategory(2) || other->HasCategory(256))) {
            headOn = true;
        }
        if (headOn) {
            vector3 rotations = self->Rotations();
            rotations.y += 3.1415927f;
            SetRotations__6CActorFRC7radian3(self, rotations);
            if (climbable) {
                ZeroPitchAndRoll__13CPlayerObjectFv(self);
                self->Physics().m_velocity.Negate();
                self->Physics().m_velocity.SetLength(5.0f);
                self->SetMode(129);
                self->SetMode(98);
                self->Physics().m_velocity.y = 0.0f;
                self->m_suit = 0;
                fn_80197548(self, FindModeInfo(33)->m_speed);
            }
            self->m_2668 = 0;
            handled = true;
        }
        break;
    }
    default:
        if (InGroundWalkingMode__13CPlayerObjectCFv(self)) {
            if (ShouldDoWallKnockback__13CPlayerObjectCFRC10CCollisionRC6CActor(self, collision, other)) {
                self->SetMode(96);
                handled = true;
            } else if (ShouldBeginPushing__13CPlayerObjectCFRC10CCollisionRC6CActor(self, collision, other)) {
                BeginPushing__13CPlayerObjectFRC10CCollisionP6CActor(self, collision, other);
                SetPosition__6CActorFRC7vector3(self, self->m_ledgePosition);
                handled = true;
            } else {
                CCollision wall = collision;
                if (ShouldGoToWallSneak__13CPlayerObjectCFR10CCollisionRC6CActor(self, wall, other)) {
                    GoToWallSneak__13CPlayerObjectFRC10CCollision(self, wall);
                    handled = true;
                }
            }
        }
    }
    return handled;
}
