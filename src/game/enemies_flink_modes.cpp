// Vexx (GJXP51) - Yabu guard: creation, damage and modes
// Range: 0x801E3794 - 0x801E4174 (2528 bytes, 36 functions)
// Built with -mps-float. Owns .rodata 0x802867B8-0x802867F8, so the constants must stay literals.
#include "game/creature_species.hpp"

extern "C" {
extern const CActorModeInfo m_ModeTable__10CYabuGuard[];
extern const CActorModeInfoList m_ModeHierarchy__10CYabuGuard;
extern const CProperty MemberProperties__10CYabuGuard[];
extern const int FlankAnimationOverlays__23_unnamed_YabuGuard_cpp_[2];
extern const void* const __vt__10CYabuGuard[];  // the method table of CYabuGuard
extern int lbl_8031ECD8;
void fn_801C3840(CCreature* self, const char* name, const char* className, const char* geometryFileName);  // the constructor of CCreature
void __dt__9CCreatureFv(CCreature* self);

// 0x801E3794 (40 bytes)
void fn_801E3794(int initialize, unsigned short priority) {
    if (priority == 0xFFFF && initialize != 0)
        lbl_8031ECD8 = 0;
}
}

// 0x801E37BC (12 bytes)
const CActorModeInfo* CYabuGuard::ModeTable() const {
    return m_ModeTable__10CYabuGuard;
}

// 0x801E37C8 (12 bytes)
const CActorModeInfoList* CYabuGuard::ModeHierarchy() const {
    return &m_ModeHierarchy__10CYabuGuard;
}

extern "C" {
// The functions of the modes "SwingAxe" and "PullAxe" in the mode table

// 0x801E37D4 (32 bytes)
void EnterSwingAxe__10CYabuGuardFR6CActor(CYabuGuard& guard) {
    guard.EnterSwingAxeMode();
}

// 0x801E37F4 (32 bytes)
void AdvanceSwingAxe__10CYabuGuardFR6CActorf(CYabuGuard& guard, float time) {
    guard.AdvanceSwingAxeMode(time);
}

// 0x801E3814 (32 bytes)
void ExitSwingAxe__10CYabuGuardFR6CActor(CYabuGuard& guard) {
    guard.ExitSwingAxeMode();
}

// 0x801E3834 (32 bytes)
void EnterPullAxe__10CYabuGuardFR6CActor(CYabuGuard& guard) {
    guard.EnterPullAxeMode();
}

// 0x801E3854 (32 bytes)
void AdvancePullAxe__10CYabuGuardFR6CActorf(CYabuGuard& guard, float time) {
    guard.AdvancePullAxeMode(time);
}

// 0x801E3874 (32 bytes)
void ExitPullAxe__10CYabuGuardFR6CActor(CYabuGuard& guard) {
    guard.ExitPullAxeMode();
}

// 0x801E3894 (48 bytes)
void __dt__10CYabuGuardFv(CYabuGuard* self) {
    SetMethodTable(self, __vt__10CYabuGuard);
    __dt__9CCreatureFv(self);
}

// 0x801E38C4 (120 bytes)
CYabuGuard* Make__10CYabuGuardFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    CYabuGuard* guard = static_cast<CYabuGuard*>(operator new(1416));
    fn_801C3840(guard, name, className, geometryFileName);
    SetMethodTable(guard, __vt__10CYabuGuard);
    guard->m_swingElapsed = 0.0f;
    guard->m_swingTime = 0.0f;
    guard->m_swingProbability = 0.0f;
    guard->m_hasFixedNudges = 1;
    return guard;
}
}

// 0x801E393C (52 bytes)
void CYabuGuard::Setup() {
    CCreature::Setup();
    unknown109 = 0;
}

// 0x801E3970 (104 bytes)
int CYabuGuard::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__10CYabuGuard) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801E39D8 (64 bytes)
int CYabuGuard::ChooseFlankAnimationOverlay() {
    const int* overlays = FlankAnimationOverlays__23_unnamed_YabuGuard_cpp_;
    return overlays[x_rand2__Fii(0, 1)];
}

// 0x801E3A18 (68 bytes)
int CYabuGuard::ShouldIgnoreObstacleHandling() const {
    return Mode(this) == 19 || Mode(this) == 20;
}

// 0x801E3A5C (44 bytes)
int CYabuGuard::IsAbleToLeaveStunModeToEnter(int mode) const {
    int result = 0;
    if (mode == 6 || (mode == 16 && m_isDying != 0))
        result = 1;
    return result;
}

// 0x801E3A88 (60 bytes)
void CYabuGuard::HandleDamage(CDamageInfo& damage, int option) {
    if (ModeId() != 6)
        CCreature::HandleDamage(damage, option);
}

// 0x801E3AC4 (108 bytes)
int CYabuGuard::DoAttack() {
    float value = x_frand__Fff(0.0f, 1.0f);
    int mode = value <= m_swingProbability ? 19 : 5;
    return SetMode(mode);
}

// 0x801E3B30 (116 bytes)
void CYabuGuard::HandleCollisionWithPlayer(CActor& player, const CCollision& collision) {
    if (ModeId() != 6) {
        CCreature::HandleCollisionWithPlayer(player, collision);
    } else if (Attacker(player).m_bounceKind == 2) {
        m_isDying = 1;
        SetHealth__6CActorFfii(this, 1, 1, 0.0f);
    }
}

// 0x801E3BA4 (8 bytes)
int CYabuGuard::BounceAndDamagePlayerOnCollision() const {
    return 0;
}

// 0x801E3BAC (8 bytes)
int CYabuGuard::MovesTowardsTargetDuringAttack() const {
    return 0;
}

// 0x801E3BB4 (168 bytes)
int CYabuGuard::EnterRecoverOrNextBestMode() {
    if (ModeId() == 8)
        return EnterMode(this, 6);
    if (x_rand2__Fii(0, 99) > 69)
        return EnterMode(this, 12);
    m_ignorePlayerTimeLeft = 0.5f;
    return EnterMode(this, 1);
}

// 0x801E3C5C (56 bytes)
int CYabuGuard::EnterRetreatOrNextBestMode() {
    return SetMode(1);
}

// 0x801E3C94 (116 bytes)
void CYabuGuard::EnterSwingAxeMode() {
    m_swingElapsed = 0.0f;
    m_increaseScale = 1.0f;
    m_moveTarget = m_enemy;
}

// 0x801E3D08 (204 bytes)
void CYabuGuard::AdvanceSwingAxeMode(float time) {
    CActor* enemy = m_enemy.Actor();
    m_increaseScale = 1.0f;
    if (!enemy) {
        m_turningScale = 1.0f;
        m_movementScale = 1.0f;
        EnterIdleOrNextBestMode();
    } else if (m_animationHasEnded) {
        m_swingElapsed += time;
        if (m_swingElapsed >= m_swingTime)
            SetMode(20);
    }
}

// 0x801E3DD4 (4 bytes)
void CYabuGuard::ExitSwingAxeMode() {
}

// 0x801E3DD8 (4 bytes)
void CYabuGuard::EnterPullAxeMode() {
}

// 0x801E3DDC (212 bytes)
void CYabuGuard::AdvancePullAxeMode(float) {
    CActor* enemy = m_enemy.Actor();
    m_increaseScale = 1.0f;
    if (!enemy) {
        EnterIdleOrNextBestMode();
    } else if (m_animationHasEnded) {
        if (HitStunLeft(enemy) > 0.0f)
            EnterRecoverOrNextBestMode();
        else
            EnterApproachOrNextBestMode();
    }
}

// 0x801E3EB0 (4 bytes)
void CYabuGuard::ExitPullAxeMode() {
}

// 0x801E3EB4 (128 bytes)
void CYabuGuard::AdvanceEvadeMode(float) {
    m_increaseScale = 1.0f;
    if (m_countdown.m_hasExpired != 0) {
        if (Player(this)->ModeId() != 214)
            EnterApproachOrNextBestMode();
    }
}

// 0x801E3F34 (164 bytes)
void CYabuGuard::AdvanceFlankMode(float) {
    if (m_animationHasEnded) {
        if (!IgnoreThisTarget(*Player(this)))
            EnterApproachOrNextBestMode();
        else
            EnterReturnOrNextBestMode();
    } else {
        m_enemy.fn_801D3518(Player(this));
        FlankTarget();
    }
}

// 0x801E3FD8 (56 bytes)
void CYabuGuard::EnterRecoverMode() {
    CCreature::EnterRecoverMode();
    m_speedMultiplier = 1.5f;
}

// 0x801E4010 (72 bytes)
void CYabuGuard::AdvanceRecoverMode(float time) {
    CTarget* turnTarget = &m_turnTarget;
    CCreature::AdvanceRecoverMode(time);
    turnTarget->fn_801D3518(Player(this));
}

// 0x801E4058 (68 bytes)
void CYabuGuard::ExitRecoverMode() {
    m_increaseScale = 1.0f;
    CCreature::ExitRecoverMode();
    m_speedMultiplier = 1.0f;
}

// 0x801E409C (112 bytes)
void CYabuGuard::AdvanceIdleMode(float time) {
    if (fn_801C7760() > 0.0f)
        m_turnTarget.fn_801D3518(Player(this));
    CCreature::AdvanceIdleMode(time);
}

// 0x801E410C (104 bytes)
void CYabuGuard::AdvanceStunnedMode(float) {
    const float shortest = 0.5f;
    if (ModeTime() > shortest)
        SetMode(6);
}
