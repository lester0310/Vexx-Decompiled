// Vexx (GJXP51) - Span Area 1: fn_80193a60
// Address: 0x80193A60 - 0x80193AA4 (size 0x44)
// Symbol: PushExit__13CPlayerObjectFR6CActor (PushExit__13CPlayerObjectFR6CActor)



extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void *self, int enabled, float first, float second);

void PushExit__13CPlayerObjectFR6CActor(void *self) {
    float value = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(self, 0, value, value);
    *(unsigned int *)((char *)self + 0xAC0) = 0;
}
}
