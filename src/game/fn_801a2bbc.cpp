// Vexx (GJXP51)
extern "C" {
extern void* lbl_802B7CF0;
void fn_801A0D74(void* self);
void __dt__6CActorFv(void* self, int flags);

void fn_801A2BBC(char* self, int flags) {
    *(void**)(self + 0x260) = &lbl_802B7CF0;
    fn_801A0D74(self);
    __dt__6CActorFv(self, flags);
}
}
