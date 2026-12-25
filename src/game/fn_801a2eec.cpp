// Vexx (GJXP51) - Span Area 1: fn_801a2eec
// Address: 0x801A2EEC - 0x801A2EF8 (size 0xC)
// Symbol: SetPosition__19CTextMessageHandlerFff (SetPosition__19CTextMessageHandlerFff)



extern "C" {
void SetPosition__19CTextMessageHandlerFff(void *object, float first, float second) {
    float *values = (float *)object;
    values[0x274 / 4] = first;
    values[0x278 / 4] = second;
}
}
