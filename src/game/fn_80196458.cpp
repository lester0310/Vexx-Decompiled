extern "C" {
extern const float lbl_802A7A3C;
extern const float lbl_8027CDF4;

void fn_80196F8C(void*, int, float, float);
void AddPhysics__6CActorFv(void*);

void fn_80196458(void* actor)
{
    float angle = lbl_802A7A3C;
    fn_80196F8C(actor, 1, angle, angle);

    char* p = static_cast<char*>(actor);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        AddPhysics__6CActorFv(actor);

    char* physics = *reinterpret_cast<char**>(p + 0x114);
    float zero = lbl_8027CDF4;
    *reinterpret_cast<float*>(physics + 0x20) = zero;
    *reinterpret_cast<float*>(physics + 0x24) = zero;
    *reinterpret_cast<float*>(physics + 0x1C) = zero;
}
}
