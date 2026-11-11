// Vexx (GJXP51)
extern "C" {
extern void* _g_JinxedGame;
int fn_801555B4(void*);
void fn_800C812C(void*);

void fn_801A2DF0(char* self) {
    if (*(int*)(self + 0x2a0) != 0) {
        if (fn_801555B4(_g_JinxedGame) == 0) {
            fn_800C812C(self);
        }
    }
}
}
