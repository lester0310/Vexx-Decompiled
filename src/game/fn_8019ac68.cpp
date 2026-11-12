// NONMATCHING: 216/220 instructions (+16 bytes)
// BLOCKER: frame-size
// NOTES: fn_8019ac68 | BLOCKED | size 216/220 (one instruction short)

extern "C" {
extern const float lbl_8027D508;
extern const float lbl_8027D50C;
extern const float lbl_8027D510;
extern char lbl_802B5510;
extern char lbl_802B51C0;
extern char lbl_802B4EA0;

void __ct__6CActorFv_800BA1C4(void *object);
void fn_80252578(void *vector, unsigned int count, const void *value,
                 const void *allocator);
void fn_8023F044(void *safePointer, void *actor);
void fn_802525C0(void *vector, void *allocator);

void *fn_8019AC68(void *object) {
    unsigned int initialValue = 0;
    char allocatorStorage;
    char secondAllocatorStorage;

    __ct__6CActorFv_800BA1C4(object);
    *(void **)((char *)object + 0x260) = &lbl_802B5510;
    *(unsigned int *)((char *)object + 0x268) = 0;
    *(unsigned int *)((char *)object + 0x26C) = 0;
    *(unsigned int *)((char *)object + 0x270) = 0;
    fn_80252578((char *)object + 0x274, 0, &initialValue,
                &allocatorStorage);

    *(void **)((char *)object + 0x260) = &lbl_802B51C0;
    *(float *)((char *)object + 0x288) = lbl_8027D508;
    *(float *)((char *)object + 0x290) = lbl_8027D50C;
    *(float *)((char *)object + 0x28C) = lbl_8027D508;
    *(float *)((char *)object + 0x2A0) = lbl_8027D508;
    fn_8023F044((char *)object + 0x2A4, 0);
    fn_802525C0((char *)object + 0x2B0, &secondAllocatorStorage);
    *(unsigned int *)((char *)object + 0x2D0) = 0xFFFFFFFF;
    *(void **)((char *)object + 0x260) = &lbl_802B4EA0;
    *(float *)((char *)object + 0x2E8) = lbl_8027D510;
    *(float *)((char *)object + 0x2EC) = lbl_8027D508;
    *(unsigned int *)((char *)object + 0x2CC) = 0xFFFFFFFF;
    return object;
}
}
