// Vexx (GJXP51) - Span Area 1: fn_801a046c
// Address: 0x801A046C - 0x801A0484 (size 0x18)
// Symbol: fn_801A046C (fn_801A046C)



extern "C" {
unsigned int fn_801A046C(void *object, void *entry) {
    void *indexed_entry = *(void **)((char *)entry + 0x268);
    unsigned int index = *(unsigned int *)((char *)indexed_entry + 0x5BC);
    unsigned int *values = (unsigned int *)((char *)object + 0x378);
    return values[index];
}
}
