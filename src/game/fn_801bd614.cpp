// Vexx (GJXP51)
typedef void (*VFn)(void*);
struct VTableEntry {
    short delta;
    short dummy;
    VFn fn;
};

extern "C" {
void EnterReappear__Q26Bosses15CBaseNormalYabuFR6CActor(void* self) {
    char* vtable = *(char**)((char*)self + 0x260);
    VTableEntry* entry = (VTableEntry*)(vtable + 0x6D0);
    entry->fn((char*)self + entry->delta);
}
}
