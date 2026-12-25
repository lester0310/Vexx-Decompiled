// Vexx (GJXP51) - Span Area 1: UpdateTimeSinceLastLanding__13CPlayerObjectFf
// Address: 0x80197770 - 0x80197780 (size 0x10)
// Symbol: UpdateTimeSinceLastLanding__13CPlayerObjectFf (UpdateTimeSinceLastLanding__13CPlayerObjectFf)

#include "game/player.hpp"

void CPlayerObject::UpdateTimeSinceLastLanding(float delta) {
    float* accumulated = &m_timeSinceLanding;

    *accumulated = *accumulated + delta;
}
