// Vexx (GJXP51) - Dolphin SDK: processor registers
// Range: 0x8001A260 - 0x8001A30C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

typedef unsigned long u32;

extern "C" {
// ASM EXCEPTION (docs/asm-exceptions.md): reads MSR
// Name from the official library, identified by use; not in the PS2 symbols.
asm u32 PPCMfmsr() {
    nofralloc
    mfmsr r3
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): writes MSR
// Name from the official library, identified by use; not in the PS2 symbols.
asm void PPCMtmsr(u32) {
    nofralloc
    mtmsr r3
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): reads HID0
// Name from the official library, identified by use; not in the PS2 symbols.
asm u32 PPCMfhid0() {
    nofralloc
    mfspr r3, HID0
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): writes HID0
// Name from the official library, identified by use; not in the PS2 symbols.
asm void PPCMthid0(u32) {
    nofralloc
    mtspr HID0, r3
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): reads L2CR
// Name from the official library, identified by use; not in the PS2 symbols.
asm u32 PPCMfl2cr() {
    nofralloc
    mfspr r3, L2CR
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): writes L2CR
// Name from the official library, identified by use; not in the PS2 symbols.
asm void PPCMtl2cr(u32) {
    nofralloc
    mtspr L2CR, r3
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): writes the decrementer
// Name from the official library, identified by use; not in the PS2 symbols.
asm void PPCMtdec(u32) {
    nofralloc
    mtdec r3
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): system call
// Name from the official library, identified by use; not in the PS2 symbols.
asm void PPCSync() {
    nofralloc
    sc
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): stops the program in an endless loop for the debugger
// Name from the official library, identified by use; not in the PS2 symbols.
asm void PPCHalt() {
    nofralloc
    sync
at_8001A2A4:
    nop
    li r3, 0x0
    nop
    b at_8001A2A4
}

// ASM EXCEPTION (docs/asm-exceptions.md): reads HID2
// Name from the official library, identified by use; not in the PS2 symbols.
asm u32 PPCMfhid2() {
    nofralloc
    mfspr r3, 920
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): writes HID2
asm void PPCMthid2(u32) {
    nofralloc
    mtspr 920, r3
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): reads WPAR
// Name from the official library, identified by use; not in the PS2 symbols.
asm u32 PPCMfwpar() {
    nofralloc
    sync
    mfspr r3, WPAR
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): writes WPAR
asm void PPCMtwpar(u32) {
    nofralloc
    mtspr WPAR, r3
    blr
}

// 0x8001A2D8: turn speculative fetching off
// Name from the official library, identified by use; not in the PS2 symbols.
void PPCDisableSpeculation() { PPCMthid0(PPCMfhid0() | 0x200); }

// ASM EXCEPTION (docs/asm-exceptions.md): sets the non-IEEE bit of FPSCR
// Name from the official library, identified by use; not in the PS2 symbols.
asm void PPCSetFpNonIEEEMode() {
    nofralloc
    mtfsb1 29
    blr
}

// 0x8001A308
// Name from the official library, identified by use; not in the PS2 symbols.
void __CARDDefaultApiCallback() {}
}
