// Vexx (GJXP51) - Span Area 1: fn_801957b8
// Address: 0x801957B8 - 0x80195830 (size 0x78)
// Symbol: fn_801957B8 (fn_801957B8)

extern "C" {
void Release__6CActorFv(void* actor);

void fn_801957B8(void* self) {
    if (*(unsigned char*)((char*)self + 0x6C) == 0) {
        return;
    }

    Release__6CActorFv(self);

    void* physics = *(void**)((char*)self + 0x144);
    int hasPhys = (physics != 0);
    if (hasPhys) {
        *(int*)((char*)physics + 0x24) = 0;
    }

    char* vtable = *(char**)((char*)self + 0x260);
    short offset = *(short*)(vtable + 0x260);
    typedef void (*Callback)(void*, int);
    Callback cb = *(Callback*)(vtable + 0x264);
    cb((char*)self + offset, 1);
}
}
