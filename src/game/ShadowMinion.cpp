// Vexx (GJXP51) - Shadow Minion: fights with a weapon that it holds
// Range: 0x801DC484 - 0x801DD5FC (4472 bytes, 54 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x80285980-0x80285BAC and .bss 0x8031EC94-0x8031EC9C, so the constants must stay literals.
// The compiler makes the method table here. The build compares it with retail and links it from a unit of its own (link order).
#include "game/creature_species.hpp"
#include "game/collision_record.hpp"

class CGame;

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80285980[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802859AC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802859C8[] = "Filename not saved in release builds.";
extern const char lbl_802859F0[] = "";

extern "C" {
extern const CActorModeInfo m_ModeTable__13CShadowMinion[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
extern CGame* _g_JinxedGame;
void AddCounters__6CActorFi(CActor*, int number);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
}

extern "C" const CActorModeInfoList m_ModeHierarchy__13CShadowMinion = {m_ModeTable__13CShadowMinion, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__13CShadowMinion[] = {
    {22, "IdleLook", CShadowMinion::EnterIdleLook, CShadowMinion::AdvanceIdleLook, CShadowMinion::ExitIdleLook, 0, 0, 0},
    {19, "SwingLow", CShadowMinion::EnterSwingLow, CShadowMinion::AdvanceSwingLow, CShadowMinion::ExitSwingLow, 0, 0, 0},
    {20, "SwingHigh", CShadowMinion::EnterSwingHigh, CShadowMinion::AdvanceSwingHigh, CShadowMinion::ExitSwingHigh, 0, 0, 0},
    {21, "Throw", CShadowMinion::EnterThrow, CShadowMinion::AdvanceThrow, CShadowMinion::ExitThrow, 0, 0, 0},
    {23, "IdleAttack", CShadowMinion::EnterIdleAttack, CShadowMinion::AdvanceIdleAttack, CShadowMinion::ExitIdleAttack, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// INFERRED: the first counter holds the kind of the weapon. 1 to 4 are short ones, 5 is a long one that it throws.
struct CounterValue {
    int unknown0;
    int m_value;
};
struct Counters {
    int unknown0[2];
    CounterValue* m_values;
};
static inline const Counters* CountersOf(const CActor* actor) {
    return actor->m_specialties.Get() ? reinterpret_cast<const Counters*>(actor->m_specialties->m_counters) : 0;
}
static inline int WeaponKind(const CActor* actor) { return CountersOf(actor)->m_values->m_value; }

// 0x801DC484 (144 bytes)
void CShadowMinion::Begin() {
    AddCounters__6CActorFi(this, 1);
    CCreature::Begin();
    m_throwAlertTime = 7.0f;
    int kind = WeaponKind(this);
    m_approachDistance = kind == 5 ? 7.0f : kind == 3 ? 2.0f : 2.5f;
    DisableWeaponPlayerCollision();
}

// 0x801DC514 (220 bytes)
void CShadowMinion::Update(float time) {
    if (!HasReachablePlayer())
        return;
    MoveTowardsTarget(time);
    TurnTowardsTarget(time);
    if (ModeNumber(this) != 20 && ModeNumber(this) != 19 && ModeNumber(this) != 21)
        DetectPlayerAttack();
    CCreature::Update(time);
}

extern const char lbl_80285B00[] = "Minion did not have weapon";

extern "C" const CProperty MemberProperties__13CShadowMinion[] = {
    {"tad", 13, 1400, 0},
    {0, 0, 0, 0},
};

// 0x801DC5F0 (628 bytes): the minion must look at the player; with a long weapon nothing may stand between the two
int CShadowMinion::TargetIsWithinAttackRange(float factor) const {
    static float narrow = x_cos__Ff(0.5235988f);  // cosine of 30 degrees
    vector3 way = Player(this)->Position();
    way -= Position();
    vector3 forward = ForwardInWorld();
    NormalizeFlat(way);
    NormalizeFlat(forward);
    if (Dot(forward, way) > narrow) {
        if (WeaponKind(this) == 5) {
            vector3 path = Player(this)->Position();
            path -= Position();
            CCollision collision;
            if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(m_level, collision, this, 290, Position(), path, 0.0f))
                return 0;
        }
        return CCreature::TargetIsWithinAttackRange(factor);
    }
    return 0;
}

// 0x801DC864 (172 bytes)
int CShadowMinion::DoAttack() {
    int kind = WeaponKind(this);
    int entered = 0;
    switch (kind) {
    case 1:
    case 2:
        entered = SetMode(19);
        break;
    case 3:
    case 4:
        entered = SetMode(20);
        break;
    case 5:
        entered = SetMode(21);
        break;
    }
    return entered;
}

// 0x801DC910 (264 bytes)
void CShadowMinion::EnterEvadeMode() {
    CCreature* player = Player(this);
    StartCountdown(m_times.m_evade.Pick());
    m_enemy.Set(player);
    m_turnTarget.Set(player);
    m_moveTarget.Set(0);
    m_nudgeScale = 0.0f;
    m_nudgeScaleRate = 0.0f;
    m_increaseScale = 1.0f;
}

// String of the inline functions that wait for a resource; not used in this build.
extern const char lbl_80285B58[] = "Blocking on an async load for CRC=%x.\n";
// The functions from here on are inline: the compiler writes them out in the order of their definitions.

// 0x801DCA18 (12 bytes)
inline const CActorModeInfo* CShadowMinion::ModeTable() const {
    return m_ModeTable__13CShadowMinion;
}

// 0x801DCA24 (12 bytes)
inline const CActorModeInfoList* CShadowMinion::ModeHierarchy() const {
    return &m_ModeHierarchy__13CShadowMinion;
}

// 0x801DCA30 (32 bytes)
inline void CShadowMinion::EnterIdleLook(CActor& actor) {
    static_cast<CShadowMinion&>(actor).EnterIdleLookMode();
}

// 0x801DCA50 (32 bytes)
inline void CShadowMinion::AdvanceIdleLook(CActor& actor, float time) {
    static_cast<CShadowMinion&>(actor).AdvanceIdleLookMode(time);
}

// 0x801DCA70 (32 bytes)
inline void CShadowMinion::ExitIdleLook(CActor& actor) {
    static_cast<CShadowMinion&>(actor).ExitIdleLookMode();
}

// 0x801DCA90 (32 bytes)
inline void CShadowMinion::EnterSwingLow(CActor& actor) {
    static_cast<CShadowMinion&>(actor).EnterSwingLowMode();
}

// 0x801DCAB0 (32 bytes)
inline void CShadowMinion::AdvanceSwingLow(CActor& actor, float time) {
    static_cast<CShadowMinion&>(actor).AdvanceSwingLowMode(time);
}

// 0x801DCAD0 (32 bytes)
inline void CShadowMinion::ExitSwingLow(CActor& actor) {
    static_cast<CShadowMinion&>(actor).ExitSwingLowMode();
}

// 0x801DCAF0 (32 bytes)
inline void CShadowMinion::EnterSwingHigh(CActor& actor) {
    static_cast<CShadowMinion&>(actor).EnterSwingHighMode();
}

// 0x801DCB10 (32 bytes)
inline void CShadowMinion::AdvanceSwingHigh(CActor& actor, float time) {
    static_cast<CShadowMinion&>(actor).AdvanceSwingHighMode(time);
}

// 0x801DCB30 (32 bytes)
inline void CShadowMinion::ExitSwingHigh(CActor& actor) {
    static_cast<CShadowMinion&>(actor).ExitSwingHighMode();
}

// 0x801DCB50 (32 bytes)
inline void CShadowMinion::EnterThrow(CActor& actor) {
    static_cast<CShadowMinion&>(actor).EnterThrowMode();
}

// 0x801DCB70 (32 bytes)
inline void CShadowMinion::AdvanceThrow(CActor& actor, float time) {
    static_cast<CShadowMinion&>(actor).AdvanceThrowMode(time);
}

// 0x801DCB90 (32 bytes)
inline void CShadowMinion::ExitThrow(CActor& actor) {
    static_cast<CShadowMinion&>(actor).ExitThrowMode();
}

// 0x801DCBB0 (32 bytes)
inline void CShadowMinion::EnterIdleAttack(CActor& actor) {
    static_cast<CShadowMinion&>(actor).EnterIdleAttackMode();
}

// 0x801DCBD0 (32 bytes)
inline void CShadowMinion::AdvanceIdleAttack(CActor& actor, float time) {
    static_cast<CShadowMinion&>(actor).AdvanceIdleAttackMode(time);
}

// 0x801DCBF0 (32 bytes)
inline void CShadowMinion::ExitIdleAttack(CActor& actor) {
    static_cast<CShadowMinion&>(actor).ExitIdleAttackMode();
}

// 0x801DCC10 (48 bytes)
CShadowMinion::~CShadowMinion() {}

// The original linker removed the separate copy of the constructor, but kept its constants (0x80285B80). The game runs the copy that is expanded in Make.
inline STRIPPED_BY_LINKER CShadowMinion::CShadowMinion(const char* name, const char* className, const char* geometryFileName) : CCreature(name, className, geometryFileName) {
    m_throwAlertTime = 0.0f;
    m_hasFixedNudges = 1;
}

// 0x801DCC40 (112 bytes)
inline CActor* CShadowMinion::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CShadowMinion(name, className, geometryFileName);
}

// 0x801DCCB0 (152 bytes): drops everything that it holds
inline void CShadowMinion::End() {
    for (int left = DrivenMachinePartCount(); left > 0; --left) {
        CActor* part = DrivenMachinePart(0);
        if (part)
            part->End();
        else
            LogWarning__5CGameFPCce(_g_JinxedGame, lbl_80285B00);
        RemoveDrivenMachinePart(part);
    }
    CActor::End();
}

// 0x801DCD48 (104 bytes)
inline int CShadowMinion::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__13CShadowMinion) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801DCDB0 (72 bytes)
inline void CShadowMinion::HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage) {
    if (ModeId() == 6)
        damage = 0.0f;
    CCreature::HandleAttackFromPlayer(player, attack, damage);
}

// 0x801DCDF8 (60 bytes)
inline void CShadowMinion::HandleBeingHurt() {
    if (ModeId() != 6)
        CCreature::HandleBeingHurt();
}

// 0x801DCE34 (8 bytes)
inline int CShadowMinion::BounceAndDamagePlayerOnCollision() const {
    return 0;
}

// 0x801DCE3C (92 bytes)
inline int CShadowMinion::ShouldIgnoreObstacleHandling() const {
    return ModeNumber(this) == 19 || ModeNumber(this) == 20 || ModeNumber(this) == 21;
}

// 0x801DCE98 (56 bytes)
inline int CShadowMinion::EnterRecoverOrNextBestMode() {
    return SetMode(6);
}

// 0x801DCED0 (92 bytes)
inline int CShadowMinion::DoIdle() {
    int mode = x_irand__Fii(0, 4) == 0 ? 1 : 22;
    return SetMode(mode);
}

// 0x801DCF2C (116 bytes)
inline void CShadowMinion::AdvanceIdleMode(float time) {
    if (m_countdown.m_hasExpired) {
        SetMode(0);
        DoIdle();
    } else {
        CCreature::AdvanceIdleMode(time);
    }
}

// 0x801DCFA0 (208 bytes)
inline void CShadowMinion::EnterApproachMode() {
    StartCountdown(m_times.m_approach.Pick());
    SetTargets(Player(this));
}

// 0x801DD070 (4 bytes)
inline void CShadowMinion::EnterIdleLookMode() {}

// 0x801DD074 (68 bytes)
inline void CShadowMinion::AdvanceIdleLookMode(float) {
    if (m_animationHasEnded)
        EnterPatrolOrNextBestMode();
}

// 0x801DD0B8 (4 bytes)
inline void CShadowMinion::ExitIdleLookMode() {}

// 0x801DD0BC (32 bytes)
inline void CShadowMinion::EnterSwingLowMode() {
    EnableWeaponPlayerCollision();
}

// 0x801DD0DC (172 bytes)
inline void CShadowMinion::AdvanceSwingLowMode(float) {
    ResetTargets();
    if (m_animationHasEnded) {
        if (HitStunLeft(Player(this)) > 0.0f)
            SetMode(13);
        else
            SetMode(6);
    }
}

// 0x801DD188 (32 bytes)
inline void CShadowMinion::ExitSwingLowMode() {
    DisableWeaponPlayerCollision();
}

// 0x801DD1A8 (32 bytes)
inline void CShadowMinion::EnterSwingHighMode() {
    EnableWeaponPlayerCollision();
}

// 0x801DD1C8 (172 bytes)
inline void CShadowMinion::AdvanceSwingHighMode(float) {
    ResetTargets();
    if (m_animationHasEnded) {
        if (HitStunLeft(Player(this)) > 0.0f)
            SetMode(13);
        else
            SetMode(6);
    }
}

// 0x801DD274 (32 bytes)
inline void CShadowMinion::ExitSwingHighMode() {
    DisableWeaponPlayerCollision();
}

// 0x801DD294 (32 bytes)
inline void CShadowMinion::EnterThrowMode() {
    EnableWeaponPlayerCollision();
}

// 0x801DD2B4 (192 bytes)
inline void CShadowMinion::AdvanceThrowMode(float) {
    SetTargets(Player(this));
    if (m_animationHasEnded) {
        if (HitStunLeft(Player(this)) > 0.0f)
            SetMode(13);
        else
            SetMode(6);
    }
}

// 0x801DD374 (4 bytes)
inline void CShadowMinion::ExitThrowMode() {}

// 0x801DD378 (96 bytes)
inline void CShadowMinion::EnableWeaponPlayerCollision() {
    int count = DrivenMachinePartCount();
    for (int i = 0; i < count; i++)
        DrivenMachinePart(i)->m_alsoIgnores &= ~8;
}

// 0x801DD3D8 (96 bytes)
inline void CShadowMinion::DisableWeaponPlayerCollision() {
    int count = DrivenMachinePartCount();
    for (int i = 0; i < count; i++)
        DrivenMachinePart(i)->m_alsoIgnores |= 8;
}

// 0x801DD438 (68 bytes)
inline void CShadowMinion::AdvanceEvadeMode(float) {
    if (m_countdown.m_hasExpired)
        EnterAttackOrNextBestMode();
}

// 0x801DD47C (60 bytes)
inline void CShadowMinion::ExitEvadeMode() {
    CCreature::ExitEvadeMode();
    m_nudgeScale = 1.0f;
    m_nudgeScaleRate = 1.0f;
}

// 0x801DD4B8 (4 bytes)
inline void CShadowMinion::EnterIdleAttackMode() {}

// 0x801DD4BC (180 bytes)
inline void CShadowMinion::AdvanceIdleAttackMode(float) {
    if (HitStunLeft(Player(this)) == 0.0f) {
        if (DetectPlayer())
            EnterApproachOrNextBestMode();
        else
            EnterPatrolOrNextBestMode();
    }
}

// 0x801DD570 (4 bytes)
inline void CShadowMinion::ExitIdleAttackMode() {}

// 0x801DD574 (136 bytes)
inline int CShadowMinion::EnterAttackOrNextBestMode() {
    if (HitStunLeft(Player(this)) > 0.0f)
        return SetMode(23);
    return CCreature::EnterAttackOrNextBestMode();
}
