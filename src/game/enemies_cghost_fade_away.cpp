// Vexx (GJXP51) - Ghost: starts to fade away
// Range: 0x801E1B98 - 0x801E1C94 (252 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x802864FC-0x80286500, so the constants must stay literals.
#include "game/creature_species.hpp"

extern "C" {
extern const void* lbl_802A7E10;
extern const void* lbl_802A7E14;
}

// 0x801E1B98 (252 bytes)
void CGhost::EnterFadeAwayMode() {
    if (m_wasHit) {
        m_wasHit = 0;
        HandleCause(6, this, lbl_802A7E14);
    } else {
        HandleCause(6, this, lbl_802A7E10);
    }
    SetTargets(Plus(Position(), Times(ForwardInWorld(), 25.0f)));
}
