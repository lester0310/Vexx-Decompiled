// Vexx (GJXP51) - Span Area 1: fn_8019ed04
// Address: 0x8019ED04 - 0x8019ED20 (size 0x1C)
// Symbol: fn_8019ED04 (fn_8019ED04)



extern "C" {
void fn_8019ED04(void *object, void *entry, unsigned int amount) {
    unsigned int index = *(unsigned int *)((char *)entry + 0x5BC);
    unsigned int *values = (unsigned int *)((char *)object + 0x2B4);
    values[index] += amount;
}
}
