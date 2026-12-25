// Vexx (GJXP51) - Span Area 1: fn_8019384c
// Address: 0x8019384C - 0x8019387C (size 0x30)
// Symbol: SneakExit__13CPlayerObjectFR6CActor (SneakExit__13CPlayerObjectFR6CActor)



extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void SneakExit__13CPlayerObjectFR6CActor(void *self) {
    float value = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(self, 0, value, value);
}
}
