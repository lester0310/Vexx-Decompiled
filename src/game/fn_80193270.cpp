// Vexx (GJXP51) - Span Area 1: Begin__13CPlayerObjectFv
// Address: 0x80193270 - 0x801932A4 (size 0x34)
// Symbol: Begin__13CPlayerObjectFv (Begin__13CPlayerObjectFv)

#include "game/player.hpp"

void CPlayerObject::Begin() {
    CActor::Begin();
    SnapToNearbyGround();
}
