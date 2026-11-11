// Vexx (GJXP51)
extern "C" {
extern void* _g_JinxedGame;
void fn_8011582C();

void fn_801AC368() {
    char* game = (char*)_g_JinxedGame;
    if (*(int*)(game + 0x164) != 0) {
        fn_8011582C();
    }
}
}
