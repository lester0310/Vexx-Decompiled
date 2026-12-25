// Vexx (GJXP51)
extern "C" {
extern const float lbl_802A7A3C;
void SetStepping__13CPlayerObjectFiff(void*, int, float, float);
void ActivateAutoTargetSystem__13CPlayerObjectFv(void*);

void PunchAttackExit__13CPlayerObjectFR6CActor(void* self) {
    SetStepping__13CPlayerObjectFiff(self, 0, lbl_802A7A3C, lbl_802A7A3C);
    ActivateAutoTargetSystem__13CPlayerObjectFv(self);
}
}
