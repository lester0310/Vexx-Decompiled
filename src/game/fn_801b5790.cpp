// Vexx (GJXP51) - Span Area 1: fn_801b5790
// Address: 0x801B5790 - 0x801B5808 (size 0x78)
// Symbol: fn_801B5790 (fn_801B5790)

extern "C" {
void fn_801B5790(void* self, int mode) {
    switch (mode) {
    case 0:
    case 1:
    case 2: {
        char* vtable = *(char**)((char*)self + 0x260);
        short offset = *(short*)(vtable + 0x260);
        typedef void (*Callback)(void*, int);
        Callback cb = *(Callback*)(vtable + 0x264);
        cb((char*)self + offset, 0x1A);
        break;
    }
    case 3: {
        char* vtable = *(char**)((char*)self + 0x260);
        short offset = *(short*)(vtable + 0x260);
        typedef void (*Callback)(void*, int);
        Callback cb = *(Callback*)(vtable + 0x264);
        cb((char*)self + offset, 0x17);
        break;
    }
    }
}
}
