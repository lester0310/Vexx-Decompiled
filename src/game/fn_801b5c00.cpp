// Vexx (GJXP51) - Span Area 1: fn_801b5c00
// Address: 0x801B5C00 - 0x801B5C88 (size 0x88)
// Symbol: AdvanceThrowRockMode__Q26Bosses6CSumo2Ff (AdvanceThrowRockMode__Q26Bosses6CSumo2Ff)

extern "C" {
void AdvanceThrowRockMode__Q26Bosses6CSumo2Ff(void* self) {
    if (*(unsigned char*)((char*)self + 0x6C) == 0) {
        return;
    }

    void* physics = *(void**)((char*)self + 0x144);
    int hasPhys = (physics != 0);
    if (hasPhys) {
        *(int*)((char*)physics + 0x24) = 0;
    }

    int val = *(int*)((char*)self + 0x64C);
    int event = 4;
    int limit = *(int*)((char*)self + 0x648);
    if (val < limit) {
        event = 0x1B;
    }

    *(int*)((char*)self + 0x64C) = val + 1;

    char* vtable = *(char**)((char*)self + 0x260);
    short offset = *(short*)(vtable + 0x260);
    typedef void (*Callback)(void*, int);
    Callback cb = *(Callback*)(vtable + 0x264);
    cb((char*)self + offset, event);
}
}
