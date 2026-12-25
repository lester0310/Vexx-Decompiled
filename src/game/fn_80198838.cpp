

#include "game/player.hpp"

extern "C" {
extern vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_LR;
}

void CPlayerObject::ClimbRightSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304 = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_LR;
    self->CommonClimbSetup();
    CPlayerClimb* sub = &self->m_climb;
    sub->m_handPositionSlot = sub->GetClimbHandPosSlotFromMode(static_cast<eMascotAIMode>(0x2D));
}
