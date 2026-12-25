// Vexx (GJXP51) - Span Area 1: fn_801989e0
// Address: 0x801989E0 - 0x80198A50 (size 0x70)
// Symbol: ClimbLeftAdvance__13CPlayerObjectFR6CActorf (ClimbLeftAdvance__13CPlayerObjectFR6CActorf)

#include "game/player.hpp"

void CPlayerObject::ClimbLeftAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CPlayerClimb* climb = &self->m_climb;
    climb->SetClimbingMode();
    vector3 copy;
    vector3 delta = climb->ClimbGetNextHandDelta(static_cast<ePlayerCurrentlyMovingHand>(self->m_movingHand));
    copy = delta;
    self->CommonClimbAdvance(copy);
}
