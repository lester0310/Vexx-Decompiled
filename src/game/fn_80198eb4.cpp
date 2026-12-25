// Vexx (GJXP51) - Span Area 1: fn_80198eb4
// Address: 0x80198EB4 - 0x80198EDC (size 0x28)
// Symbol: ClimbLeapAnticipateExit__13CPlayerObjectFR6CActor (ClimbLeapAnticipateExit__13CPlayerObjectFR6CActor)

#include "game/player.hpp"

extern "C" {
extern vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
}

void CPlayerObject::ClimbLeapAnticipateExit(CActor& actor) {
    CPlayerObject* object = static_cast<CPlayerObject*>(&actor);
    object->unknown14304 = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
}
