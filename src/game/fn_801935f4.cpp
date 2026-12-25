// Vexx (GJXP51) - Span Area 1: fn_801935f4
// Address: 0x801935F4 - 0x80193624 (size 0x30)
// Symbol: LockoutAirControl__13CPlayerObjectFf (LockoutAirControl__13CPlayerObjectFf)



extern "C" {
extern const float lbl_8027CCA0;
extern const float lbl_8027CCA4;

void LockoutAirControl__13CPlayerObjectFf(void *object, float value) {
    char *bytes = (char *)object;
    *(float *)(bytes + 0xB00) = value;
    *(float *)(bytes + 0xAFC) = value == lbl_8027CCA0 ?
        lbl_8027CCA4 : lbl_8027CCA0;
    void *linked = *(void **)(bytes + 0x58);
    *(unsigned int *)(bytes + 0xB04) =
        *(unsigned int *)((char *)linked + 0x188);
}
}
