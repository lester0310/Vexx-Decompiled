// Vexx (GJXP51) - Span Area 1: ClimbRightAdvance__13CPlayerObjectFR6CActorf
// Address: 0x80198970 - 0x801989E0 (size 0x70)
// Symbol: ClimbRightAdvance__13CPlayerObjectFR6CActorf (ClimbRightAdvance__13CPlayerObjectFR6CActorf)

#include "game/player.hpp"

void CPlayerObject::ClimbRightAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CPlayerClimb* climb = &self->m_climb;
    climb->SetClimbingMode();
    vector3 copy;
    vector3 delta = climb->ClimbGetNextHandDelta(static_cast<ePlayerCurrentlyMovingHand>(self->m_movingHand));
    copy = delta;
    self->CommonClimbAdvance(copy);
}
