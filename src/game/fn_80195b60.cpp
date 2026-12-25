extern "C" {
void AddPhysics__6CActorFv(void*);

void CancelJumpSetup__13CPlayerObjectFR6CActor(void* actor)
{
    char* p = static_cast<char*>(actor);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        AddPhysics__6CActorFv(actor);

    char* physics = *reinterpret_cast<char**>(p + 0x114);
    *reinterpret_cast<float*>(physics + 0x20) =
        *reinterpret_cast<float*>(p + 0x2C0);
    *reinterpret_cast<int*>(p + 0xA6C) = 1;
}
}
