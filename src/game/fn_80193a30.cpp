// Vexx (GJXP51) - Span Area 1: fn_80193a30
// Address: 0x80193A30 - 0x80193A60 (size 0x30)
// Symbol: PushSetup__13CPlayerObjectFR6CActor (PushSetup__13CPlayerObjectFR6CActor)



extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void PushSetup__13CPlayerObjectFR6CActor(void *self) {
    float value = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(self, 1, value, value);
}
}
