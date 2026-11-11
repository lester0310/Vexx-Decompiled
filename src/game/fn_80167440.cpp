// Vexx (GJXP51) - Span Area 1: fn_80167440
// Address: 0x80167440 - 0x80167468 (size 0x28)
// Symbol: fn_80167440 (fn_80167440)



extern "C" {
void __builtin_delete(void *pointer);

void fn_80167440(void *self, unsigned int flags) {
    if ((flags & 1) != 0) {
        __builtin_delete(self);
    }
}
}
