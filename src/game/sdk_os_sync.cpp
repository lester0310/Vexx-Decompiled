// Vexx (GJXP51) - Dolphin OS: system call handler
// Range: 0x8003468C - 0x80034710
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
void SystemCallVector();
void lbl_800346A8();                    // end of the vector

// ASM EXCEPTION (docs/asm-exceptions.md): system call vector, waits until the caches are written
// Name from the official library, identified by use; not in the PS2 symbols.
asm void SystemCallVector() {
    nofralloc
    mfspr r9, HID0
    ori r10, r9, 0x8
    mtspr HID0, r10
    isync
    sync
    mtspr HID0, r9
    rfi
    entry lbl_800346A8
    nop
}

// 0x800346AC: installs the vector
// Name from the official library, identified by use; not in the PS2 symbols.
void __OSInitSystemCall() {
    void* destination = (void*)0x80000C00;
    memcpy(destination, (void*)SystemCallVector, (u32)lbl_800346A8 - (u32)SystemCallVector);
    DCFlushRangeNoSync(destination, 0x100);
    __sync();
    ICInvalidateRange(destination, 0x100);
}
}
