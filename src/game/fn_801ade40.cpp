// Vexx (GJXP51) - fn_801ade40
// Address: 0x801ADE40 - 0x801ADEB0 (size 0x70)
// Symbol: fn_801ADE40
// NONMATCHING: 19/28 instructions (112/112 bytes)
// BLOCKER: codegen/register allocation + scheduling.  Retail loads both
// constant addresses (`lis r11,0x80281168` / `lis r10,0x8028116C`) and the
// vtable address (`lis r9,0x802B9FD0`) before the first store, stores the
// first constant through f0, then reuses f0 for the second constant.
// With `vt` pinned to r9 this source reproduces the f0 reuse and the
// second `lis` early, but GCC still allocates 0x80281168 to r11 as well
// as 0x8028116C instead of giving the latter r10, and schedules
// `addi r3` last.  Empty asm barriers (`asm("")`) only perturbed the
// schedule (17-19/28), so none are used below.

extern "C" {
extern void* lbl_802B9FD0;
extern const float lbl_80281168;
extern const float lbl_8028116C;

void* fn_80116A0C(void* self);
void fn_802547A8(void* member, void* arg);
void fn_801ADEB0(void* self);

void* fn_801ADE40(char* self) {
    fn_80116A0C(self);
    void* vt = &lbl_802B9FD0;
    float f1 = lbl_80281168;
    *(float*)(self + 0x2d0) = f1;
    *(void**)(self + 0x260) = vt;
    char stack_dummy[8];
    *(int*)(self + 0x2f4) = 0;
    f1 = lbl_8028116C;
    *(float*)(self + 0x2d4) = f1;
    fn_802547A8(self + 0x2f8, stack_dummy);
    fn_801ADEB0(self);
    return self;
}
}
