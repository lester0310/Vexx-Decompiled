extern "C" {
void HardLandingAdvance__13CPlayerObjectFR6CActorf(void* actor)
{
    char* p = static_cast<char*>(actor);
    if (*reinterpret_cast<unsigned char*>(p + 0x6C) != 0)
    {
        int* physics = *reinterpret_cast<int**>(p + 0x144);
        int val = (physics != 0) ? *physics : 0;
        if (val == 0x70)
            *reinterpret_cast<unsigned int*>(p + 0xA38) = 0x71;

        char* vtable = *reinterpret_cast<char**>(p + 0x260);
        short thisOffset = *reinterpret_cast<short*>(vtable + 0x260);
        typedef void (*Callback)(void*, int);
        Callback callback = *reinterpret_cast<Callback*>(vtable + 0x264);
        callback(p + thisOffset, 1);
    }
}
}
