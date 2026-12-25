// Vexx (GJXP51) - Span Area 1: fn_801986d8
// Address: 0x801986D8 - 0x801986F0 (size 0x18)
// Symbol: MovedByLinkEvent__13CPlayerObjectFv (MovedByLinkEvent__13CPlayerObjectFv)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF68;
}

void CPlayerObject::MovedByLinkEvent() {
    m_trackingY = m_position.y + lbl_8027CF68;
}
