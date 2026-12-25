// Vexx (GJXP51) - Span Area 1: GetSwimPowerupExit__13CPlayerObjectFR6CActor
// Address: 0x80196014
// Symbol: GetSwimPowerupExit__13CPlayerObjectFR6CActor

extern "C" {
void GivePowerup__13CPlayerObjectFQ213CPlayerObject17PlayerPowerupType(void* self, int arg);

void GetSwimPowerupExit__13CPlayerObjectFR6CActor(char* self) {
    *(int*)(self + 0x8AC) = 3;
    GivePowerup__13CPlayerObjectFQ213CPlayerObject17PlayerPowerupType(self, 3);
}
}
