// Vexx (GJXP51) - Span Area 1: fn_801b0244
// Address: 0x801B0244 - 0x801B02D0 (size 0x8C)
// Symbol: HandleDeath__Q26Bosses6CMummyFv (HandleDeath__Q26Bosses6CMummyFv)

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

void HandleDeath__9CCreatureFv(void* self);
void SetActive__6CActorFi(void* self, int active);
void SetAlpha__6CActorFf(void* self, float value);

void HandleDeath__Q26Bosses6CMummyFv(void* self) {
    char* bytes = (char*)self;
    volatile const float* value = &lbl_802815E4;
    HandleDeath__9CCreatureFv(self);
    SetActive__6CActorFi(*(void**)(bytes + 0x588), 1);
    SetAlpha__6CActorFf(*(void**)(bytes + 0x588), *value);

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
