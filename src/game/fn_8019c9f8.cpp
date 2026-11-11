// Vexx (GJXP51) - Span Area 1: fn_8019c9f8
// Address: 0x8019C9F8 - 0x8019CA1C (size 0x24)
// Symbol: fn_8019C9F8 (fn_8019C9F8)



extern "C" {
extern const float lbl_8027D6A0;
int fn_8019C9F8(void *object, void *entry) {
    char *bytes = (char *)object;
    float threshold = *(float *)(bytes + 0x380) - lbl_8027D6A0;
    return *(float *)((char *)entry + 0x4C) < threshold;
}
}
