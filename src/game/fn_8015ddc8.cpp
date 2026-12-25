// Vexx (GJXP51) - Span Area 1: fn_8015ddc8
// Address: 0x8015DDC8 - 0x8015DDF8 (size 0x30)
// Symbol: DefaultMemberData__14CLoadingScreenFv (DefaultMemberData__14CLoadingScreenFv)

extern "C" {
void DefaultMemberData__14CLoadingScreenFv(void *object) {
    char *bytes = (char *)object;
    int *p = (int *)(bytes + 0x2A0);
    for (int i = 8; i > 0; i--) {
        *p-- = 0;
    }

    *(int *)(bytes + 0x280) = 0;
    *(int *)(bytes + 0x2A4) = -8;
}
}
