// Vexx (GJXP51)
extern "C" {
void SSlideBellySplatAdvance__13CPlayerObjectFR6CActorf(char* self) {
    if (*(int*)(self + 0xa34) != 0) {
        typedef void (*VFn)(void*, int);
        struct VTableEntry { short delta; short dummy; VFn fn; };
        char* vtable = *(char**)(self + 0x260);
        VTableEntry* entry = (VTableEntry*)(vtable + 0x260);
        entry->fn(self + entry->delta, 0x57);
    }
}
}
