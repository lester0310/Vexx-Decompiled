// Vexx (GJXP51) - Span Area 1: fn_801986d8
// Address: 0x801986D8 - 0x801986F0 (size 0x18)
// Symbol: MovedByLinkEvent__13CPlayerObjectFv (MovedByLinkEvent__13CPlayerObjectFv)



extern "C" {
extern const float lbl_8027CF68;
void MovedByLinkEvent__13CPlayerObjectFv(void *object) {
    char *bytes = (char *)object;
    *(float *)(bytes + 0x884) = *(float *)(bytes + 0x4C) + lbl_8027CF68;
}
}
