// Vexx (GJXP51) - Span Area 1: fn_80193a00
// Address: 0x80193A00 - 0x80193A30 (size 0x30)
// Symbol: StoneRunExit__13CPlayerObjectFR6CActor (StoneRunExit__13CPlayerObjectFR6CActor)



extern "C" {
extern const float lbl_802A7A3C;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void StoneRunExit__13CPlayerObjectFR6CActor(void *self) {
    float value = lbl_802A7A3C;
    SetStepping__13CPlayerObjectFiff(self, 0, value, value);
}
}
