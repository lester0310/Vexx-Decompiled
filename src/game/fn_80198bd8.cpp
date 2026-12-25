// Vexx (GJXP51) - Span Area 1: fn_80198bd8
// Address: 0x80198BD8 - 0x80198C60 (size 0x88)
// Symbol: LedgeShimmyRightSetup__13CPlayerObjectFR6CActor (LedgeShimmyRightSetup__13CPlayerObjectFR6CActor)

#include "game/player.hpp"

extern "C" {
extern vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_SHIMMY;
void x_memset__FPvii(void*, int, int);
void fn_800D1EE8(void*, unsigned int);

}

void CPlayerObject::LedgeShimmyRightSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304 = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_SHIMMY;
    CPlayerClimb* sub = &self->m_climb;
    sub->m_handPositionSlot = sub->GetClimbHandPosSlotFromMode(static_cast<eMascotAIMode>(0x2D));
    x_memset__FPvii(self->unknown2472, 0, 0xC);
    unsigned int flags = self->m_settings;
    fn_800D1EE8(self, flags & ~0x1C);
    sub->m_isClimbing = 1;
}
