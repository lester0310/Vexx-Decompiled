// Vexx (GJXP51) - Span Area 1: fn_8019ecf0
// Address: 0x8019ECF0 - 0x8019ED04 (size 0x14)
// Symbol: fn_8019ECF0 (fn_8019ECF0)



extern "C" {
void *fn_8019ECF0(void *object, void *entry) {
    unsigned int index = *(unsigned int *)((char *)entry + 0x5BC);
    void **values = (void **)((char *)object + 0x2B4);
    return values[index];
}
}
