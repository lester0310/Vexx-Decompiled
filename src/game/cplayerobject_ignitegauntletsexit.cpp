#include "game/player.hpp"

extern "C" {
void Activate__17CVexxFireBallModeFi(void*, int);
}

void CPlayerObject::IgniteGauntletsExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    Activate__17CVexxFireBallModeFi(self->m_gauntlets, 1);
}
