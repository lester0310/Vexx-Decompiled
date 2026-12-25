// Vexx (GJXP51) - Span Area 1: SetSuggestedDeathMode__13CPlayerObjectF13eMascotAIMode
// Address: 0x80197860 - 0x8019787C (size 0x1C)
// Symbol: SetSuggestedDeathMode__13CPlayerObjectF13eMascotAIMode (SetSuggestedDeathMode__13CPlayerObjectF13eMascotAIMode)

#include "game/player.hpp"

void CPlayerObject::SetSuggestedDeathMode(eMascotAIMode value) {

    if (value != 0) {
        unknown2108 = value;
    } else {
        unknown2108 = 0x6C;
    }
}
