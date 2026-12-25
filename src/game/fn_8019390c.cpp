// Vexx (GJXP51) - Span Area 1: fn_8019390c
// Address: 0x8019390C - 0x8019393C (size 0x30)
// Symbol: JogExit__13CPlayerObjectFR6CActor (JogExit__13CPlayerObjectFR6CActor)



extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void JogExit__13CPlayerObjectFR6CActor(void *self) {
    float value = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(self, 0, value, value);
}
}
