
extern "C" {
extern const float lbl_80282D08;

void AdvanceIdleMode__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraithFf(char* self) {
    if (!(*(float*)(self + 0x51c) > lbl_80282D08)) {
        typedef void (*VFn)(void*, int);
        struct VTableEntry { short delta; short dummy; VFn fn; };
        char* vtable = *(char**)(self + 0x260);
        VTableEntry* entry = (VTableEntry*)(vtable + 0x260);
        entry->fn(self + entry->delta, 4);
    }
}
}
