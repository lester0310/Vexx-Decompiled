// Vexx (GJXP51) - Dolphin SDK: processor registers
// Range: 0x8001A260 - 0x8001A30C
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
// The register accessors (mfmsr, mtspr, sync, mtfsb1) are assembly in retail and are not written.

typedef unsigned long u32;

extern "C" {
u32 fn_8001A270();       // reads HID0
void fn_8001A278(u32);   // writes HID0

// 0x8001A2D8: turn speculative fetching off
void fn_8001A2D8() { fn_8001A278(fn_8001A270() | 0x200); }

// 0x8001A308
void fn_8001A308() {}
}
