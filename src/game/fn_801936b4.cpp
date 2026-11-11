// Vexx (GJXP51) - Span Area 1: fn_801936b4
// Address: 0x801936B4 - 0x801936F4 (size 0x40)
// Symbol: fn_801936B4 (fn_801936B4)



extern "C" {
void fn_80251D20(void *subobject);
void fn_80251CE8(void *subobject);

void fn_801936B4(void *self, void *parent) {
    fn_80251D20((char *)self + 0x530);
    fn_80251CE8((char *)self + 0xA4C);
    *(void **)((char *)self + 0x288) = parent;
}
}
