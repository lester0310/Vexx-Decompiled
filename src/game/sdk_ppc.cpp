// Vexx (GJXP51) - Dolphin SDK: processor registers
// Range: 0x8001A260 - 0x8001A30C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

typedef unsigned long u32;

extern "C" {
// ASM EXCEPTION (docs/asm-exceptions.md): reads MSR
asm u32 fn_8001A260() {
    nofralloc
    mfmsr r3
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): writes MSR
asm void fn_8001A268(u32) {
    nofralloc
    mtmsr r3
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): reads HID0
asm u32 fn_8001A270() {
    nofralloc
    mfspr r3, HID0
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): writes HID0
asm void fn_8001A278(u32) {
    nofralloc
    mtspr HID0, r3
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): reads L2CR
asm u32 fn_8001A280() {
    nofralloc
    mfspr r3, L2CR
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): writes L2CR
asm void fn_8001A288(u32) {
    nofralloc
    mtspr L2CR, r3
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): writes the decrementer
asm void fn_8001A290(u32) {
    nofralloc
    mtdec r3
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): system call
asm void fn_8001A298() {
    nofralloc
    sc
    blr
}

// ASM EXCEPTION (docs/asm-exceptions.md): stops the program in an endless loop for the debugger
asm void fn_8001A2A0() {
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
asm u32 fn_8001A2C4() {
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
void fn_8001A2D8() { fn_8001A278(fn_8001A270() | 0x200); }

// ASM EXCEPTION (docs/asm-exceptions.md): sets the non-IEEE bit of FPSCR
asm void fn_8001A300() {
    nofralloc
    mtfsb1 29
    blr
}

// 0x8001A308
void fn_8001A308() {}
}
