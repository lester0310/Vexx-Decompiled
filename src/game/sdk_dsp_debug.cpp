// Vexx (GJXP51) - Dolphin SDK: DSP debug output
// Range: 0x80020CF4 - 0x80020D44
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

extern "C" {
// 0x80020CF4: debug output, empty in the released library
// Name from the official library, identified by use; not in the PS2 symbols.
void __DSP_debug_printf(const char*, ...) {}
}
