// Vexx (GJXP51) - Span Area 1: LoseGlidePowerupSetup__13CPlayerObjectFR6CActor
// Address: 0x80196080
// Symbol: LoseGlidePowerupSetup__13CPlayerObjectFR6CActor

extern "C" {
void ZeroPitchAndRoll__13CPlayerObjectFv(void* self);
void LoseCurrentPowerup__13CPlayerObjectFv(void* self);

void LoseGlidePowerupSetup__13CPlayerObjectFR6CActor(void* self) {
    ZeroPitchAndRoll__13CPlayerObjectFv(self);
    LoseCurrentPowerup__13CPlayerObjectFv(self);
}
}
