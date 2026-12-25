// Vexx (GJXP51)

#include "game/player.hpp"

int CPlayerObject::ShouldBeginGliding() {
    int res = 0;
    if (m_powerup == 1) {
        if (GroundClearanceToGlide() != 0) {
            res = 1;
        }
    }
    return res;
}
