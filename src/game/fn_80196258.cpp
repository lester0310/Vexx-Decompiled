extern "C" {
extern const float lbl_802A7A3C;
extern const float lbl_8027CDEC;

void fn_80196F8C(void*, int, float, float);
void AddPhysics__6CActorFv(void*);

void fn_80196258(void* actor)
{
    float value = lbl_802A7A3C;
    fn_80196F8C(actor, 1, value, value);

    char* p = static_cast<char*>(actor);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        AddPhysics__6CActorFv(actor);

    char* physics = *reinterpret_cast<char**>(p + 0x114);
    float zero = lbl_8027CDEC;
    *reinterpret_cast<float*>(physics + 0x20) = zero;
    *reinterpret_cast<float*>(physics + 0x24) = zero;
    *reinterpret_cast<float*>(physics + 0x1C) = zero;
}
}
