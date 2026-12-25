// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
extern vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;

}

void CPlayerObject::ClimbIdleExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304 = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
    CPlayerObject::ClimbExit(*self);
}
