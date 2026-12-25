// Vexx (GJXP51)
extern "C" {
extern void* _g_JinxedGame;
int fn_801555B4(void*);
void Render__6CActorFv(void*);

void Render__19CTextMessageHandlerFv(char* self) {
    if (*(int*)(self + 0x2a0) != 0) {
        if (fn_801555B4(_g_JinxedGame) == 0) {
            Render__6CActorFv(self);
        }
    }
}
}
