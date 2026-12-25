extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
extern const float lbl_8027CDF0;

void SetStepping__13CPlayerObjectFiff(void*, int, float, float);
void AddPhysics__6CActorFv(void*);

void WallSneakIdleSetup__13CPlayerObjectFR6CActor(void* actor)
{
    float angle = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(actor, 1, angle, angle);

    char* p = static_cast<char*>(actor);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        AddPhysics__6CActorFv(actor);

    char* physics = *reinterpret_cast<char**>(p + 0x114);
    float zero = lbl_8027CDF0;
    float* f = reinterpret_cast<float*>(physics + 0x1c);
    f[2] = zero;
    f[1] = zero;
    f[0] = zero;
}
}
