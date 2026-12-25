// Vexx (GJXP51) - Span Area 1: fn_801bd184
// Address: 0x801BD184 - 0x801BD210 (size 0x8C)
// Symbol: AdvanceIdleMode__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFf (AdvanceIdleMode__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFf)

typedef void (*VFnI)(void*, int);

struct VTableEntryI {
    short delta;
    short dummy;
    VFnI fn;
};

extern "C" {
extern const float lbl_80282D24;

void AdvanceIdleMode__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFf(void* self) {
    char* bytes = (char*)self;
    void* physics = *(void**)(bytes + 0x144);
    int state = physics != 0 ? *(int*)((char*)physics + 4) : 0;

    if (state == 5) {
        char* vtable = *(char**)(bytes + 0x260);
        VTableEntryI* entry = (VTableEntryI*)(vtable + 0x260);
        entry->fn((char*)self + entry->delta, 2);
    } else if (!(*(float*)(bytes + 0x51C) > lbl_80282D24)) {
        char* vtable = *(char**)(bytes + 0x260);
        VTableEntryI* entry = (VTableEntryI*)(vtable + 0x260);
        entry->fn((char*)self + entry->delta, 4);
    }
}
}
