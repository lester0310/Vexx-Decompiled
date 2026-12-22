// Vexx (GJXP51) - Dolphin runtime: program exit
// Range: 0x80035590 - 0x80035624
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

// Retail keeps the branches to the next instruction that the peephole pass removes:
// the original file held an asm function that the linker dropped.
#pragma peephole off

typedef void (*Destructor)();

extern "C" {
extern Destructor lbl_8028B1D8[];
void fn_8001A2A0();
void _Exit();

void fn_80035590() { _Exit(); }

void Exit(int) {
    for (int i = 0; lbl_8028B1D8[i]; i++)
        lbl_8028B1D8[i]();
    _Exit();
}

void _Exit() { fn_8001A2A0(); }
}
