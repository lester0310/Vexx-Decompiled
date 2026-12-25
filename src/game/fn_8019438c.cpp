// Vexx (GJXP51) - Span Area 1: fn_8019438c
// Address: 0xfn_8019438C
// Symbol: Punch3AltChargeHoldExit__13CPlayerObjectFR6CActor

extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void* self, int flag, float a, float b);

void Punch3AltChargeHoldExit__13CPlayerObjectFR6CActor(void* self) {
    SetStepping__13CPlayerObjectFiff(self, 0, fPLAYER_MAX_STEP_HEIGHT, fPLAYER_MAX_STEP_HEIGHT);
}
}
