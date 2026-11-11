// Vexx (GJXP51) - Span Area 1: fn_801b5808
// Address: 0x801B5808 - 0x801B5884 (size 0x7C)
// Symbol: fn_801B5808 (fn_801B5808)

extern "C" {
int x_rand2__Fii(int, int);
const int* fn_80225DFC(const int*, const int*);

void fn_801B5808(void* self) {
    *(int*)((char*)self + 0x64C) = 0;
    int r = x_rand2__Fii(-1, 1) + 3;
    int one = 1;
    *(int*)((char*)self + 0x648) = *fn_80225DFC(&r, &one);

    char* vtable = *(char**)((char*)self + 0x260);
    short offset = *(short*)(vtable + 0x260);
    typedef void (*Callback)(void*, int);
    Callback cb = *(Callback*)(vtable + 0x264);
    cb((char*)self + offset, 0x1B);
}
}
