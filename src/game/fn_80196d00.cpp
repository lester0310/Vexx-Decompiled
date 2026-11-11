// Vexx (GJXP51) - Span Area 1: fn_80196d00
// Address: 0x80196D00 - 0x80196D18 (size 0x18)
// Symbol: fn_80196D00 (fn_80196D00)



extern "C" {
extern const float lbl_8027CE94;
float fn_80196D00(void *, void *entry) {
    char *bytes = (char *)entry;
    return *(float *)(bytes + 0x4C) +
        *(float *)(bytes + 0x98) * lbl_8027CE94;
}
}
