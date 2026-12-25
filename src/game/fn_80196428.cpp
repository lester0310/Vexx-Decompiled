// Vexx (GJXP51) - Span Area 1: WallSneakMoveExit__13CPlayerObjectFR6CActor
// Address: 0xfn_80196428
// Symbol: WallSneakMoveExit__13CPlayerObjectFR6CActor

extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void* self, int flag, float a, float b);

void WallSneakMoveExit__13CPlayerObjectFR6CActor(void* self) {
    SetStepping__13CPlayerObjectFiff(self, 0, fPLAYER_MAX_STEP_HEIGHT, fPLAYER_MAX_STEP_HEIGHT);
}
}
