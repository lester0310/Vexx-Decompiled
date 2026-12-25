// Vexx (GJXP51) - Span Area 1: fn_801939d0
// Address: 0x801939D0 - 0x80193A00 (size 0x30)
// Symbol: StoneRunSetup__13CPlayerObjectFR6CActor (StoneRunSetup__13CPlayerObjectFR6CActor)



extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void StoneRunSetup__13CPlayerObjectFR6CActor(void *self) {
    float value = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(self, 1, value, value);
}
}
