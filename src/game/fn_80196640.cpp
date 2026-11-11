// Vexx (GJXP51)
extern "C" {
void fn_80196640(char* self) {
    if (*(unsigned char*)(self + 0x6c) != 0) {
        typedef void (*VFn)(void*, int);
        struct VTableEntry { short delta; short dummy; VFn fn; };
        char* vtable = *(char**)(self + 0x260);
        VTableEntry* entry = (VTableEntry*)(vtable + 0x260);
        entry->fn(self + entry->delta, 1);
    }
}
}
