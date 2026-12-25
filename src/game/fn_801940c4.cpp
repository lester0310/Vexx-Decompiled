// Vexx (GJXP51) - Span Area 1: fn_801940c4
// Address: 0x801940C4 - 0x80194140 (size 0x7C)
// Symbol: FuryAttackSetup__13CPlayerObjectFR6CActor (FuryAttackSetup__13CPlayerObjectFR6CActor)

extern "C" {
extern float fPLAYER_MAX_STEP_HEIGHT;
extern const float lbl_8027CD28;

void StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(void* self, int a);
void SetStepping__13CPlayerObjectFiff(void* self, int a, float f1, float f2);
void PlayAnyModeAnimationFrom__6CActorFi(void* self, int a);

void FuryAttackSetup__13CPlayerObjectFR6CActor(char* self)
{
    StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(self, 1);
    float rate = fPLAYER_MAX_STEP_HEIGHT;
    float val = lbl_8027CD28;
    *(float*)(self + 0x59C) = val;
    SetStepping__13CPlayerObjectFiff(self, 1, rate, rate);
    *(int*)(self + 0x58C) = 1;
    *(int*)(self + 0x584) = 0;
    PlayAnyModeAnimationFrom__6CActorFi(self, 0xDD);
    float f384 = *(float*)(self + 0x384);
    *(int*)(self + 0x590) = 1;
    *(float*)(self + 0x588) = f384;
}
}
