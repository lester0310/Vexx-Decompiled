// Vexx (GJXP51) - Span Area 1: fn_80193b74
// Address: 0x80193B74 - 0x80193BAC (size 0x38)
// Symbol: CrouchedIdleExit__13CPlayerObjectFR6CActor (CrouchedIdleExit__13CPlayerObjectFR6CActor)

extern "C" {
extern const float lbl_802A7A3C;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void CrouchedIdleExit__13CPlayerObjectFR6CActor(void *self) {
    float value = lbl_802A7A3C;

    *(unsigned int *)((char *)self + 0xB0C) = 0;
    SetStepping__13CPlayerObjectFiff(self, 0, value, value);
}
}
