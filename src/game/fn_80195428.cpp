extern "C" {
void fn_8016D960(void*);
void SetCarriedActorPositionRotation__13CPlayerObjectFv(void*);

void JumpCarryingActorAdvance__13CPlayerObjectFR6CActorf(void* actor)
{
    char* p = static_cast<char*>(actor);
    if (*reinterpret_cast<int*>(p + 0xD30) == 0)
    {
        *reinterpret_cast<unsigned int*>(p + 0x44) &= 0xFEFFFFFF;

        char* vtable = *reinterpret_cast<char**>(p + 0x260);
        short thisOffset = *reinterpret_cast<short*>(vtable + 0x260);
        typedef void (*Callback)(void*, int);
        Callback callback = *reinterpret_cast<Callback*>(vtable + 0x264);
        callback(p + thisOffset, 0x1E);
    }
    else
    {
        fn_8016D960(actor);
        SetCarriedActorPositionRotation__13CPlayerObjectFv(actor);
    }
}
}
