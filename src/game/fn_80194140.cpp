// Vexx (GJXP51)
extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
void SetStepping__13CPlayerObjectFiff(void*, int, float, float);
void link__t8safe_ptr1Z6CActorP6CActor(void*, void*);

void FuryAttackExit__13CPlayerObjectFR6CActor(char* self) {
    SetStepping__13CPlayerObjectFiff(self, 0, fPLAYER_MAX_STEP_HEIGHT, fPLAYER_MAX_STEP_HEIGHT);
    if (*(int*)(self + 0x584) == 0) {
        link__t8safe_ptr1Z6CActorP6CActor(self + 0x578, 0);
    }
}
}
