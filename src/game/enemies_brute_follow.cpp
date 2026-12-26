// Vexx (GJXP51) - Moddax: attack mode, update
// Range: 0x801D6DD8 - 0x801D6F94 (444 bytes, 5 functions)
// Built with -mps-float. Owns .rodata 0x80285154-0x8028515C, so the constants must stay literals.
#include "game/creature_species.hpp"

extern "C" {
extern const CActorModeInfo lbl_80285124[];
extern const CActorModeInfoList lbl_8028511C;
extern const void* const lbl_802C7810[];  // the method table of CModdax
void __dt__9CCreatureFv(CCreature* self);
}

// 0x801D6DD8 (256 bytes)
void CModdax::fn_801D6DD8(float) {
    CActor* enemy = m_enemy.Actor();
    m_increaseScale = 1.0f;
    if (!enemy || !IsAttackable(enemy)) {
        EnterIdleOrNextBestMode();
    } else if (m_animationHasEnded) {
        SetMode(0);
        if (HitStunLeft(enemy) > 0.0f)
            EnterRecoverOrNextBestMode();
        else
            EnterAlertOrNextBestMode();
    }
}

extern "C" {
// 0x801D6ED8 (12 bytes): slot 74 of the method table, ModeTable
const CActorModeInfo* fn_801D6ED8() {
    return lbl_80285124;
}

// 0x801D6EE4 (12 bytes): slot 75, ModeHierarchy
const CActorModeInfoList* fn_801D6EE4() {
    return &lbl_8028511C;
}

// 0x801D6EF0 (48 bytes): the destructor
void fn_801D6EF0(CModdax* self) {
    SetMethodTable(self, lbl_802C7810);
    __dt__9CCreatureFv(self);
}
}

// 0x801D6F20 (116 bytes)
void CModdax::fn_801D6F20(float time) {
    if (fn_801CD7E8()) {
        MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}
