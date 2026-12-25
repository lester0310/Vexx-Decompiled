// Vexx (GJXP51) - Span Area 1: fn_801960f0
// Address: 0x801960F0
// Symbol: LoseSwimPowerupSetup__13CPlayerObjectFR6CActor

extern "C" {
void ZeroPitchAndRoll__13CPlayerObjectFv(void* self);
void LoseCurrentPowerup__13CPlayerObjectFv(void* self);

void LoseSwimPowerupSetup__13CPlayerObjectFR6CActor(void* self) {
    ZeroPitchAndRoll__13CPlayerObjectFv(self);
    LoseCurrentPowerup__13CPlayerObjectFv(self);
}
}
