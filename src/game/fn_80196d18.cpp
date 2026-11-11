// Vexx (GJXP51) - Span Area 1: fn_80196d18
// Address: 0x80196D18 - 0x80196D34 (size 0x1C)
// Symbol: fn_80196D18 (fn_80196D18)



extern "C" {
extern const float lbl_8027CE98;
float fn_80196D18(void *, void *entry) {
    char *bytes = (char *)entry;
    return *(float *)(bytes + 0x4C) -
        *(float *)(bytes + 0x98) * lbl_8027CE98;
}
}
