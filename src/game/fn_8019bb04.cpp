// NONMATCHING: 184/188 instructions (+16 bytes)
// BLOCKER: frame-size
// NOTES: `fn_8019bb04` | 184/188 B, 23/47 | Stack-slot order differs: target puts `initialValue` at `r1+8` and both all

extern "C" {
extern const float lbl_8027D594;
extern const float lbl_8027D598;
extern char lbl_802B51C0;
extern char lbl_802B5510;

void __ct__6CActorFv_800BA1C4(void *object);
void fn_80252578(void *vector, unsigned int count, const void *value,
                 const void *allocator);
void fn_8023F044(void *safePointer, void *actor);
void fn_802525C0(void *vector, void *allocator);

void *fn_8019BB04(void *object, unsigned int count) {
    unsigned int initialValue;
    char allocatorStorage;
    char secondAllocatorStorage;

    __ct__6CActorFv_800BA1C4(object);
    *(void **)((char *)object + 0x260) = &lbl_802B5510;
    *(unsigned int *)((char *)object + 0x268) = 0;
    *(unsigned int *)((char *)object + 0x26C) = 0;
    *(unsigned int *)((char *)object + 0x270) = 0;
    initialValue = 0;
    fn_80252578((char *)object + 0x274, count, &initialValue,
                &allocatorStorage);

    *(void **)((char *)object + 0x260) = &lbl_802B51C0;
    *(float *)((char *)object + 0x288) = lbl_8027D594;
    *(float *)((char *)object + 0x28C) = lbl_8027D594;
    *(float *)((char *)object + 0x290) = lbl_8027D598;
    *(float *)((char *)object + 0x2A0) = lbl_8027D594;
    fn_8023F044((char *)object + 0x2A4, 0);
    fn_802525C0((char *)object + 0x2B0, &secondAllocatorStorage);
    *(unsigned int *)((char *)object + 0x2CC) = 0xFFFFFFFF;
    *(unsigned int *)((char *)object + 0x2D0) = 0xFFFFFFFF;
    return object;
}
}
