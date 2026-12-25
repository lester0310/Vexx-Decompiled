// Vexx (GJXP51) - Ghost: starts to fade away
// Range: 0x801E1B98 - 0x801E1C94 (252 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x802864FC-0x80286500, so the constants must stay literals.
#include "game/enemies_ghost_guard.hpp"

extern "C" {
// 0x801E1B98 (252 bytes)
void sym_CGhost_EnterFadeAwayMode(Ghost* self) {
    if (self->stunned) {
        self->stunned = 0;
        self->V13(6, self, lbl_802A7E14);
    } else {
        self->V13(6, self, lbl_802A7E10);
    }
    SetTargets__10CGeneralAiFRC7vector3(self, self->Position() + ForwardInWorld__6CActorCFv(self) * 25.0f);
}
}
