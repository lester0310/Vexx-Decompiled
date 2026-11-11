// Vexx (GJXP51) - Span Area 1: fn_801a0484
// Address: 0x801A0484 - 0x801A049C (size 0x18)
// Symbol: fn_801A0484 (fn_801A0484)



extern "C" {
void fn_801A0484(void *object, void *entry, unsigned int value) {
    void *indexed_entry = *(void **)((char *)entry + 0x268);
    unsigned int index = *(unsigned int *)((char *)indexed_entry + 0x5BC);
    unsigned int *values = (unsigned int *)((char *)object + 0x378);
    values[index] = value;
}
}
