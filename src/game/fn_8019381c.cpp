// Vexx (GJXP51) - Span Area 1: fn_8019381c
// Address: 0x8019381C - 0x8019384C (size 0x30)
// Symbol: SneakSetup__13CPlayerObjectFR6CActor (SneakSetup__13CPlayerObjectFR6CActor)



extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void SneakSetup__13CPlayerObjectFR6CActor(void *self) {
    float value = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(self, 1, value, value);
}
}
