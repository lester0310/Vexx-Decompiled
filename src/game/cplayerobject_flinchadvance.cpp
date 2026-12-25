#include "game/player.hpp"

void CPlayerObject::FlinchAdvance() {
    if (unknown2124 == 0) {
        Fall(1);
    } else if (m_animationHasEnded != 0) {
        SetMode(1);
    }
}
