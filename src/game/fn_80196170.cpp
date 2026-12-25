// Vexx (GJXP51) - Span Area 1: LoseStonePowerupSetup__13CPlayerObjectFR6CActor
// Address: 0x80196170
// Symbol: LoseStonePowerupSetup__13CPlayerObjectFR6CActor

extern "C" {
void ZeroPitchAndRoll__13CPlayerObjectFv(void* self);
void LoseCurrentPowerup__13CPlayerObjectFv(void* self);

void LoseStonePowerupSetup__13CPlayerObjectFR6CActor(void* self) {
    ZeroPitchAndRoll__13CPlayerObjectFv(self);
    LoseCurrentPowerup__13CPlayerObjectFv(self);
}
}
