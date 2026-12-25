// Vexx (GJXP51)
typedef void (*VFn)(void*);
struct VTableEntry {
    short delta;
    short dummy;
    VFn fn;
};

extern "C" {
void AdvanceInhibitPlayer__Q26Bosses15CBaseNormalYabuFR6CActorf(void* self) {
    char* vtable = *(char**)((char*)self + 0x260);
    VTableEntry* entry = (VTableEntry*)(vtable + 0x708);
    entry->fn((char*)self + entry->delta);
}
}
