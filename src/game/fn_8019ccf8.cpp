// Vexx (GJXP51) - Span Area 1: fn_8019ccf8
// Address: 0x8019CCF8 - 0x8019CD28 (size 0x30)
// Symbol: fn_8019CCF8 (fn_8019CCF8)



extern "C" {
extern char lbl_802B5830;
void __dt__6CActorFv(void *object, unsigned int flags);

void fn_8019CCF8(void *object, unsigned int flags) {
    *(void **)((char *)object + 0x260) = &lbl_802B5830;
    __dt__6CActorFv(object, flags);
}
}
