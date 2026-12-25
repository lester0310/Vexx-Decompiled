// Vexx (GJXP51) - Span Area 1: fn_80198c60
// Address: 0x80198C60 - 0x80198CCC (size 0x6C)
// Symbol: LedgeHangSetup__13CPlayerObjectFR6CActor (LedgeHangSetup__13CPlayerObjectFR6CActor)

#include "game/player.hpp"

extern vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_SHIMMY;

extern "C" {
void fn_800D1EE8(void* self, unsigned int flags);

}

void CPlayerObject::LedgeHangSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304 = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_SHIMMY;
    fn_800D1EE8(self, self->m_settings & ~0x1CU);
    self->m_climb.m_isClimbing = 1;
    self->PlayAnyModeAnimationFrom(0x32);
}
