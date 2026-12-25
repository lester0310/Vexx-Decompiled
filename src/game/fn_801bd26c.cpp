// Vexx (GJXP51)
typedef void (*VFn)(void*);
struct VTableEntry {
    short delta;
    short dummy;
    VFn fn;
};

extern "C" {
void EnterInhibitPlayer__Q26Bosses15CBaseNormalYabuFR6CActor(void* self) {
    char* vtable = *(char**)((char*)self + 0x260);
    VTableEntry* entry = (VTableEntry*)(vtable + 0x700);
    entry->fn((char*)self + entry->delta);
}
}
