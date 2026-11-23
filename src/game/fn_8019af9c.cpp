
extern "C" {
extern const float lbl_8027D530;
extern const float lbl_8027D534;
extern char lbl_802B4B80;
extern char lbl_802B51C0;
extern char lbl_802B5510;

void __ct__6CActorFv_800BA1C4(void *object);
unsigned short fn_80252578(void *vector, unsigned int count, const void *value,
                 const void *allocator);
void *fn_8023F044(void *safePointer, void *actor);
void fn_802525C0(void *vector, void *allocator);

struct FrameStorage {
    unsigned int initialValue;
    char allocatorStorage;
    char secondAllocatorStorage;
    char pad[6];
};

void *fn_8019AF9C(void *object) {
    FrameStorage frame;
    __ct__6CActorFv_800BA1C4(object);
    char *vec = ((char *)object) + 0x274;
    unsigned int *pVal = &frame.initialValue;
    *(void **)((char *)object + 0x260) = &lbl_802B5510;
    *(unsigned int *)((char *)object + 0x268) = 0;
    *(unsigned int *)((char *)object + 0x26C) = 0;
    *(unsigned int *)((char *)object + 0x270) = 0;
    frame.initialValue = 0;
    fn_80252578(vec, 0, pVal, &frame.allocatorStorage);

    *(void **)((char *)object + 0x260) = &lbl_802B51C0;
    float *fvec = (float *)((char *)object + 0x288);
    fvec[1] = lbl_8027D530;
    fvec[0] = lbl_8027D530;
    fvec[2] = lbl_8027D534;
    *(float *)((char *)object + 0x2A0) = lbl_8027D530;
    fn_8023F044((char *)object + 0x2A4, 0);

    fn_802525C0((char *)object + 0x2B0, &frame.secondAllocatorStorage);

    *(unsigned int *)((char *)object + 0x2CC) = 0xFFFFFFFF;
    *(float *)((char *)object + 0x2E8) = lbl_8027D530;
    *(void **)((char *)object + 0x260) = &lbl_802B4B80;
    *(unsigned int *)((char *)object + 0x2D0) = 0xFFFFFFFF;
    *(float *)((char *)object + 0x2EC) = lbl_8027D530;
    return object;
}
}
