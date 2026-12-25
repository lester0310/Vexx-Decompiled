// Vexx (GJXP51) - World creatures: start on a path
// Range: 0x801D763C - 0x801D774C (272 bytes, 6 functions)
// Built with -mps-float. Owns .rodata 0x80285298-0x8028529C, so the constants must stay literals.
#include "game/enemies_predators.hpp"

extern "C" {
// 0x801D763C (144 bytes)
int EnterModeAfterCollisionWithPlayer__8CPodlingFR6CActor(Creature* self, Creature* other) {
    if (self->ModeId() == 5 && other->InvulnerableTime() > 0.0f)
        return self->V76(13);
    return EnterModeAfterCollisionWithPlayer__9CCreatureFR6CActor(self, other);
}

// 0x801D76CC (8 bytes)
int BounceAndDamagePlayerOnCollision__8CPodlingCFv() {
    return 0;
}

// 0x801D76D4 (4 bytes)
void EnterStunRecoverMode__8CPodlingFv() {
}

// 0x801D76D8 (68 bytes)
void AdvanceStunRecoverMode__8CPodlingFf(Creature* self) {
    if (self->animationDone)
        self->V100();
}

// 0x801D771C (4 bytes)
void ExitStunRecoverMode__8CPodlingFv() {
}

// 0x801D7720 (44 bytes)
void fn_801D7720() {
    fn_801D7314(1, 65535);
}
}
