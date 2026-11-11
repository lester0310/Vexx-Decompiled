// Vexx (GJXP51)
extern "C" {
void fn_800D25A0(void* self, void* portal);
int InterLevelPortal__7CPortalCFv(void* portal);

void fn_8019807C(char* self, void* portal) {
    fn_800D25A0(self, portal);
    if (InterLevelPortal__7CPortalCFv(portal) != 0) {
        *(int*)(self + 0x1D4) = 0;
    }
}
}
