extern "C" {
extern const float lbl_8027CD9C;

void AddPhysics__6CActorFv(void*);

void fn_801951D8(void* actor)
{
    char* p = static_cast<char*>(actor);
    if (*reinterpret_cast<void**>(p + 0x114) == 0)
        AddPhysics__6CActorFv(actor);

    char* physics = *reinterpret_cast<char**>(p + 0x114);
    float zero = lbl_8027CD9C;
    *reinterpret_cast<float*>(physics + 0x20) = zero;
    *reinterpret_cast<float*>(physics + 0x24) = zero;
    *reinterpret_cast<float*>(physics + 0x1C) = zero;

    if (*reinterpret_cast<int*>(p + 0xA34) != 0)
    {
        char* vtable = *reinterpret_cast<char**>(p + 0x260);
        short thisOffset = *reinterpret_cast<short*>(vtable + 0x260);
        typedef void (*Callback)(void*, int);
        Callback callback = *reinterpret_cast<Callback*>(vtable + 0x264);
        callback(p + thisOffset, 1);
    }
}
}
