// Vexx (GJXP51) - Span Area 1: fn_8019e950
// Address: 0x8019E950 - 0x8019E974 (size 0x24)
// Symbol: fn_8019E950 (fn_8019E950)



extern "C" {
extern const float lbl_8027D918;
int fn_8019E950(void *object, void *entry) {
    char *bytes = (char *)object;
    float threshold = *(float *)(bytes + 0x2D4) - lbl_8027D918;
    return *(float *)((char *)entry + 0x4C) < threshold;
}
}
