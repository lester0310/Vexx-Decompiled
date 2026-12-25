#include "game/player.hpp"

void CPlayerObject::FlinchAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->unknown2124 == 0) {
        self->Fall(1);
    } else if (self->m_animationHasEnded != 0) {
        self->SetMode(1);
    }
}
