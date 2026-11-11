// Vexx (GJXP51) - Span Area 1: fn_801a3278
// Address: 0x801A3278 - 0x801A3284 (size 0xC)
// Symbol: fn_801A3278 (fn_801A3278)



extern "C" {
void fn_801A3278(void *object, float first, float second) {
    float *values = (float *)object;
    values[0x274 / 4] = first;
    values[0x278 / 4] = second;
}
}
