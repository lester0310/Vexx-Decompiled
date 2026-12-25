// Vexx (GJXP51) - Span Area 1: fn_80193be4
// Address: 0x80193BE4 - 0x80193C14 (size 0x30)
// Symbol: SkidExit__13CPlayerObjectFR6CActor (SkidExit__13CPlayerObjectFR6CActor)

extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void SkidExit__13CPlayerObjectFR6CActor(void *self) {
    float value = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(self, 0, value, value);
}
}
