// Vexx (GJXP51) - Span Area 1: fn_801a3278
// Address: 0x801A3278 - 0x801A3284 (size 0xC)
// Symbol: SetPosition__16CVexxTextMessageFff (SetPosition__16CVexxTextMessageFff)



extern "C" {
void SetPosition__16CVexxTextMessageFff(void *object, float first, float second) {
    float *values = (float *)object;
    values[0x274 / 4] = first;
    values[0x278 / 4] = second;
}
}
