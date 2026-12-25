// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
int InterLevelPortal__7CPortalCFv(void* portal);

}

void CPlayerObject::HandleImpendingPortalCrossing(CPortal* portal) {
    CActor::HandleImpendingPortalCrossing(portal);
    if (InterLevelPortal__7CPortalCFv(portal) != 0) {
        m_id = 0;
    }
}
