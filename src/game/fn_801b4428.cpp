// Vexx (GJXP51)
extern "C" {
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void*, int);

void EnterKnockout3Mode__Q26Bosses5CSumoFv(char* self) {
    typedef void (*VFn)(void*);
    struct VTableEntry { short delta; short dummy; VFn fn; };
    char* vtable = *(char**)(self + 0x260);
    VTableEntry* entry = (VTableEntry*)(vtable + 0x6b8);
    entry->fn(self + entry->delta);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 0x80000);
}
}
