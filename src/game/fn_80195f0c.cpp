extern "C" {
extern const float lbl_8027CDE4;

void AddPhysics__6CActorFv(void*);
void fn_801815D8(void*);

void fn_80195F0C(void* actor)
{
    char* p = static_cast<char*>(actor);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        AddPhysics__6CActorFv(actor);

    char* physics = *reinterpret_cast<char**>(p + 0x114);
    float zero = lbl_8027CDE4;
    *reinterpret_cast<float*>(physics + 0x20) = zero;
    *reinterpret_cast<float*>(physics + 0x24) = zero;
    *reinterpret_cast<float*>(physics + 0x1C) = zero;

    fn_801815D8(actor);
    *reinterpret_cast<unsigned int*>(p + 0x44) |= 0x01000000;
}
}
