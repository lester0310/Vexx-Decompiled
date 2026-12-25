// Vexx (GJXP51) - Span Area 1: fn_801938ac
// Address: 0x801938AC - 0x801938DC (size 0x30)
// Symbol: WalkExit__13CPlayerObjectFR6CActor (WalkExit__13CPlayerObjectFR6CActor)



extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void WalkExit__13CPlayerObjectFR6CActor(void *self) {
    float value = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(self, 0, value, value);
}
}
