// Vexx (GJXP51) - player_carry_align
// Address: 0x801847CC - 0x80184B88 (size 0x3BC)
// Symbol: InitializeBoneOverrides__13CPlayerObjectFv
//
// Player setup: registers the action handlers and the limits for bending the upper body.
// Owns .rodata 0x8027C1DC-0x8027C200, so those float constants must stay literals.
// Compiled with -mps-float. Member names are descriptive.

struct vector3 {
    float x, y, z;

    vector3() {}
    vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    void Zero() { Set(0.0f, 0.0f, 0.0f); }
};

struct CPlayerObject;

typedef void (*ActionHandler)(CPlayerObject*);

struct CPlayerClimb {
    char pad0[9708];
    int m_climberCount; // 9708

    void Setup(CPlayerObject* player);
    void SetClimberCount(int count);
};

extern "C" {
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(CPlayerObject*, int);
void fn_800D62B8(CPlayerObject*, int action, ActionHandler handler, CPlayerObject* owner, int); // register
void InitializeClimbAnimationHandPositionsSlotsForIK__12CPlayerClimbFv(CPlayerClimb*); // apply the climber count
float x_ModAngle2__Ff(float);

void HeadTrackCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv(CPlayerObject*);
void IdentityBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv(CPlayerObject*);
void ClimbingRightHandBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv(CPlayerObject*);
void ClimbingLeftHandBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv(CPlayerObject*);
void ClimbingLegsBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv(CPlayerObject*);
void LeaningRootBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv(CPlayerObject*);
void LeaningSpineBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv(CPlayerObject*);
void FootTrackingBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv(CPlayerObject*);

// Defined in player_interact_switch.cpp.
extern const float lbl_8027C200; // 20 degrees
extern const float lbl_8027C204; // -20 degrees
extern const float lbl_8027C208; // 1.0f
}

inline void CPlayerClimb::SetClimberCount(int count) {
    m_climberCount = count;
    InitializeClimbAnimationHandPositionsSlotsForIK__12CPlayerClimbFv(this);
}

struct CBoneOverride {
    vector3 m_angles; // 0
    vector3 m_max;    // 12
    vector3 m_min;    // 24
};

struct CPlayerObject {
    char pad0[3620];
    float m_maxPitch;            // 3620
    float m_maxYaw;              // 3624
    char padE2C[4];
    float m_minPitch;            // 3632
    float m_minYaw;              // 3636
    char padE38[4];
    CBoneOverride m_bones[4];    // 3644
    char padECC[3924 - 3788];
    int m_isActive;              // 3924
    char padF58[3944 - 3928];
    CPlayerClimb m_climb;        // 3944
    char pad3558[14388 - 13656];
    vector3 m_target;            // 14388
    int m_hasTarget;             // 14400
    char pad3844[14424 - 14404];
    vector3 m_normal;            // 14424
    float m_14436;
    float m_14440;
    vector3 m_offset;            // 14444
    float m_14456;

    void Register(int action, ActionHandler handler) { fn_800D62B8(this, action, handler, this, 0); }
    void ClearTarget() {
        m_hasTarget = 0;
        m_target = vector3(0.0f, 0.0f, 0.0f);
    }
};

// Sets up the carry, climb and pole actions of the player.
extern "C" void InitializeBoneOverrides__13CPlayerObjectFv(CPlayerObject* self) {
    self->m_climb.Setup(self);
    self->m_isActive = 1;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x2000000);
    self->m_hasTarget = 0;
    self->m_target = vector3(0.0f, 0.0f, 0.0f);

    fn_800D62B8(self, 4, HeadTrackCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 3, HeadTrackCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 2, HeadTrackCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 9, IdentityBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 10, IdentityBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 29, ClimbingLeftHandBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 30, ClimbingLeftHandBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 31, ClimbingLeftHandBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 32, ClimbingLeftHandBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 16, ClimbingRightHandBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 17, ClimbingRightHandBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 18, ClimbingRightHandBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 19, ClimbingRightHandBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 49, ClimbingLegsBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 45, ClimbingLegsBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 51, FootTrackingBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 47, FootTrackingBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 0, LeaningRootBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);
    fn_800D62B8(self, 1, LeaningSpineBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv, self, 0);

    for (int i = 0; i < 4; i++) {
        self->m_bones[i].m_angles.Zero();
    }
    self->m_maxPitch = x_ModAngle2__Ff(1.3962634f);
    self->m_maxYaw = x_ModAngle2__Ff(1.0471976f);
    self->m_minPitch = x_ModAngle2__Ff(-0.5235988f);
    self->m_minYaw = x_ModAngle2__Ff(-1.0471976f);
    self->m_bones[0].m_max.Set(1.2217305f, 0.5235988f, 0.0f);
    self->m_bones[0].m_min.Set(-0.87266463f, -0.5235988f, 0.0f);
    self->m_bones[1].m_max.Set(1.0471976f, 0.5235988f, 0.0f);
    self->m_bones[1].m_min.Set(-0.6981317f, -0.5235988f, 0.0f);
    self->m_bones[2].m_max.Set(lbl_8027C200, 0.5235988f, 0.0f);
    self->m_bones[2].m_min.Set(lbl_8027C204, -0.5235988f, 0.0f);

    self->m_climb.SetClimberCount(5);
    self->m_normal.Set(0.0f, lbl_8027C208, 0.0f);
    self->m_14436 = 0.0f;
    self->m_14440 = 0.0f;
    self->m_offset.Zero();
    self->m_14456 = 0.0f;
}
