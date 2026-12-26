// MATCHING: 47/47 instructions (188 B)
// Retail constructor for actor-derived class:
// 1. Single FrameStorage struct guarantees stack slot ordering (r1+8 for initialValue,
//    r1+12 for allocatorStorage, r1+13 for secondAllocatorStorage) and 32-byte frame size.
// 2. __ct__17safe_ptr_6CActor_FP6CActor declared returning void* (or scalar) breaks the false dataflow output dependence
//    on r3, scheduling `li r4, 0` before `addi r3, r30, 676` as in retail.

extern "C" {
extern const float lbl_8027D594;
extern const float lbl_8027D598;
extern char __vt__11CBaseVexxAI;
extern char __vt__13CStateMachine;

void __ct__6CActorFv_800BA1C4(void *object);
void __ct__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__FUiRCPQ213CStateMachine6CStateRCQ25x_std36allocator_PQ213CStateMachine6CState_(void *vector, unsigned int count, const void *value,
                 const void *allocator);
void *__ct__17safe_ptr_6CActor_FP6CActor(void *safePointer, void *actor);
void __ct__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction_(void *vector, void *allocator);

struct FrameStorage {
    unsigned int initialValue;
    char allocatorStorage;
    char secondAllocatorStorage;
};

void *__ct__11CBaseVexxAIFUi(void *object, unsigned int count) {
    FrameStorage frame;
    __ct__6CActorFv_800BA1C4(object);
    *(void **)((char *)object + 0x260) = &__vt__13CStateMachine;
    *(unsigned int *)((char *)object + 0x268) = 0;
    *(unsigned int *)((char *)object + 0x26C) = 0;
    *(unsigned int *)((char *)object + 0x270) = 0;
    frame.initialValue = 0;
    __ct__Q25x_std80vector_PQ213CStateMachine6CState_Q25x_std36allocator_PQ213CStateMachine6CState__FUiRCPQ213CStateMachine6CStateRCQ25x_std36allocator_PQ213CStateMachine6CState_((char *)object + 0x274, count, &frame.initialValue, &frame.allocatorStorage);

    *(void **)((char *)object + 0x260) = &__vt__11CBaseVexxAI;
    float *fvec = (float *)((char *)object + 0x288);
    fvec[0] = lbl_8027D594;
    fvec[1] = lbl_8027D594;
    fvec[2] = lbl_8027D598;
    *(float *)((char *)object + 0x2A0) = lbl_8027D594;
    __ct__17safe_ptr_6CActor_FP6CActor((char *)object + 0x2A4, 0);
    __ct__Q25x_std92vector_Q211CBaseVexxAI14AIPlayerAction_Q25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction__FRCQ25x_std42allocator_Q211CBaseVexxAI14AIPlayerAction_((char *)object + 0x2B0, &frame.secondAllocatorStorage);
    *(unsigned int *)((char *)object + 0x2CC) = 0xFFFFFFFF;
    *(unsigned int *)((char *)object + 0x2D0) = 0xFFFFFFFF;
    return object;
}
}
