// Vexx (GJXP51) - What the player does in each frame (PS2 name: CPlayerObject::Update, high)
// Range: 0x801690A8 - 0x80169B70 (2760 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80279F20-0x80279F5C, so the constants must stay literals.
//
// INFERRED: the names of fields and helpers come from what the code does with them. A number in a name is the byte offset.
#include "game/creature.hpp"

struct CJoystick {
    int word0;
    int number;                     // 4
    CJoystick(int number_) : number(number_) {}
};
struct PlayerTarget {
    char pad0[648];
    Vec3 direction;                 // 648
};
struct Record2856 {
    int isActive;
    int word4;
    float value8;
    int words12[3];
    float time;                     // 24

    void Stop() {
        isActive = 0;
        value8 = 9999999.0f;
    }
};
struct ModeSettings { int words[3]; float noise; };
struct LevelTime {
    float value0, value4, value8;
    char pad12[380];
    unsigned frame;                 // 392
};
struct Controllers;
struct JinxedGame { char pad0[212]; Controllers* controllers; };

inline bool IsNull(const void* pointer) { return pointer == 0; }
inline float Square(float value) { return value * value; }

// The table pointer follows the actor fields, at offset 608.
struct PlayerVirtuals : ActorBase {
    virtual void V1();
    virtual void V2();
    virtual void V3(float);
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual float V98();
    virtual void V99(float);
};

struct UpdatedPlayer : PlayerVirtuals {
    char pad612[32];
    float fallTime;                 // 644
    PlayerTarget* follow;           // 648
    char pad652[596];
    float limit1248;                // 1248
    char pad1252[40];
    float slowdown;                 // 1292
    char pad1296[32];
    char input[36];                 // 1328
    CJoystick joystick;             // 1364
    char pad1372[56];
    float slideSpeed;               // 1428
    char pad1432[12];
    float value1444, value1448;     // 1444
    int updates;                    // 1452
    char pad1456[16];
    Vec3 direction;                 // 1472
    Vec3 lastDirection;             // 1484
    float heading;                  // 1496
    char pad1500[480];
    int word1980;                   // 1980
    char pad1984[4];
    int count1988;                  // 1988
    char recentAttacks[32];         // 1992
    char recentVictims[8];          // 2024
    char pad2032[68];
    float timer2100;                // 2100
    float joystickDelay;            // 2104
    char pad2108[16];
    int onGround, wasOnGround, word2132;// 2124
    Vec3 speed;                     // 2136
    char pad2148[48];
    float timer2196;                // 2196
    float lastTurn;                 // 2200
    Vec3 lastPosition;              // 2204
    char pad2216[4];
    int followsLevelTime;           // 2220
    char pad2224[20];
    int word2244;                   // 2244
    char pad2248[120];
    Vec3 groundNormal;              // 2368
    int word2380;                   // 2380
    Vec3 normals[5];                // 2384
    Vec3 averageNormal;             // 2444
    int word2456, word2460, count2464, word2468;// 2456
    char pad2472[184];
    float timer2656;                // 2656
    char pad2660[20];
    float timer2680;                // 2680
    char pad2684[24];
    float timer2708;                // 2708
    char pad2712[44];
    char slowers[8];                // 2756
    char pad2764[48];
    float value2812;                // 2812
    char pad2816[8];
    float value2824;                // 2824
    char pad2828[4];
    int word2832, word2836;         // 2832
    char pad2840[16];
    Record2856 record2856;          // 2856
    char pad2884[12];
    int hasFootCollision;           // 2896
    char footCollision[104];        // 2900
    int word3004, word3008;         // 3004
    char pad3012[216];
    float timer3228;                // 3228
    char pad3232[20];
    float timer3252;                // 3252
    char pad3256[104];
    int word3360;                   // 3360
    char pad3364[120];
    float fallingTime;              // 3484
    char part3488[8];               // 3488
    char pad3496[336];
    char interests[8];              // 3832
    char pad3840[104];
    char climb[8];                  // 3944
    char pad3952[10384];
    float timer14336;               // 14336
    char pad14340[120];
    float age14460;                 // 14460

    const Vec3& Velocity() const;
    int ModeId() const {
        return IsNull(mode) ? 0 : mode->id;
    }
    const LevelTime* Time() const { return reinterpret_cast<const LevelTime*>(level); }
    bool IsControlled();
    bool IsFollowing() const {
        bool is = true;
        if (!follow)
            is = false;
        return is;
    }
    bool IsDead() const {
        bool is = false;
        if (!health || health->points <= 0.0f)
            is = true;
        return is;
    }
};

extern "C" {
extern const Vec3 m_ZeroVector__6CActor;
extern JinxedGame* _g_JinxedGame;
extern int bWasFast_2542;            // whether the player ever moved fast
extern char lbl_80309C0C[];         // on-screen debug output
float x_sqrt__Ff(float);
float x_atan2__Fff(float, float);
void CDebugI_PrintToScreen(void*, const char*, float x, float y, ...) __asm__("CDebugI_PrintToScreen_802269B0");
int FindController__16CGameControllersFUi(const Controllers*);
void SetJoystick__6CActorFRC9CJoystick(UpdatedPlayer*, const CJoystick&);
int JoystickIsActive__6CActorCFv(UpdatedPlayer*);
void SetModeUpdated__6CActorFi(UpdatedPlayer*, int);
void SetJoystickNumber__6CActorFi(UpdatedPlayer*, int);
void ReleaseJoystick__6CActorFv(UpdatedPlayer*);
void Update__20CRecentPlayerAttacksFfR6CLevel(void*, float, Level*);
void Update__17CVexxFireBallModeFf(void*, float);
void ManageCamera__13CPlayerObjectFf(UpdatedPlayer*, float);
void ManageBattleCam__13CPlayerObjectFv(UpdatedPlayer*);
void UpdateBattleCamTargets__13CPlayerObjectFv(UpdatedPlayer*);
void UpdateDrowningTimersAndApplyAnyDamage__13CPlayerObjectFf(UpdatedPlayer*, float);
int fn_80178158(UpdatedPlayer*);
void CheckForPoleActorCollisions__13CPlayerObjectFv(UpdatedPlayer*);
void ManageInhibitedState__13CPlayerObjectFf(UpdatedPlayer*, float);
void UpdatePendingButtonPresses__13CPlayerObjectFf(UpdatedPlayer*, float);
void UpdateWalkAnimPair__13CPlayerObjectFv(UpdatedPlayer*);
void ManageSinkingIntoGroundState__13CPlayerObjectFv(UpdatedPlayer*);
void UpdateHeadTracking__13CPlayerObjectFf(UpdatedPlayer*, float);
void BlendRelativeHandMidpoint__13CPlayerObjectFv(UpdatedPlayer*);
void UpdateLeaning__13CPlayerObjectFf(UpdatedPlayer*, float);
void ManageVelocityOverride__13CPlayerObjectFf(UpdatedPlayer*, float);
void SetupPlayerShadowLightPosition__13CPlayerObjectFv(UpdatedPlayer*);
void UpdateAirControlLockout__13CPlayerObjectFf(UpdatedPlayer*, float);
void PlayerPrintDebugInfo__13CPlayerObjectFv(UpdatedPlayer*);
const ModeSettings* GetModeData__13CPlayerObjectCF13eMascotAIMode(UpdatedPlayer*, int mode);
void CheckForCarriedActorDisappearing__13CPlayerObjectFv(UpdatedPlayer*);
void UpdateTimeSinceLastLanding__13CPlayerObjectFf(UpdatedPlayer*, float);
int GetJinxedCamera__13CPlayerObjectFv(UpdatedPlayer*);
void UpdateCrushResponse__13CPlayerObjectFf(UpdatedPlayer*, float);
void UpdateFootTracking__13CPlayerObjectFf(UpdatedPlayer*, float);
void Update__12CPlayerClimbFf(void*, float);
void Update__16CInterestManagerFf(void*, float);
void Update__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_FfP13CPlayerObject(void*, UpdatedPlayer*, float);
void Update__6CActorFf(UpdatedPlayer*, float);
void Clear__14CRecentVictims(void*);
void HandleFootSphereCollision__13CPlayerObjectFRC10CCollisionf(UpdatedPlayer*, const void*, float);
void sym_CPlayerObject_AddNoise(UpdatedPlayer*, float);
int isEmpty(const void*) __asm__("empty__Q25x_std66list_17safe_ptr_Q25x_std30allocator_17safe_ptr__CFv");
}

inline const Vec3& UpdatedPlayer::Velocity() const { return physics ? physics->velocity : m_ZeroVector__6CActor; }
inline bool UpdatedPlayer::IsControlled() {
    bool is = false;
    if (hold && JoystickIsActive__6CActorCFv(this))
        is = true;
    return is;
}
inline bool IsActive(const Record2856& r) {
    bool is = true;
    if (!r.isActive)
        is = false;
    return is;
}
inline float Dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vec3 operator*(const Vec3& a, float scale) { return Vec3(a.x * scale, a.y * scale, a.z * scale); }
inline float HeadingOf(const Vec3& v) { return -x_atan2__Fff(v.x, v.z); }
inline Vec3& operator/=(Vec3& a, float value) { return a *= 1.0f / value; }
inline float Length(const Vec3& v) { return x_sqrt__Ff(v.SquaredLength()); }
inline Vec3 AnglesOf(const Rotation& r) {
    if (r.isQuaternion)
        return BuildAngles__15CSchizoRotationFRC10quaternion(r.quaternion);
    return r.angles;
}
inline void SetController(UpdatedPlayer* self, int number) {
    SetJoystick__6CActorFRC9CJoystick(self, CJoystick(number));
    self->joystick = CJoystick(number);
    SetJoystickNumber__6CActorFi(self, number + 1);
    CJoystick unused(number);
}

extern "C" {
// 0x801690A8 (2760 bytes)
void Update__13CPlayerObjectFf(UpdatedPlayer* self, float dt) {
    SetupPlayerShadowLightPosition__13CPlayerObjectFv(self);
    if (self->joystickDelay > 0.0f) {
        self->joystickDelay -= dt;
        if (self->joystickDelay <= 0.0f) {
            bool wasControlled = self->IsControlled();
            int number = FindController__16CGameControllersFUi(_g_JinxedGame->controllers);
            if (number == 8)
                SetController(self, 0);
            else
                SetController(self, number);
            if (!wasControlled)
                ReleaseJoystick__6CActorFv(self);
        }
    }

    float fullTime = dt;
    if (isEmpty(self->slowers) != 1)
        dt *= self->slowdown;
    self->timer2100 -= dt;
    if (self->fallingTime > 0.0f) {
        self->fallingTime -= dt;
        CDebugI_PrintToScreen(lbl_80309C0C, "fall scale timer : %6.3f", 10.0f, 300.0f, self->fallingTime);
    }
    Update__20CRecentPlayerAttacksFfR6CLevel(self->recentAttacks, dt, self->level);
    Update__17CVexxFireBallModeFf(self->part3488, dt);
    UpdateBattleCamTargets__13CPlayerObjectFv(self);
    Update__16CInterestManagerFf(self->interests, dt);
    UpdateHeadTracking__13CPlayerObjectFf(self, dt);
    Update__12CPlayerClimbFf(self->climb, dt);
    UpdateFootTracking__13CPlayerObjectFf(self, dt);
    UpdateLeaning__13CPlayerObjectFf(self, dt);
    BlendRelativeHandMidpoint__13CPlayerObjectFv(self);
    ManageBattleCam__13CPlayerObjectFv(self);
    float scale = 1.0f;
    if (self->followsLevelTime == 1 && self->Time()->value0 != 0.0f && self->Time()->value8 > 0.0f) {
        scale = self->Time()->value4 / self->Time()->value8;
        dt *= scale;
    }
    UpdateCrushResponse__13CPlayerObjectFf(self, dt);

    if (self->count1988 > 0) {
        --self->count1988;
        if (self->count1988 == 0)
            self->word1980 = 0;
    }
    if (!self->onGround && self->Velocity().y <= -1.0f && self->ModeId() != 33 && self->ModeId() != 34 && self->ModeId() != 35
        && self->value2812 > 0.0f && !(self->byte105 & 0x20))
        self->fallTime += dt;
    else
        self->fallTime = 0.0f;
    if (self->timer14336 > 0.0f) {
        self->timer14336 -= dt;
        if (self->timer14336 < 0.0f)
            self->timer14336 = 0.0f;
    }
    if (self->V98() > 0.0f)
        self->V99(self->V98() - dt * 5.0f);
    sym_CPlayerObject_AddNoise(self, GetModeData__13CPlayerObjectCF13eMascotAIMode(self, self->ModeId())->noise);
    bWasFast_2542 = Square(self->Velocity().x) + Square(self->Velocity().z) > Square(5.9f) || bWasFast_2542;
    self->slideSpeed = Length(self->Velocity() - self->groundNormal * Dot(self->Velocity(), self->groundNormal));

    CheckForCarriedActorDisappearing__13CPlayerObjectFv(self);
    if (!self->IsFollowing()) {
        self->timer2656 += dt;
        if (self->IsControlled()) {
            Update__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_FfP13CPlayerObject(self->input, self, dt);
            UpdatePendingButtonPresses__13CPlayerObjectFf(self, dt);
        } else {
            self->value1448 = self->value1444 = 0.0f;
        }
    } else {
        self->direction = self->follow->direction;
        self->heading = HeadingOf(self->direction);
        self->value1448 = self->value1444 = 0.0f;
    }
    ManageInhibitedState__13CPlayerObjectFf(self, fullTime);

    if (IsActive(self->record2856)) {
        if (self->record2856.time > self->limit1248) {
            self->record2856.Stop();
        } else {
            self->record2856.time += dt;
        }
    }
    PlayerPrintDebugInfo__13CPlayerObjectFv(self);
    UpdateTimeSinceLastLanding__13CPlayerObjectFf(self, dt);
    self->timer2680 += dt;
    self->lastTurn = AnglesOf(self->rotation).y;
    if (!fn_80178158(self) && self->timer2708 <= 0.0f && !self->IsDead())
        CheckForPoleActorCollisions__13CPlayerObjectFv(self);
    UpdateAirControlLockout__13CPlayerObjectFf(self, dt);
    SetModeUpdated__6CActorFi(self, 0);
    self->V3(dt);
    UpdateWalkAnimPair__13CPlayerObjectFv(self);
    if (GetJinxedCamera__13CPlayerObjectFv(self))
        ManageCamera__13CPlayerObjectFf(self, dt);

    self->wasOnGround = self->onGround;
    self->age14460 += dt;
    self->onGround = 0;
    self->word2244 = 0;
    self->word2132 = 0;
    self->hasFootCollision = 0;
    self->word2456 = 0;
    self->word2468 = 0;
    self->word3004 = 0;
    self->word3008 = 0;
    self->lastPosition = self->position;
    Update__6CActorFf(self, dt);
    if (dt != 0.0f) {
        self->speed = self->position - self->lastPosition;
        self->speed *= 1.0f / dt;
    } else {
        self->speed.Zero();
    }
    if (self->hasFootCollision && !self->byte110 && !self->pad111[1])
        HandleFootSphereCollision__13CPlayerObjectFRC10CCollisionf(self, self->footCollision, dt);
    if (self->onGround) {
        self->value2824 = 0.0f;
        self->word2832 = 1;
        self->word2836 = 1;
    } else {
        self->word3360 = 0;
    }
    if (self->timer2196 > 0.0f)
        self->timer2196 -= dt;
    UpdateDrowningTimersAndApplyAnyDamage__13CPlayerObjectFf(self, dt);
    ++self->updates;
    if (!self->word2456)
        ++self->count2464;
    else
        self->count2464 = 0;
    self->word2460 = self->word2456;
    self->word2380 = 0;
    if (self->timer3252 > 0.0f)
        self->timer3252 -= dt;
    if (self->timer2708 > 0.0f)
        self->timer2708 -= dt;
    self->timer3228 += dt;
    if (self->direction.SquaredLength() != 0.0f)
        self->lastDirection = self->direction;
    Clear__14CRecentVictims(self->recentVictims);
    ManageVelocityOverride__13CPlayerObjectFf(self, dt);
    self->flags68 &= ~0x80000;
    ManageSinkingIntoGroundState__13CPlayerObjectFv(self);

    self->normals[self->Time()->frame % 5] = self->groundNormal;
    for (int i = 0; i < 5; ++i)
        self->averageNormal += self->normals[i];
    self->averageNormal /= 5.0f;
}
}
