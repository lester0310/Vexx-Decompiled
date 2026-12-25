// Vexx (GJXP51)
extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void*, int, float, float);

void Punch3AltChargeHoldSetup__13CPlayerObjectFR6CActor(char* self) {
    SetStepping__13CPlayerObjectFiff(self, 1, fPLAYER_MAX_STEP_HEIGHT, fPLAYER_MAX_STEP_HEIGHT);
    *(int*)(self + 0x574) = 0;
}
}
