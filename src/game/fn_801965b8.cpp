extern "C" {
extern const float lbl_8027CDFC[10];
extern const float lbl_802A7A3C;
extern void* _g_JinxedGame;

void AddPhysics__6CActorFv(void*);
void fn_80197400(void*, int);
void fn_80196F8C(void*, int, float, float);
void fn_80156708(void*, int);

void fn_801965B8(void* actor)
{
    char* p = static_cast<char*>(actor);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        AddPhysics__6CActorFv(actor);

    char* physics = *reinterpret_cast<char**>(p + 0x114);
    float zero = lbl_8027CDFC[0];
    *reinterpret_cast<float*>(physics + 0x20) = zero;
    *reinterpret_cast<float*>(physics + 0x24) = zero;
    *reinterpret_cast<float*>(physics + 0x1C) = zero;

    fn_80197400(actor, 4);

    float angle = lbl_802A7A3C;
    fn_80196F8C(actor, 1, angle, angle);
    fn_80156708(_g_JinxedGame, 0);
}
}
