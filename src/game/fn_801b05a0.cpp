// Vexx (GJXP51) - Span Area 1: fn_801b05a0
// Address: 0x801B05A0 - 0x801B0678 (size 0xD8)
// Symbol: AdvanceUnrollMode__Q26Bosses6CMummyFf (AdvanceUnrollMode__Q26Bosses6CMummyFf)

struct vector3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_802815F8;
extern const float lbl_802815FC;
extern const float lbl_80281600;

void SetActive__6CActorFi(void*, int);
void SetPosition__6CActorFRC7vector3(void*, const void*);
float Alpha__6CActorCFv(void*);

struct VtableEntry {
    short delta;
    short pad;
    void (*fn)(void*, int);
};

void AdvanceUnrollMode__Q26Bosses6CMummyFf(char* self) {
    const float* threshold = &lbl_802815F8;

    char* vtable = *(char**)(*(char**)(self + 0x588) + 0x260);
    VtableEntry* entry = (VtableEntry*)(vtable + 0x260);
    entry->fn(*(char**)(self + 0x588) + entry->delta, 0);

    if (Alpha__6CActorCFv(*(void**)(self + 0x588)) < *threshold) {
        SetActive__6CActorFi(*(void**)(self + 0x588), 0);
        char* act1416 = *(char**)(self + 0x588);
        *(float*)(act1416 + 0x590) = lbl_802815FC;
        *(float*)(*(char**)(self + 0x588) + 0x594) = lbl_80281600;
    } else {
        SetPosition__6CActorFRC7vector3(*(void**)(self + 0x588), self + 0x48);
    }

    if (*(unsigned char*)(self + 0x6c) != 0) {
        int arg = 12;
        if (*(int*)(*(char**)(self + 0x588) + 0x59c) != 0) {
            arg = 13;
        }
        char* vtbl2 = *(char**)(self + 0x260);
        VtableEntry* entry2 = (VtableEntry*)(vtbl2 + 0x260);
        entry2->fn(self + entry2->delta, arg);
    }
}
}
