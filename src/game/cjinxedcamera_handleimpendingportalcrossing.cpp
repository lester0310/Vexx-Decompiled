class CPortal;

extern "C" {
int InterLevelPortal__7CPortalCFv(CPortal*);
}

class CLevel {
public:
    void RemoveCamera(void* cam);
};

class CJinxedCamera {
public:
    char pad[0x58];
    CLevel* m_level;

    void HandleImpendingPortalCrossing(CPortal* portal);
};

void CJinxedCamera::HandleImpendingPortalCrossing(CPortal* portal) {
    if (InterLevelPortal__7CPortalCFv(portal) != 0) {
        m_level->RemoveCamera(this);
    }
}
