// Vexx (GJXP51) - Span Area 1: fn_801b4018
// Address: 0x801B4018 - 0x801B4090 (size 0x78)
// Symbol: fn_801B4018 (fn_801B4018)

extern "C" {
void fn_800C2D8C(void*, int);
void* __rf__17safe_ptrCFv(void*);
void fn_801D3550(void*, void*);

void fn_801B4018(void* self) {
    fn_800C2D8C(self, 0);

    if (*(int*)((char*)self + 0x518) != 0) {
        *(int*)((char*)self + 0x638) = 1;
        register void* dest asm("r30") = (char*)self + 0x558;
        void* sp_target = __rf__17safe_ptrCFv((char*)self + 0x580);
        fn_801D3550(dest, (char*)sp_target + 0x48);

        char* vtable = *(char**)((char*)self + 0x260);
        short offset = *(short*)(vtable + 0x260);
        typedef void (*Callback)(void*, int);
        Callback cb = *(Callback*)(vtable + 0x264);
        cb((char*)self + offset, 0xD);
    }
}
}
