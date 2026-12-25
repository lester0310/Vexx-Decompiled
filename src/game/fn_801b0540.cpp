// Vexx (GJXP51)
extern "C" {
void AdvanceStunnedMode__Q26Bosses6CMummyFf(char* self) {
    if (*(unsigned char*)(self + 0x6c) != 0) {
        *(int*)(self + 0x58c) = 0;
        typedef void (*VFn)(void*, int);
        struct VTableEntry { short delta; short dummy; VFn fn; };
        char* vtable = *(char**)(self + 0x260);
        VTableEntry* entry = (VTableEntry*)(vtable + 0x260);
        entry->fn(self + entry->delta, 0x15);
    }
}
}
