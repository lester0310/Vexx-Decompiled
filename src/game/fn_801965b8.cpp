extern "C" {
extern const float lbl_8027CDFC[10];
extern const float fPLAYER_MAX_STEP_HEIGHT;
extern void* _g_JinxedGame;

void AddPhysics__6CActorFv(void*);
void StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(void*, int);
void SetStepping__13CPlayerObjectFiff(void*, int, float, float);
void SetVexxPowerLevel__11CJinxedGameFi(void*, int);

void SmartBombSetup__13CPlayerObjectFR6CActor(void* actor)
{
    char* p = static_cast<char*>(actor);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        AddPhysics__6CActorFv(actor);

    char* physics = *reinterpret_cast<char**>(p + 0x114);
    float zero = lbl_8027CDFC[0];
    float* f = reinterpret_cast<float*>(physics + 0x1C);
    f[2] = zero;
    f[1] = zero;
    f[0] = zero;

    StartAttack__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackType(actor, 4);

    float angle = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(actor, 1, angle, angle);
    SetVexxPowerLevel__11CJinxedGameFi(_g_JinxedGame, 0);
}
}
