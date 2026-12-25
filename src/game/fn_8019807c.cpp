// Vexx (GJXP51)
extern "C" {
void HandleImpendingPortalCrossing__6CActorFP7CPortal(void* self, void* portal);
int InterLevelPortal__7CPortalCFv(void* portal);

void HandleImpendingPortalCrossing__13CPlayerObjectFP7CPortal(char* self, void* portal) {
    HandleImpendingPortalCrossing__6CActorFP7CPortal(self, portal);
    if (InterLevelPortal__7CPortalCFv(portal) != 0) {
        *(int*)(self + 0x1D4) = 0;
    }
}
}
