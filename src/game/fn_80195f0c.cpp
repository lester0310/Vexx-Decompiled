extern "C" {
extern const float lbl_8027CDE4;

void AddPhysics__6CActorFv(void*);
void LoseCurrentPowerup__13CPlayerObjectFv(void*);

void GetPowerupSetup__13CPlayerObjectFR6CActor(void* actor)
{
    char* p = static_cast<char*>(actor);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        AddPhysics__6CActorFv(actor);

    char* physics = *reinterpret_cast<char**>(p + 0x114);
    float zero = lbl_8027CDE4;
    float* f = reinterpret_cast<float*>(physics + 0x1c);
    f[2] = zero;
    f[1] = zero;
    f[0] = zero;
    LoseCurrentPowerup__13CPlayerObjectFv(actor);
    *reinterpret_cast<unsigned int*>(p + 0x44) |= 0x01000000;
}
}
