// Vexx (GJXP51)
extern "C" {
int EnterIdleOrNextBestMode__Q26Bosses5CSumoFv(char* self) {
    if (*(int*)(self + 0x624) == 0) {
        typedef int (*VFn)(void*, int);
        struct VTableEntry { short delta; short dummy; VFn fn; };
        char* vtable = *(char**)(self + 0x260);
        VTableEntry* entry = (VTableEntry*)(vtable + 0x260);
        return entry->fn(self + entry->delta, 1);
    }
    return 0;
}
}
