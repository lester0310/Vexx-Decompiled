// Vexx (GJXP51) - Span Area 1: fn_801a043c
// Address: 0x801A043C - 0x801A046C (size 0x30)
// Symbol: fn_801A043C (fn_801A043C)



extern "C" {
void *__opP6CActor__Ct8safe_ptr1Z6CActor(const void *);

void *fn_801A043C(void *self, void *entry) {
    unsigned int index = *(unsigned int *)((char *)entry + 0x5BC);
    return __opP6CActor__Ct8safe_ptr1Z6CActor((char *)self + (index * 12 + 0x3D8));
}
}
