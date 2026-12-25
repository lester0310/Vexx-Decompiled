// Vexx (GJXP51) - Span Area 1: fn_80198ee8
// Address: 0x80198EE8
// Symbol: ClimbLeapCatchExit__13CPlayerObjectFR6CActor

#include "game/player.hpp"

extern "C" {
extern vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;

}

void CPlayerObject::ClimbLeapCatchExit(CActor& actor) {
    CPlayerObject* object = static_cast<CPlayerObject*>(&actor);
    object->m_climb.m_isClimbing = 0;
    object->unknown14304 = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
}
