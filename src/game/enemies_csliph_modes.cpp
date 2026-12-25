// Vexx (GJXP51) - Sliph modes: hides for a random time, then attacks; Snuffle: update
// Range: 0x801E0134 - 0x801E0A08 (2260 bytes, 41 functions)
// Built with -mps-float. Owns .rodata 0x802860B0-0x802860F8, so the constants must stay literals.
#include "game/creature_species.hpp"

// INFERRED: the name
struct CRandomTimer {
    void Start() {
        m_limit = m_base + x_frand__Fff(-m_variation, m_variation);
        m_limit = maxFloat(m_limit, 0.0f);
        m_elapsed = 0.0f;
    }
    bool Advance(float time) {
        m_elapsed += time;
        return m_elapsed > m_limit;
    }

    float m_base;
    float m_variation;
    float m_limit;
    float m_elapsed;
};

class CSliph : public CCreature {
public:
    CSliph(const char* name, const char* className, const char* geometryFileName);
    virtual ~CSliph();
    virtual void EnterAttackMode();
    virtual int DoIdle();
    virtual void AdvanceRecoverMode(float time);

    void EnterHideMode();
    void AdvanceHideMode(float time);
    void ExitHideMode();
    void EnterPeekMode();
    void AdvancePeekMode(float time);
    void ExitPeekMode();
    void EnterEnterHoleMode();
    void AdvanceEnterHoleMode(float time);
    void ExitEnterHoleMode();
    void EnterExitHoleMode();
    void AdvanceExitHoleMode(float time);
    void ExitExitHoleMode();
    void EnterAttack1Mode();
    void AdvanceAttack1Mode(float time);
    void ExitAttack1Mode();
    void EnterAttack2Mode();
    void AdvanceAttack2Mode(float time);
    void ExitAttack2Mode();
    void EnterAttack3Mode();
    void AdvanceAttack3Mode(float time);
    void ExitAttack3Mode();
    void EnterAttack4Mode();
    void AdvanceAttack4Mode(float time);
    void ExitAttack4Mode();
    void EnterAttack5Mode();
    void AdvanceAttack5Mode(float time);
    void ExitAttack5Mode();
    void EnterAttack6Mode();
    void AdvanceAttack6Mode(float time);
    void ExitAttack6Mode();
    void EnterAttack7Mode();
    void AdvanceAttack7Mode(float time);
    void ExitAttack7Mode();
    void EnterThrowMode();
    void AdvanceThrowMode(float time);
    void ExitThrowMode();

    char unknown1400[80];
    vector3 m_attackPoint;   // 1480
    char unknown1492[12];
    CRandomTimer m_hidden;   // 1504
};

extern "C" void fn_801DF92C(int initialize, int priority);

// 0x801E0134 (128 bytes)
void CSliph::EnterAttackMode() {
    CTarget* enemy = &m_enemy;
    CCreature::EnterAttackMode();
    enemy->fn_801D3518(Player(this));
    m_attackPoint = Player(this)->m_position;
    m_ignores |= 0x20;
}

// 0x801E01B4 (144 bytes)
void CSliph::EnterHideMode() {
    SetRendered(0);
    m_alsoIgnores |= 8;
    ResetTargets();
    m_hidden.Start();
}

// 0x801E0244 (192 bytes)
void CSliph::AdvanceHideMode(float time) {
    if (m_hidden.Advance(time))
        SetMode(20);
    CActor* enemy = m_enemy.Actor();
    if (enemy != 0 && !IgnoreThisTarget(*enemy))
        SetMode(22);
}

// 0x801E0304 (128 bytes)
void CSliph::ExitHideMode() {
    m_hidden.Start();
    m_alsoIgnores &= ~8;
}

// 0x801E0384 (4 bytes)
void CSliph::EnterPeekMode() {}

// 0x801E0388 (88 bytes)
void CSliph::AdvancePeekMode(float) {
    SetRendered(1);
    if (m_animationHasEnded)
        SetMode(21);
}

// 0x801E03E0 (4 bytes)
void CSliph::ExitPeekMode() {}

// 0x801E03E4 (4 bytes)
void CSliph::EnterEnterHoleMode() {}

// 0x801E03E8 (72 bytes)
void CSliph::AdvanceEnterHoleMode(float) {
    if (m_animationHasEnded)
        SetMode(19);
}

// 0x801E0430 (4 bytes)
void CSliph::ExitEnterHoleMode() {}

// 0x801E0434 (4 bytes)
void CSliph::EnterExitHoleMode() {}

// 0x801E0438 (88 bytes)
void CSliph::AdvanceExitHoleMode(float) {
    SetRendered(1);
    if (m_animationHasEnded)
        SetMode(1);
}

// 0x801E0490 (4 bytes)
void CSliph::ExitExitHoleMode() {}

// 0x801E0494 (96 bytes)
int CSliph::DoIdle() {
    int changed;
    if (ModeId() == 22)
        changed = 0;
    else
        changed = SetMode(1);
    return changed;
}

// 0x801E04F4 (72 bytes)
void CSliph::AdvanceRecoverMode(float) {
    if (m_animationHasEnded)
        SetMode(1);
}

// 0x801E053C (4 bytes)
void CSliph::EnterAttack1Mode() {}

// 0x801E0540 (104 bytes)
void CSliph::AdvanceAttack1Mode(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E05A8 (4 bytes)
void CSliph::ExitAttack1Mode() {}

// 0x801E05AC (4 bytes)
void CSliph::EnterAttack2Mode() {}

// 0x801E05B0 (104 bytes)
void CSliph::AdvanceAttack2Mode(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E0618 (4 bytes)
void CSliph::ExitAttack2Mode() {}

// 0x801E061C (4 bytes)
void CSliph::EnterAttack3Mode() {}

// 0x801E0620 (104 bytes)
void CSliph::AdvanceAttack3Mode(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E0688 (4 bytes)
void CSliph::ExitAttack3Mode() {}

// 0x801E068C (4 bytes)
void CSliph::EnterAttack4Mode() {}

// 0x801E0690 (104 bytes)
void CSliph::AdvanceAttack4Mode(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E06F8 (4 bytes)
void CSliph::ExitAttack4Mode() {}

// 0x801E06FC (4 bytes)
void CSliph::EnterAttack5Mode() {}

// 0x801E0700 (104 bytes)
void CSliph::AdvanceAttack5Mode(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E0768 (4 bytes)
void CSliph::ExitAttack5Mode() {}

// 0x801E076C (4 bytes)
void CSliph::EnterAttack6Mode() {}

// 0x801E0770 (104 bytes)
void CSliph::AdvanceAttack6Mode(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E07D8 (4 bytes)
void CSliph::ExitAttack6Mode() {}

// 0x801E07DC (4 bytes)
void CSliph::EnterAttack7Mode() {}

// 0x801E07E0 (104 bytes)
void CSliph::AdvanceAttack7Mode(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E0848 (4 bytes)
void CSliph::ExitAttack7Mode() {}

// 0x801E084C (4 bytes)
void CSliph::EnterThrowMode() {}

// 0x801E0850 (196 bytes)
void CSliph::AdvanceThrowMode(float) {
    m_turningScale = 0.0f;
    if (m_animationHasEnded) {
        SetMode(21);
        m_ignorePlayerTimeLeft = m_ignorePlayerTime.Pick();
    }
}

// 0x801E0914 (4 bytes)
void CSliph::ExitThrowMode() {}

// 0x801E0918 (44 bytes)
extern "C" void fn_801E0918() {
    fn_801DF92C(1, 0xFFFF);
}

// 0x801E0944 (196 bytes)
void CSnuffle::fn_801E0944(float time) {
    if (!fn_801CD7E8())
        return;
    if (Mode(this) != 16) {
        if (Mode(this) != 19 && Mode(this) != 20)
            MoveTowardsTarget(time);
        TurnTowardsTarget(time);
    }
    CCreature::Update(time);
}