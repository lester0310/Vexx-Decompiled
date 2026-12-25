extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
extern const float lbl_8027CDBC;
extern float lbl_8027CDC0;

void SetStepping__13CPlayerObjectFiff(void* actor, int a, float f1, float f2);
void PlayAnyModeAnimationFrom__6CActorFi(void* actor, int arg);
void SetTwitchAnimTimer__13CPlayerObjectFv(void* actor);
void ZeroPitchAndRoll__13CPlayerObjectFv(void* actor);

void SoftLandingSetup__13CPlayerObjectFR6CActor(char* self) {
    float rate = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(self, 1, rate, rate);

    int r4 = *(int*)(self + 0xA38);
    *(float*)(self + 0xAF8) = lbl_8027CDBC;
    if (r4 != 0) {
        PlayAnyModeAnimationFrom__6CActorFi(self, r4);
        int val = *(int*)(self + 0xA38);
        *(int*)(self + 0xA38) = 0;
        *(int*)(self + 0xA3C) = val;
    }

    SetTwitchAnimTimer__13CPlayerObjectFv(self);

    *(int*)(self + 0xA40) = 0;
    *(float*)(self + 0xA44) = lbl_8027CDC0;
    ZeroPitchAndRoll__13CPlayerObjectFv(self);
}
}
