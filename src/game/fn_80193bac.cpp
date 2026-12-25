// Vexx (GJXP51) - Span Area 1: fn_80193bac
// Address: 0x80193BAC - 0x80193BE4 (size 0x38)
// Symbol: SkidSetup__13CPlayerObjectFR6CActor (SkidSetup__13CPlayerObjectFR6CActor)

extern "C" {
extern const float lbl_802A7A3C;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void SkidSetup__13CPlayerObjectFR6CActor(void *self) {
    float value = lbl_802A7A3C;

    *(unsigned int *)((char *)self + 0xA70) = 1;
    SetStepping__13CPlayerObjectFiff(self, 1, value, value);
}
}
