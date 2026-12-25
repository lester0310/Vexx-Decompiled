// MATCHING: 53/53 instructions (212 B)
// Actor-derived constructor (sibling of fn_8019bb04 / fn_8019ac68).
// Lever: the two float constants are declared mutable (`extern float`), so
// their loads keep a memory dependence on the preceding vtable store and are
// scheduled after it, as in retail. The first constant is read once into a
// local and reused across both calls (kept in f31); both values are read
// before the vector stores so the second load is not held behind them.

extern "C" {
extern float lbl_8027D530;
extern float lbl_8027D534;
extern char lbl_802B4B80;
extern char lbl_802B51C0;
extern char __vt__13CStateMachine;

void __ct__6CActorFv_800BA1C4(void *object);
unsigned short __ct__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__FUiRCPQ213CStateMachine6CStateRCQ25x_std36allocator_PQ213CStateMachine6CState_(void *vector, unsigned int count, const void *value,
                 const void *allocator);
void *__ct__17safe_ptr_6CActor_FP6CActor(void *safePointer, void *actor);
void __ct__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction_(void *vector, void *allocator);

struct FrameStorage {
    unsigned int initialValue;
    char allocatorStorage;
    char secondAllocatorStorage;
    char pad[6];
};

void *fn_8019AF9C(void *object) {
    FrameStorage frame;
    __ct__6CActorFv_800BA1C4(object);
    *(void **)((char *)object + 0x260) = &__vt__13CStateMachine;
    *(unsigned int *)((char *)object + 0x268) = 0;
    *(unsigned int *)((char *)object + 0x26C) = 0;
    *(unsigned int *)((char *)object + 0x270) = 0;
    frame.initialValue = 0;
    __ct__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__FUiRCPQ213CStateMachine6CStateRCQ25x_std36allocator_PQ213CStateMachine6CState_((char *)object + 0x274, 0, &frame.initialValue, &frame.allocatorStorage);

    *(void **)((char *)object + 0x260) = &lbl_802B51C0;
    float v = lbl_8027D530;
    float w = lbl_8027D534;
    float *fvec = (float *)((char *)object + 0x288);
    fvec[0] = v;
    fvec[1] = v;
    fvec[2] = w;
    *(float *)((char *)object + 0x2A0) = v;
    __ct__17safe_ptr_6CActor_FP6CActor((char *)object + 0x2A4, 0);
    __ct__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction_((char *)object + 0x2B0, &frame.secondAllocatorStorage);
    *(unsigned int *)((char *)object + 0x2CC) = 0xFFFFFFFF;
    *(unsigned int *)((char *)object + 0x2D0) = 0xFFFFFFFF;
    *(void **)((char *)object + 0x260) = &lbl_802B4B80;
    *(float *)((char *)object + 0x2E8) = v;
    *(float *)((char *)object + 0x2EC) = v;
    return object;
}
}
