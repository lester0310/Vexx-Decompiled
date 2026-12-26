// Vexx (GJXP51)
extern "C" {
extern void* _g_JinxedGame;
void ToggleLockedState__14CBlendedCameraFv();

void fn_801AC368() {
    char* game = (char*)_g_JinxedGame;
    if (*(int*)(game + 0x164) != 0) {
        ToggleLockedState__14CBlendedCameraFv();
    }
}
}
