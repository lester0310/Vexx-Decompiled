// Vexx (GJXP51)
extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(void*, int);
void SetStepping__13CPlayerObjectFiff(void*, int, float, float);

void FuryEndSetup__13CPlayerObjectFR6CActor(void* self) {
    StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(self, 3);
    SetStepping__13CPlayerObjectFiff(self, 1, fPLAYER_MAX_STEP_HEIGHT, fPLAYER_MAX_STEP_HEIGHT);
}
}
