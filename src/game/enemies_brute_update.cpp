// Vexx (GJXP51) - Brute: update
// Range: 0x801D603C - 0x801D6128 (236 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x8028501C-0x80285020, so the constants must stay literals.
#include "game/enemies_brutes.hpp"

extern "C" {
// 0x801D603C (236 bytes)
void Update__6CKrunkFf(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        if (Mode(self) != 3 && Mode(self) != 4 && Mode(self) != 5)
            self->bodyScale = 0.0f;
        if (self->ModeId() != 12) {
            MoveTowardsTarget__9CCreatureFf(self, time);
            self->V122(time);
        }
        Update__9CCreatureFf(self, time);
    }
}
}
