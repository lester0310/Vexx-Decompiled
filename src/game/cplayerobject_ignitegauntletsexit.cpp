#include "game/player.hpp"

extern "C" {
void Activate__17CVexxFireBallModeFi(void*, int);
}

void CPlayerObject::IgniteGauntletsExit() {
    Activate__17CVexxFireBallModeFi(m_gauntlets, 1);
}
