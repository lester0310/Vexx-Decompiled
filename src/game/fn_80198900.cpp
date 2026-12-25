// Vexx (GJXP51) - Span Area 1: ClimbAdvance__13CPlayerObjectFR6CActorf
// Address: 0x80198900 - 0x80198970 (size 0x70)
// Symbol: ClimbAdvance__13CPlayerObjectFR6CActorf (ClimbAdvance__13CPlayerObjectFR6CActorf)

#include "game/player.hpp"

void CPlayerObject::ClimbAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CPlayerClimb* climb = &self->m_climb;
    climb->SetClimbingMode();
    vector3 copy;
    vector3 delta = climb->ClimbGetNextHandDelta(static_cast<ePlayerCurrentlyMovingHand>(self->m_movingHand));
    copy = delta;
    self->CommonClimbAdvance(copy);
}
