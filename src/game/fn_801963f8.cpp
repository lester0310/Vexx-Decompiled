// Vexx (GJXP51) - Span Area 1: fn_801963f8
// Address: 0xfn_801963F8
// Symbol: WallSneakMoveSetup__13CPlayerObjectFR6CActor

extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void* self, int flag, float a, float b);

void WallSneakMoveSetup__13CPlayerObjectFR6CActor(void* self) {
    SetStepping__13CPlayerObjectFiff(self, 1, fPLAYER_MAX_STEP_HEIGHT, fPLAYER_MAX_STEP_HEIGHT);
}
}
