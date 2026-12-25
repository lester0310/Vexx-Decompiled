// Vexx (GJXP51) - Span Area 1: fn_80198edc
// Address: 0x80198EDC - 0x80198EE8 (size 0xC)
// Symbol: ClimbLeapFallExit__13CPlayerObjectFR6CActor (ClimbLeapFallExit__13CPlayerObjectFR6CActor)

#include "game/player.hpp"

void CPlayerObject::ClimbLeapFallExit(CActor& actor) {
    CPlayerObject* object = static_cast<CPlayerObject*>(&actor);
    object->m_climb.m_isClimbing = 0;
}
