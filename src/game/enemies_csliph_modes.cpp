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
    void fn_801E053C();  // PS2: EnterAttack1Mode
    void fn_801E0540(float time);  // PS2: AdvanceAttack1Mode
    void fn_801E05A8();  // PS2: ExitAttack1Mode
    void fn_801E05AC();  // PS2: EnterAttack2Mode
    void fn_801E05B0(float time);  // PS2: AdvanceAttack2Mode
    void fn_801E0618();  // PS2: ExitAttack2Mode
    void fn_801E061C();  // PS2: EnterAttack3Mode
    void fn_801E0620(float time);  // PS2: AdvanceAttack3Mode
    void fn_801E0688();  // PS2: ExitAttack3Mode
    void fn_801E068C();  // PS2: EnterAttack4Mode
    void fn_801E0690(float time);  // PS2: AdvanceAttack4Mode
    void fn_801E06F8();  // PS2: ExitAttack4Mode
    void fn_801E06FC();  // PS2: EnterAttack5Mode
    void fn_801E0700(float time);  // PS2: AdvanceAttack5Mode
    void fn_801E0768();  // PS2: ExitAttack5Mode
    void fn_801E076C();  // PS2: EnterAttack6Mode
    void fn_801E0770(float time);  // PS2: AdvanceAttack6Mode
    void fn_801E07D8();  // PS2: ExitAttack6Mode
    void fn_801E07DC();  // PS2: EnterAttack7Mode
    void fn_801E07E0(float time);  // PS2: AdvanceAttack7Mode
    void fn_801E0848();  // PS2: ExitAttack7Mode
    void fn_801E084C();  // PS2: EnterThrowMode
    void fn_801E0850(float time);  // PS2: AdvanceThrowMode
    void fn_801E0914();  // PS2: ExitThrowMode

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
void CSliph::fn_801E053C() {}

// 0x801E0540 (104 bytes)
void CSliph::fn_801E0540(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E05A8 (4 bytes)
void CSliph::fn_801E05A8() {}

// 0x801E05AC (4 bytes)
void CSliph::fn_801E05AC() {}

// 0x801E05B0 (104 bytes)
void CSliph::fn_801E05B0(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E0618 (4 bytes)
void CSliph::fn_801E0618() {}

// 0x801E061C (4 bytes)
void CSliph::fn_801E061C() {}

// 0x801E0620 (104 bytes)
void CSliph::fn_801E0620(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E0688 (4 bytes)
void CSliph::fn_801E0688() {}

// 0x801E068C (4 bytes)
void CSliph::fn_801E068C() {}

// 0x801E0690 (104 bytes)
void CSliph::fn_801E0690(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E06F8 (4 bytes)
void CSliph::fn_801E06F8() {}

// 0x801E06FC (4 bytes)
void CSliph::fn_801E06FC() {}

// 0x801E0700 (104 bytes)
void CSliph::fn_801E0700(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E0768 (4 bytes)
void CSliph::fn_801E0768() {}

// 0x801E076C (4 bytes)
void CSliph::fn_801E076C() {}

// 0x801E0770 (104 bytes)
void CSliph::fn_801E0770(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E07D8 (4 bytes)
void CSliph::fn_801E07D8() {}

// 0x801E07DC (4 bytes)
void CSliph::fn_801E07DC() {}

// 0x801E07E0 (104 bytes)
void CSliph::fn_801E07E0(float) {
    if (ModeTime() > 0.5f)
        SetMode(12);
}

// 0x801E0848 (4 bytes)
void CSliph::fn_801E0848() {}

// 0x801E084C (4 bytes)
void CSliph::fn_801E084C() {}

// 0x801E0850 (196 bytes)
void CSliph::fn_801E0850(float) {
    m_turningScale = 0.0f;
    if (m_animationHasEnded) {
        SetMode(21);
        m_ignorePlayerTimeLeft = m_ignorePlayerTime.Pick();
    }
}

// 0x801E0914 (4 bytes)
void CSliph::fn_801E0914() {}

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