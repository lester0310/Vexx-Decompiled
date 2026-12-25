// MATCHING: 46/46 instructions (184 B). Two levers were needed:
// 1. The ladder ends with a shared `return 1` block. Writing the last
//    threshold test as a plain `return` made the compiler duplicate the
//    `li r3,1` and if-convert the final compare. Routing both the first test
//    and the final fallthrough to one `ret1` label keeps a single block at
//    the end, so the final test compiles to `fcmpu; ble ret1; li r3,36; b`.
// 2. The `== 2` gate must wrap the final test. When written as an early
//    `return 5`, the compiler inlines the return-5 block and inverts the
//    branch. Nesting the final test inside `if (state == 2)` leaves `return 5`
//    as a separate block, reproducing retail's `bne` to the return-5 block.
// -mps-float reserves the extra 8 bytes of retail stack frame (32 vs 24) for
// the paired-single half of the saved FPR.

extern "C" {
float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(void* self);
float CurrentRateOfDeceleration__13CPlayerObjectCFv(void* self);

int DetermineCurrentWalkMode__13CPlayerObjectCFv(void* self) {

    float value = CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(self) * CurrentRateOfDeceleration__13CPlayerObjectCFv(self);
    if (value < *(float*)((char*)self + 0x290))
        goto ret1;
    if (value < *(float*)((char*)self + 0x294))
        return 2;
    if (value < *(float*)((char*)self + 0x298))
        return 3;
    if (value < *(float*)((char*)self + 0x29C))
        return 4;
    if (*(int*)((char*)self + 0x8AC) == 2) {
        if (value > *(float*)((char*)self + 0x2A0))
            return 36;
        goto ret1;
    }
    return 5;
ret1:
    return 1;
}
}
