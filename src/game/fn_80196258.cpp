extern "C" {
extern const float fPLAYER_MAX_STEP_HEIGHT;
extern const float lbl_8027CDEC;

void SetStepping__13CPlayerObjectFiff(void*, int, float, float);
void AddPhysics__6CActorFv(void*);

void CinemaCrouchSetup__13CPlayerObjectFR6CActor(void* actor)
{
    float value = fPLAYER_MAX_STEP_HEIGHT;
    SetStepping__13CPlayerObjectFiff(actor, 1, value, value);

    char* p = static_cast<char*>(actor);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        AddPhysics__6CActorFv(actor);

    char* physics = *reinterpret_cast<char**>(p + 0x114);
    float zero = lbl_8027CDEC;
    float* f = reinterpret_cast<float*>(physics + 0x1c);
    f[2] = zero;
    f[1] = zero;
    f[0] = zero;
}
}
