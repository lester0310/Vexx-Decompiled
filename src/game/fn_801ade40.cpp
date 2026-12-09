// Vexx (GJXP51) - fn_801ade40
// Address: 0x801ADE40 - 0x801ADEB0 (size 0x70)
// Symbol: fn_801ADE40
// NONMATCHING: 26/28 instructions (112/112 bytes)
// Levers that moved this from 19/28 to 26/28 (all plain C++98):
//  - lbl_8028116C declared mutable (`extern float`): its load then has a
//    memory dependence on the preceding stores, so it is scheduled after
//    them and the second constant reuses f0, as in retail.
//  - do { } while (0) scopes: their loop notes act as scheduling barriers in
//    sched1 and sched2. They pin the retail order of the first two `lis`
//    instructions, the vtable address and `li r0` (r11/r10/r9/r0 allocation
//    as in retail).
//  - `zero` local: keeps `li r0` at the inner barrier while the 0x2f4 store
//    stays after the second constant load.
//  - fn_802547A8 returns void*: no false r3 output dependence, so
//    `addi r4` is scheduled ahead of `addi r3`.
// RESIDUAL: sched2 issues `stw r9,0x260(r30)` one slot ahead of
// `stfs f0,0x2d0(r30)` (retail: stfs, addi r4, stw). A third barrier at the
// 0x2d0 store fixes that pair but delays `addi r4` behind the vtable store
// (also 26/28). Statement and type permutations and decomp-permuter runs
// did not find 28/28.

extern "C" {
extern char lbl_802B9FD0;
extern const float lbl_80281168;
extern float lbl_8028116C;
void* fn_80116A0C(void* self);
void* fn_802547A8(void* member, void* arg);
void fn_801ADEB0(void* self);

void* fn_801ADE40(char* self) {
    char alloc;
    fn_80116A0C(self);
    float v = lbl_80281168;
    float* pw = &lbl_8028116C;
    do {
        void* pv = &lbl_802B9FD0;
        do {
            int zero = 0;
            *(float*)(self + 0x2d0) = v;
            *(void**)(self + 0x260) = pv;
            *(float*)(self + 0x2d4) = *pw;
            *(int*)(self + 0x2f4) = zero;
            fn_802547A8(self + 0x2f8, &alloc);
            fn_801ADEB0(self);
        } while (0);
    } while (0);
    return self;
}
}
