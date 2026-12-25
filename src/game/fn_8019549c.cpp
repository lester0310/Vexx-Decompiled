// Vexx (GJXP51) - Span Area 1: fn_8019549c
// Address: 0x8019549C - 0x8019550C (size 0x70)
// Symbol: FallCarryingActorAdvance__13CPlayerObjectFR6CActorf (FallCarryingActorAdvance__13CPlayerObjectFR6CActorf)

#include "game/player.hpp"

void CPlayerObject::FallCarryingActorAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_carried == 0) {
        self->m_privateSettings &= ~0x01000000U;
        self->SetMode(0x1E);
    } else {
        CPlayerObject::FallAdvance(*self, time);
        self->SetCarriedActorPositionRotation();
    }
}
