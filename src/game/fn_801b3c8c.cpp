// Vexx (GJXP51) - Span Area 1: fn_801b3c8c
// Address: 0x801B3C8C - 0x801B3CF8 (size 0x6C)
// Symbol: AdvancePreAttackMode__Q26Bosses5CSumoFf (AdvancePreAttackMode__Q26Bosses5CSumoFf)



extern "C" {
void AdvancePreAttackMode__Q26Bosses5CSumoFf(void* actor)
{
    char* p = static_cast<char*>(actor);
    if (*reinterpret_cast<unsigned char*>(p + 0x6C) != 0)
    {
        char* physics = *reinterpret_cast<char**>(p + 0x144);
        bool hasPhysics = (physics != 0);
        if (hasPhysics)
            *reinterpret_cast<int*>(physics + 0x24) = 0;

        char* vtable = *reinterpret_cast<char**>(p + 0x260);
        short thisOffset = *reinterpret_cast<short*>(vtable + 0x260);
        typedef void (*Callback)(void*, int);
        Callback callback = *reinterpret_cast<Callback*>(vtable + 0x264);
        callback(p + thisOffset, 5);
    }
}
}
