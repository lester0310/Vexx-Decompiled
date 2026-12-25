// Vexx (GJXP51) - Span Area 1: fn_801b038c
// Address: 0x801B038C - 0x801B03F8 (size 0x6C)
// Symbol: AdvanceRecoverMode__Q26Bosses6CMummyFf (AdvanceRecoverMode__Q26Bosses6CMummyFf)



extern "C" {
void AdvanceRecoverMode__Q26Bosses6CMummyFf(void* actor)
{
    char* p = static_cast<char*>(actor);
    if (*reinterpret_cast<int*>(p + 0x518) != 0)
    {
        char* physics = *reinterpret_cast<char**>(p + 0x144);
        bool hasPhysics = (physics != 0);
        if (hasPhysics)
            *reinterpret_cast<int*>(physics + 0x24) = 0;

        char* vtable = *reinterpret_cast<char**>(p + 0x260);
        short thisOffset = *reinterpret_cast<short*>(vtable + 0x260);
        typedef void (*Callback)(void*, int);
        Callback callback = *reinterpret_cast<Callback*>(vtable + 0x264);
        callback(p + thisOffset, 0x15);
    }
}
}
