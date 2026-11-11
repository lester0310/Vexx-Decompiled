// Vexx (GJXP51) - Span Area 1: fn_801b0244
// Address: 0x801B0244 - 0x801B02D0 (size 0x8C)
// Symbol: fn_801B0244 (fn_801B0244)

typedef void (*VFn0)(void*);
typedef void (*VFnF)(void*, float);

struct VTableEntry0 {
    short delta;
    short dummy;
    VFn0 fn;
};

struct VTableEntryF {
    short delta;
    short dummy;
    VFnF fn;
};

extern "C" {
extern const float lbl_802815E4;

void fn_801C9A50(void* self);
void SetActive__6CActorFi(void* self, int active);
void fn_800D6AB4(void* self, float value);

void fn_801B0244(void* self) {
    char* bytes = (char*)self;
    volatile const float* value = &lbl_802815E4;
    fn_801C9A50(self);
    SetActive__6CActorFi(*(void**)(bytes + 0x588), 1);
    fn_800D6AB4(*(void**)(bytes + 0x588), *value);

    void* actor = *(void**)(bytes + 0x588);
    char* vtable = *(char**)((char*)actor + 0x260);
    VTableEntry0* entry = (VTableEntry0*)(vtable + 0x468);
    entry->fn((char*)actor + entry->delta);

    actor = *(void**)(bytes + 0x588);
    vtable = *(char**)((char*)actor + 0x260);
    VTableEntryF* entryF = (VTableEntryF*)(vtable + 0x3A8);
    entryF->fn((char*)actor + entryF->delta, *value);

    *(void**)(bytes + 0x588) = 0;
}
}
