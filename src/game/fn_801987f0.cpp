// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
extern vector3 lbl_8031E410;

}

void CPlayerObject::ClimbIdleExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->unknown14304 = lbl_8031E410;
    CPlayerObject::ClimbExit(*self);
}
