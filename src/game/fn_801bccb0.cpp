// Vexx (GJXP51) - Span Area 1: fn_801bccb0
// Address: 0x801BCCB0 - 0x801BCCE8 (size 0x38)
// Symbol: fn_801BCCB0 (fn_801BCCB0)



extern "C" {
typedef void (*Fn801BCCB0)(void *, int);

void fn_801BCCB0(void *self) {
    void *table = *(void **)((char *)self + 0x260);
    short offset = *(short *)((char *)table + 0x260);
    Fn801BCCB0 function = *(Fn801BCCB0 *)((char *)table + 0x264);
    function((char *)self + offset, 2);
}
}
