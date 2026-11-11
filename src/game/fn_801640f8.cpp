// Vexx (GJXP51) - Span Area 1: fn_801640f8
// Address: 0x801640F8
// Symbol: fn_801640F8

extern "C" {
extern void* lbl_802AC338;
void __dt__6CActorFv(void* self);

void fn_801640F8(char* self) {
    *(void**)(self + 0x260) = &lbl_802AC338;
    __dt__6CActorFv(self);
}
}
