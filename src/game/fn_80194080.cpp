// Vexx (GJXP51)
extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void*, int, float, float);
void ActivateAutoTargetSystem__13CPlayerObjectFv(void*);

void PunchAttackExit__13CPlayerObjectFR6CActor(void* self) {
    SetStepping__13CPlayerObjectFiff(self, 0, fPLAYER_MAX_STEP_HEIGHT, fPLAYER_MAX_STEP_HEIGHT);
    ActivateAutoTargetSystem__13CPlayerObjectFv(self);
}
}
