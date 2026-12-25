// Vexx (GJXP51) - Span Area 1: fn_801b5a78
// Address: 0x801B5A78 - 0x801B5AE4 (size 0x6C)
// Symbol: AdvanceSummonRockMode__Q26Bosses6CSumo2Ff (AdvanceSummonRockMode__Q26Bosses6CSumo2Ff)



extern "C" {
void AdvanceSummonRockMode__Q26Bosses6CSumo2Ff(void* actor)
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
        callback(p + thisOffset, 0x1C);
    }
}
}
