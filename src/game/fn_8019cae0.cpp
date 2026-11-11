// Vexx (GJXP51) - Span Area 1: fn_8019cae0
// Address: 0x8019CAE0 - 0x8019CB10 (size 0x30)
// Symbol: fn_8019CAE0 (fn_8019CAE0)



extern "C" {
extern char lbl_802B5B48;
void __dt__6CActorFv(void *object, unsigned int flags);

void fn_8019CAE0(void *object, unsigned int flags) {
    *(void **)((char *)object + 0x260) = &lbl_802B5B48;
    __dt__6CActorFv(object, flags);
}
}
