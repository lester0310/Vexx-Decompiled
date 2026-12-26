// Vexx (GJXP51) - fn_801ade40
// Address: 0x801ADE40 - 0x801ADEB0 (size 0x70)
// Symbol: __ct__23CMiniGameCameraBehaviorFPCcPCcPCc
// MATCHING: 28/28 instructions (112/112 bytes)
// Levers (all plain C++98):
//  - Vtable store through a struct field, 0x2d0 store as a plain scalar, and
//    lbl_8028116C read directly as a mutable scalar. GCC 2.95 assumes a
//    struct-field store through a varying address cannot alias a fixed-address
//    scalar, so only the 0x2d0 store feeds the lbl_8028116C load. That gives
//    the 0x2d0 store the longer critical path, and sched2 keeps retail's
//    `stfs 0x2d0; addi r4; stw 0x260` instead of breaking the tie on
//    dependence count (the vtable store has an extra call-clobber anti-dep).
//  - `pw` takes the address of lbl_8028116C early; CSE reuses its high part,
//    which keeps `lis r10` second, as in retail.
//  - do { } while (0) scopes: their loop notes act as scheduling barriers in
//    sched1 and sched2 and pin the retail order of the first instructions
//    and the r11/r10/r9/r0 allocation.
//  - __ct__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___FRCQ25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__ returns void*: no false r3 output dependence, so `addi r4`
//    is scheduled ahead of `addi r3`.

extern "C" {
extern char __vt__23CMiniGameCameraBehavior;
extern const float lbl_80281168;
extern float lbl_8028116C;
void* __ct__15CCameraBehaviorFPCcPCcPCc(void* self);
void* __ct__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___FRCQ25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__(void* member, void* arg);
void Initialize__23CMiniGameCameraBehaviorFv(void* self);

struct VtableSlot {
    char pad[0x260];
    void* vtable;
};

void* __ct__23CMiniGameCameraBehaviorFPCcPCcPCc(char* self) {
    char alloc;
    __ct__15CCameraBehaviorFPCcPCcPCc(self);
    float v = lbl_80281168;
    float* pw = &lbl_8028116C;
    do {
        void* pv = &__vt__23CMiniGameCameraBehavior;
        do {
            int zero = 0;
            *(float*)(self + 0x2d0) = v;
            ((VtableSlot*)self)->vtable = pv;
            *(float*)(self + 0x2d4) = lbl_8028116C;
            *(int*)(self + 0x2f4) = zero;
            __ct__Q25x_std192list_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__Q25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo___FRCQ25x_std93allocator_Q25x_std72pair_17safe_ptr_6CActor__Q223CMiniGameCameraBehavior17ActorToFollowInfo__(self + 0x2f8, &alloc);
            Initialize__23CMiniGameCameraBehaviorFv(self);
        } while (0);
    } while (0);
    (void)pw;
    return self;
}
}
