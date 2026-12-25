// Vexx (GJXP51) - Span Area 1: fn_801935f4
// Address: 0x801935F4 - 0x80193624 (size 0x30)
// Symbol: LockoutAirControl__13CPlayerObjectFf (LockoutAirControl__13CPlayerObjectFf)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CCA0;
extern const float lbl_8027CCA4;

}

void CPlayerObject::LockoutAirControl(float value) {
    m_airControlLockoutTime = value;
    m_airControl = value == lbl_8027CCA0 ?
        lbl_8027CCA4 : lbl_8027CCA0;
    CLevel* linked = m_level;
    m_touchFrame =
        *(unsigned int *)((char *)linked + 0x188);
}
