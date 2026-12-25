// Vexx (GJXP51) - Span Area 1: SmartBombExit__13CPlayerObjectFR6CActor
// Address: 0xfn_80196688
// Symbol: SmartBombExit__13CPlayerObjectFR6CActor

extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void* self, int flag, float a, float b);

void SmartBombExit__13CPlayerObjectFR6CActor(void* self) {
    SetStepping__13CPlayerObjectFiff(self, 0, fPLAYER_MAX_STEP_HEIGHT, fPLAYER_MAX_STEP_HEIGHT);
}
}
