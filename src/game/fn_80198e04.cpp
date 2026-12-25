// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
extern vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
extern const float lbl_8027CF80;

}

void CPlayerObject::ClimbDownExit(CActor& actor) {
    CPlayerObject* object = static_cast<CPlayerObject*>(&actor);
    object->m_climb.m_isClimbing = 0;
    object->unknown14304 = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
    object->m_cliffGrabDelay = lbl_8027CF80;
}
