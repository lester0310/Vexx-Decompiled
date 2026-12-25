// Vexx (GJXP51)
extern "C" {
extern void* __vt__19CTextMessageHandler;
void fn_801A0D74(void* self);
void __dt__6CActorFv(void* self, int flags);

void __dt__19CTextMessageHandlerFv(char* self, int flags) {
    *(void**)(self + 0x260) = &__vt__19CTextMessageHandler;
    fn_801A0D74(self);
    __dt__6CActorFv(self, flags);
}
}
