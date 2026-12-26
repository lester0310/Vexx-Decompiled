class CPortal;

extern "C" {
int InterLevelPortal__7CPortalCFv(CPortal*);
}

#include "game/camera.hpp"

void CJinxedCamera::HandleImpendingPortalCrossing(CPortal* portal) {
    if (InterLevelPortal__7CPortalCFv(portal) != 0) {
        m_level->RemoveCamera(this);
    }
}
