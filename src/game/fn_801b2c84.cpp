// Vexx (GJXP51) - Span Area 1: fn_801b2c84
// Address: 0x801B2C84 - 0x801B2CF4 (size 0x70)
// Symbol: fn_801B2C84 (fn_801B2C84)



extern "C" {
int fn_801B2C84(void* self) {
    int* p = *(int**)((char*)self + 0x144);
    bool no_p = (p == 0);
    if ((!no_p ? *p : 0) == 0x1F ||
        (!no_p ? *p : 0) == 0x1A ||
        (!no_p ? *p : 0) == 0x1B ||
        (!no_p ? *p : 0) == 0x1C) {
        return 1;
    }
    return 0;
}
}
