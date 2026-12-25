// Vexx (GJXP51) - Span Area 1: fn_8019b91c
// Address: 0x8019B91C - 0x8019B950 (size 0x34)
// Symbol: __dt__Q213CStateMachine6CStateFv (__dt__Q213CStateMachine6CStateFv)



extern "C" {
extern char __vt__Q213CStateMachine6CState;
void __builtin_delete(void *object);

void __dt__Q213CStateMachine6CStateFv(void *object, unsigned int flags) {
    *(void **)object = &__vt__Q213CStateMachine6CState;
    if ((flags & 1) != 0)
        __builtin_delete(object);
}
}
