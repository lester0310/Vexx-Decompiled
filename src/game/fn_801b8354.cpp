// Vexx (GJXP51) - Span Area 1: fn_801b8354
// Address: 0x801B8354 - 0x801B8430 (size 0xDC)
// Symbol: AdvanceReappearMode__Q26Bosses12CNormalYabu1Ff (AdvanceReappearMode__Q26Bosses12CNormalYabu1Ff)

extern "C" {
static inline void VCall260(char* p, int arg) {
    char* vt = *(char**)(p + 0x260);
    short off = *(short*)(vt + 0x260);
    void (*fn)(void*, int) = *(void (**)(void*, int))(vt + 0x264);
    fn(p + off, arg);
}

void AdvanceReappearMode__Q26Bosses12CNormalYabu1Ff(char* p) {
    if (*(unsigned char*)(p + 0x6C) == 0) return;
    unsigned char flag = *(unsigned char*)(p + 0x664);
    if (flag != 0) {
        VCall260(p, 1);
        return;
    }
    {
        char* vt = *(char**)(p + 0x260);
        short off = *(short*)(vt + 0x760);
        int (*fn)(void*) = *(int (**)(void*))(vt + 0x764);
        if (fn(p + off) == 0) {
            VCall260(p, 0x17);
            return;
        }
    }
    if (*(int*)(p + 0x608) == 0) {
        VCall260(p, 0x16);
        return;
    }
    if (*(int*)(p + 0x644) > 0) {
        VCall260(p, 0x1c);
        return;
    }
    *(int*)(p + 0x608) = 0;
    VCall260(p, 0x14);
}
}
