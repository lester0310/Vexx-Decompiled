// Vexx (GJXP51) - Enemy that follows its target: choice of the mode, update
// Range: 0x801D6DAC - 0x801D6F94 (488 bytes, 6 functions)
// Built with -mps-float. Owns .rodata 0x80285154-0x8028515C, so the constants must stay literals.
#include "game/enemies_brutes.hpp"

extern "C" {
// 0x801D6DAC (44 bytes)
void fn_801D6DAC() {
    fn_801D68E8(1, 0xFFFF);
}

// 0x801D6DD8 (256 bytes)
void fn_801D6DD8(Creature* self) {
    Creature* target = static_cast<Creature*>(TargetActor(self->target1312));
    self->bodyScale = 1.0f;
    if (!target || !IsAttackable(target)) {
        self->V100();
    } else if (self->animationDone) {
        self->V76(0);
        if (target->InvulnerableTime() > 0.0f)
            self->V108();
        else
            self->V102();
    }
}

// 0x801D6ED8 (12 bytes)
const char* fn_801D6ED8() {
    return lbl_80285124;
}

// 0x801D6EE4 (12 bytes)
const char* fn_801D6EE4() {
    return lbl_8028511C;
}

// 0x801D6EF0 (48 bytes)
void fn_801D6EF0(CreatureTable* self) {
    self->table = lbl_802C7810;
    __dt__9CCreatureFv(self);
}

// 0x801D6F20 (116 bytes)
void fn_801D6F20(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        MoveTowardsTarget__9CCreatureFf(self, time);
        self->V122(time);
        Update__9CCreatureFf(self, time);
    }
}
}
