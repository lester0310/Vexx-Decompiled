// Vexx (GJXP51)

#include "game/player.hpp"

void CPlayerObject::PutHeartInGateSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CActorMode* target = self->m_mode.Get();
    int valid = 1;
    if (target == 0) {
        valid = 0;
    }
    if (valid) {
        target->m_isLocked = 1;
    }
}
