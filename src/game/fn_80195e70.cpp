extern "C" {
void InteractAdvance__13CPlayerObjectFR6CActorf(void* actor)
{
    char* p = static_cast<char*>(actor);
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
