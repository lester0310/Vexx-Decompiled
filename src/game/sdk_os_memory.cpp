// Vexx (GJXP51) - Dolphin OS: memory protection
// Range: 0x80033298 - 0x80033578
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
// 0x80033298: reset function
int fn_80033298(int final) {
    if (final) {
        memoryInterface[8] = 0xFF;
        fn_80032DDC(0xF0000000);
    }
    return 1;
}

// 0x800332D4: memory protection interrupt
void fn_800332D4(s16, Context* context) {
    u32 address;
    u32 cause;
    cause = memoryInterface[15];
    address = ((u32)memoryInterface[18] & 0x3FF) << 16 | memoryInterface[17];
    memoryInterface[16] = 0;
    if (lbl_80302A10[15]) {
        lbl_80302A10[15](15, context, cause, address);
        return;
    }
    fn_800327BC(15, context, cause, address);
}

// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off

// ASM EXCEPTION (docs/asm-exceptions.md): sets the BAT registers for 24 MB
asm void fn_80033340() {
    nofralloc
    li r7, 0x0
    lis r4, 0x0
    addi r4, r4, 0x2
    lis r3, 0x8000
    addi r3, r3, 0x1ff
    lis r6, 0x100
    addi r6, r6, 0x2
    lis r5, 0x8100
    addi r5, r5, 0xff
    isync
    mtdbatu 0, r7
    mtdbatl 0, r4
    mtdbatu 0, r3
    isync
    mtibatu 0, r7
    mtibatl 0, r4
    mtibatu 0, r3
    isync
    mtdbatu 2, r7
    mtdbatl 2, r6
    mtdbatu 2, r5
    isync
    mtibatu 2, r7
    mtibatl 2, r6
    mtibatu 2, r5
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    mflr r3
    mtsrr0 r3
    rfi
}

// ASM EXCEPTION (docs/asm-exceptions.md): sets the BAT registers for 48 MB
asm void fn_800333C0() {
    nofralloc
    li r7, 0x0
    lis r4, 0x0
    addi r4, r4, 0x2
    lis r3, 0x8000
    addi r3, r3, 0x3ff
    lis r6, 0x200
    addi r6, r6, 0x2
    lis r5, 0x8200
    addi r5, r5, 0x1ff
    isync
    mtdbatu 0, r7
    mtdbatl 0, r4
    mtdbatu 0, r3
    isync
    mtibatu 0, r7
    mtibatl 0, r4
    mtibatu 0, r3
    isync
    mtdbatu 2, r7
    mtdbatl 2, r6
    mtdbatu 2, r5
    isync
    mtibatu 2, r7
    mtibatl 2, r6
    mtibatu 2, r5
    isync
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    mflr r3
    mtsrr0 r3
    rfi
}

// ASM EXCEPTION (docs/asm-exceptions.md): runs a function with address translation off
asm void fn_80033440(void (*)()) {
    nofralloc
    clrlwi r3, r3, 2
    mtsrr0 r3
    mfmsr r3
    rlwinm r3, r3, 0, 28, 25
    mtsrr1 r3
    rfi
}

extern ResetFunction lbl_802A3A28;

static inline void* physicalToCached(u32 address) { return (void*)(address + 0x80000000); }

// Memory size that the program may use, and the size that the console has
static inline u32 getSimulatedSize() {
    u32 size = *(u32*)physicalToCached(0xF0);
    return size;
}
static inline u32 getPhysicalSize() {
    u32 size = *(u32*)physicalToCached(0x28);
    return size;
}

void fn_80033458() {
    u32 size;
    int enabled;
    size = getSimulatedSize();
    enabled = fn_80032A14();
    if (size <= 0x1800000)
        fn_80033440(fn_80033340);
    else if (size <= 0x3000000)
        fn_80033440(fn_800333C0);
    memoryInterface[16] = 0;
    memoryInterface[8] = 0xFF;
    fn_80032DDC(0xF0000000);
    fn_80032A60(0, fn_800332D4);
    fn_80032A60(1, fn_800332D4);
    fn_80032A60(2, fn_800332D4);
    fn_80032A60(3, fn_800332D4);
    fn_80032A60(4, fn_800332D4);
    fn_80033578(&lbl_802A3A28);
    if (getSimulatedSize() < getPhysicalSize() && getSimulatedSize() == 0x1800000)
        memoryInterface[20] = 2;
    fn_80032E64(0x08000000);
    fn_80032A3C(enabled);
}
}
