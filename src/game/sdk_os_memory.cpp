// Vexx (GJXP51) - Dolphin OS: memory protection
// Range: 0x80033298 - 0x80033578
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
#pragma auto_inline off

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
// 0x80033298: reset function
// Name from the official library, identified by use; not in the PS2 symbols.
int OnReset_80033298(int final) {
    if (final) {
        memoryInterface[8] = 0xFF;
        __OSMaskInterrupts(0xF0000000);
    }
    return 1;
}

// 0x800332D4: memory protection interrupt
// Name from the official library, identified by use; not in the PS2 symbols.
void MEMIntrruptHandler(s16, Context* context) {
    u32 address;
    u32 cause;
    cause = memoryInterface[15];
    address = ((u32)memoryInterface[18] & 0x3FF) << 16 | memoryInterface[17];
    memoryInterface[16] = 0;
    if (__OSErrorTable[15]) {
        __OSErrorTable[15](15, context, cause, address);
        return;
    }
    __OSUnhandledException(15, context, cause, address);
}

// This SDK file holds asm functions, after which CodeWarrior skips its peephole pass.
#pragma peephole off

// ASM EXCEPTION (docs/asm-exceptions.md): sets the BAT registers for 24 MB
// Name from the official library, identified by use; not in the PS2 symbols.
asm void Config24MB() {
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
// Name from the official library, identified by use; not in the PS2 symbols.
asm void Config48MB() {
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
// Name from the official library, identified by use; not in the PS2 symbols.
asm void RealMode(void (*)()) {
    nofralloc
    clrlwi r3, r3, 2
    mtsrr0 r3
    mfmsr r3
    rlwinm r3, r3, 0, 28, 25
    mtsrr1 r3
    rfi
}

static ResetFunction resetFunction = {OnReset_80033298, 127};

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

// Name from the official library, identified by use; not in the PS2 symbols.
void __OSInitMemoryProtection() {
    u32 size;
    int enabled;
    size = getSimulatedSize();
    enabled = OSDisableInterrupts();
    if (size <= 0x1800000)
        RealMode(Config24MB);
    else if (size <= 0x3000000)
        RealMode(Config48MB);
    memoryInterface[16] = 0;
    memoryInterface[8] = 0xFF;
    __OSMaskInterrupts(0xF0000000);
    __OSSetInterruptHandler(0, MEMIntrruptHandler);
    __OSSetInterruptHandler(1, MEMIntrruptHandler);
    __OSSetInterruptHandler(2, MEMIntrruptHandler);
    __OSSetInterruptHandler(3, MEMIntrruptHandler);
    __OSSetInterruptHandler(4, MEMIntrruptHandler);
    OSRegisterResetFunction(&resetFunction);
    if (getSimulatedSize() < getPhysicalSize() && getSimulatedSize() == 0x1800000)
        memoryInterface[20] = 2;
    __OSUnmaskInterrupts(0x08000000);
    OSRestoreInterrupts(enabled);
}
}
