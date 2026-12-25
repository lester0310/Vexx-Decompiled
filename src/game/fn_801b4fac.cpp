// Vexx (GJXP51) - Span Area 1: fn_801b4fac
// Address: 0x801B4FAC - 0x801B501C (size 0x70)
// Symbol: AdvanceTossMode__Q26Bosses6CSumo1Ff (AdvanceTossMode__Q26Bosses6CSumo1Ff)

extern "C" {
void AdvanceTossMode__Q26Bosses6CSumo1Ff(void* self) {
    if (*(unsigned char*)((char*)self + 0x6C) == 0) {
        return;
    }

    void* physics = *(void**)((char*)self + 0x144);
    *(int*)((char*)self + 0x634) = 1;
    int hasPhys = (physics != 0);
    if (hasPhys) {
        *(int*)((char*)physics + 0x24) = 0;
    }

    char* vtable = *(char**)((char*)self + 0x260);
    short offset = *(short*)(vtable + 0x260);
    typedef void (*Callback)(void*, int);
    Callback cb = *(Callback*)(vtable + 0x264);
    cb((char*)self + offset, 0xD);
}
}
