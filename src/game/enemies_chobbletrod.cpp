// Vexx (GJXP51) - Hobbletrod: approach mode
// Range: 0x801D58DC - 0x801D59EC (272 bytes, 3 functions)
// Built with -mps-float. Owns .rodata 0x80284E64-0x80284E6C, so the constants must stay literals.
#include "game/enemies_brutes.hpp"

extern "C" {
// 0x801D58DC (72 bytes)
void sym_CHobbleTrod_EnterApproachMode(Brute* self) {
    SetTargets__10CGeneralAiFP6CActor(self, Player(self));
    self->word1416 = 0;
}

// 0x801D5924 (156 bytes)
void ExitStunFarMode__11CHobbleTrodFv(Brute* self) {
    ExitStunFarMode__9CCreatureFv(self);
    self->value1308 = self->attackTime.Pick();
    self->word1420 = 1;
}

// 0x801D59C0 (44 bytes)
void fn_801D59C0() {
    fn_801D5494(1, 0xFFFF);
}
}
