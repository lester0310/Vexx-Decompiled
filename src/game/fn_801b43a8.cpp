// Vexx (GJXP51) - Span Area 1: fn_801b43a8
// Address: 0x801B43A8 - 0x801B4424 (size 0x7C)
// Symbol: AdvanceBellyBounceMode__Q26Bosses5CSumoFf (AdvanceBellyBounceMode__Q26Bosses5CSumoFf)

extern "C" {
void AdvanceBellyBounceMode__Q26Bosses5CSumoFf(void* self) {
    if (*(unsigned char*)((char*)self + 0x6C) == 0) {
        return;
    }

    void* physics = *(void**)((char*)self + 0x144);
    int hasPhys = (physics != 0);
    if (hasPhys) {
        *(int*)((char*)physics + 0x24) = 0;
    }

    int event = 4;
    if (*(int*)((char*)self + 0x634) != 0) {
        event = 0xD;
    }

    char* vtable = *(char**)((char*)self + 0x260);
    short offset = *(short*)(vtable + 0x260);
    typedef void (*Callback)(void*, int);
    Callback cb = *(Callback*)(vtable + 0x264);
    cb((char*)self + offset, event);
}
}
