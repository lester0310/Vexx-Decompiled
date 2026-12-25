// Vexx (GJXP51) - Base creature: time until the next attack
// Range: 0x801C3378 - 0x801C3410 (152 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x802830FC-0x80283104, so the constants must stay literals.
#include "game/enemies_snuffle.hpp"

extern "C" {
// 0x801C3378 (152 bytes)
void ExitRecoverMode__14CBoulderDasherFv(BaseCreature* self) {
    self->value1308 = self->times.attack.Pick();
    self->byte943 = 1;
}
}
