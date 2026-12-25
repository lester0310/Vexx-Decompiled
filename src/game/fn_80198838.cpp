

#include "game/player.hpp"

extern "C" {
extern vector3 lbl_8031E428;
}

void CPlayerObject::ClimbRightSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304 = lbl_8031E428;
    self->CommonClimbSetup();
    CPlayerClimb* sub = &self->m_climb;
    sub->m_handPositionSlot = sub->GetClimbHandPosSlotFromMode(static_cast<eMascotAIMode>(0x2D));
}
