// Vexx (GJXP51) - Bosses: modes of the monster Yabu; the big fireball of the second normal Yabu
// Range: 0x801C0004 - 0x801C07A8 (1956 bytes, 33 functions)
#include "game/creature_bosses.hpp"

// CActor::SetAnimationMultiplier and UseGroundInfo. The shared class does not have the first number, nor the second function.
extern "C" {
void setAnimationMultiplier(CActor*, int, float);
void UseGroundInfo__6CActorFi(CActor*, int);
}

namespace Bosses {

void CMonsterYabu::AdvanceAttackLandMode(float) {
    const float chaseTime = 0.2f;
    if (ModeTime() > chaseTime)
        m_turnTarget.fn_801D3518(0);
    if (m_animationHasEnded)
        SetMode(4);
}

void CMonsterYabu::ExitAttackLandMode() {
    if (HealthOf(this) < 2.0f)
        m_isAlmostDead = true;
    TurnOnCollisionWithPlayer();
}

void CMonsterYabu::EnterAttackInhaleMode() {
    CLevel* level = m_level;
    CTarget* target = &m_turnTarget;
    target->fn_801D3518(Player__6CLevelCFi(level, 0));
}

void CMonsterYabu::AdvanceAttackInhaleMode(float) {
    if (m_animationHasEnded)
        SetMode(27);
}

void CMonsterYabu::ExitAttackInhaleMode() {}
void CMonsterYabu::EnterAttackFireBreatheMode() {}

void CMonsterYabu::AdvanceAttackFireBreatheMode(float) {
    if (m_animationHasEnded) {
        if (m_repeats > 0) {
            m_repeats--;
            SetMode(26);
        } else {
            m_repeats = -1;
            SetMode(4);
        }
    }
}

void CMonsterYabu::ExitAttackFireBreatheMode() { m_attackPeriod.Restart(); }
void CMonsterYabu::EnterSlapHitMode() {}

void CMonsterYabu::AdvanceSlapHitMode(float) {
    if (m_animationHasEnded)
        SetMode(4);
}

void CMonsterYabu::ExitSlapHitMode() {}

void CMonsterYabu::EnterSlapMissMode() {
    ResetTargets();
    const CHealthTable<5>& speeds = m_animationSpeeds;
    setAnimationMultiplier(this, 1, speeds.At((int)HealthOf(this) - 1));
}

void CMonsterYabu::ExitSlapMissMode() { setAnimationMultiplier(this, 1, 1.0f); }
void CMonsterYabu::EnterHitInFaceMode() { ResetTargets(); }

void CMonsterYabu::AdvanceHitInFaceMode(float) {
    if (m_animationHasEnded)
        SetMode(8);
}

void CMonsterYabu::ExitHitInFaceMode() {}
void CMonsterYabu::EnterHitInAssMode() {}

void CMonsterYabu::AdvanceHitInAssMode(float) {
    if (m_animationHasEnded)
        SetMode(32);
}

void CMonsterYabu::ExitHitInAssMode() {}
void CMonsterYabu::EnterOnBackMode() {}

void CMonsterYabu::AdvanceOnBackMode(float) {
    float time = ModeTime();
    const CHealthTable<5>& waits = m_waitTimes;
    if (time > waits.At((int)HealthOf(this) - 1))
        SetMode(12);
}

void CMonsterYabu::ExitOnBackMode() {}
void CMonsterYabu::EnterHitReactionMode() { m_hitCount++; }

void CMonsterYabu::AdvanceHitReactionMode(float) {
    if (m_animationHasEnded)
        SetMode(12);
}

void CMonsterYabu::ExitJumpTurnMode() {
    setAnimationMultiplier(this, 1, 1.0f);
    m_speedMultiplier = 1.0f;
    UseGroundInfo__6CActorFi(this, 0);
    m_isCharging = false;
}

void CMonsterYabu::ExitHitReactionMode() {}

}

// The code below was a separate source file. Its constants start with this word, which nothing in the game reads.
extern "C" {
extern const float lbl_80282DF8;
const float lbl_80282DF8 = 0.0f;

typedef Bosses::CNormalYabu2::CYabuBigFireball CYabuBigFireball;

void __dt_t8safe_ptr1Z6CActor(ActorRef*, int);
void __ct__17safe_ptr_6CActor_FP6CActor(ActorRef*, CActor*);
extern const void* const __vt__Q36Bosses12CNormalYabu216CYabuBigFireball[];  // the method table of CYabuBigFireball
extern const CActorModeInfo m_ModeTable__Q26Bosses12CNormalYabu2[];
extern const CActorModeInfoList m_ModeHierarchy__Q26Bosses12CNormalYabu2;
void fn_801C3840(CCreature* self, const char* name, const char* className, const char* geometryFileName);  // the constructor of CCreature
void __dt__9CCreatureFv(CCreature*, int);

void __dt__Q36Bosses12CNormalYabu216CYabuBigFireballFv(CYabuBigFireball* self, int flags) {
    SetMethodTable(self, __vt__Q36Bosses12CNormalYabu216CYabuBigFireball);
    __dt_t8safe_ptr1Z6CActor(&self->m_owner, 2);
    __dt__9CCreatureFv(self, flags);
}

CYabuBigFireball* Make__Q36Bosses12CNormalYabu216CYabuBigFireballFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    CYabuBigFireball* self = static_cast<CYabuBigFireball*>(operator new(sizeof(CYabuBigFireball)));
    fn_801C3840(self, name, className, geometryFileName);
    SetMethodTable(self, __vt__Q36Bosses12CNormalYabu216CYabuBigFireball);
    self->m_player = 0;
    self->m_lastPosition.Set(0.0f, 0.0f, 0.0f);
    __ct__17safe_ptr_6CActor_FP6CActor(&self->m_owner, 0);
    self->unknown1428 = false;
    self->m_isFast = false;
    self->unknown1430 = false;
    return self;
}
}

namespace Bosses {

void CNormalYabu2::CYabuBigFireball::Setup() {
    CCreature::Setup();
    unknown1192 = -1.0f;
    m_player = Player__6CLevelCFi(m_level, 0);
    m_lastPosition = Player__6CLevelCFi(m_level, 0)->m_position;
    m_alsoIgnores |= 0x140;
    AddPublicSetting(static_cast<PublicSettingType>(0x80000));
}

int CNormalYabu2::CYabuBigFireball::BounceAndDamagePlayerOnCollision() const { return 0; }

// 0x801C06F8: faster for a boss with one health point.
float CNormalYabu2::CYabuBigFireball::MovingSpeed() const {
    const float fastSpeed = 7.0f;
    const CBaseNormalYabu* owner = static_cast<const CBaseNormalYabu*>(m_owner());
    if (owner && owner->m_fireballs.HasRoom() && HealthOf(owner) == 1.0f && m_isFast)
        return fastSpeed;
    return CCreature::MovingSpeed();
}

const CActorModeInfo* CNormalYabu2::ModeTable() const { return m_ModeTable__Q26Bosses12CNormalYabu2; }
const CActorModeInfoList* CNormalYabu2::ModeHierarchy() const { return &m_ModeHierarchy__Q26Bosses12CNormalYabu2; }

}
