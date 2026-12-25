// Vexx (GJXP51) - Span Area 1: fn_80196ce0
// Address: 0x80196CE0 - 0x80196D00 (size 0x20)
// Symbol: FrictionUnderfoot__13CPlayerObjectCFv (FrictionUnderfoot__13CPlayerObjectCFv)

extern "C" {
extern const float lbl_8027CE84;
float FrictionUnderfoot__13CPlayerObjectCFv(void *object) {
    char *bytes = (char *)object;
    if (*(int *)(bytes + 0x8C4) == 0) {
        return lbl_8027CE84;
    }
    return *(float *)(bytes + 0x930);
}
}
