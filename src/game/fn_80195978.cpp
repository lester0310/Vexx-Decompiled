extern "C" {
extern const float lbl_8027CDC4;
void IdleAdvance__13CPlayerObjectFR6CActorf(void*, float);

static inline bool IsStill(const char* p)
{
    float z = lbl_8027CDC4;
    return *(const float*)(p + 0x5A4) == z && *(const float*)(p + 0x5A8) == z;
}

void SoftLandingAdvance__13CPlayerObjectFR6CActorf(void* player, float arg)
{
    char stack_pad[5];
    (void)stack_pad;
    char* p = (char*)player;
    if (*(unsigned char*)(p + 0x6C) != 0 || !IsStill(p))
    {
        char* vtbl = *(char**)(p + 0x260);
        short delta = *(short*)(vtbl + 0x260);
        typedef void (*VFn)(void*, int);
        VFn fn = *(VFn*)(vtbl + 0x264);
        fn(p + delta, 1);
    }
    IdleAdvance__13CPlayerObjectFR6CActorf(p, arg);
}
}
