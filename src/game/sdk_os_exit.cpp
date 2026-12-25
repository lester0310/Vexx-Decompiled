// Vexx (GJXP51) - Dolphin runtime: program exit
// Range: 0x80035590 - 0x80035624
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

// Retail keeps the branches to the next instruction that the peephole pass removes:
// the original file held an asm function that the linker dropped.
#pragma peephole off

typedef void (*Destructor)();

extern "C" {
extern Destructor lbl_8028B1D8[];
void PPCHalt();
void _ExitProcess();

// Name from the official library, identified by use; not in the PS2 symbols.
void abort() { _ExitProcess(); }

// Name from the official library, identified by use; not in the PS2 symbols.
void exit(int) {
    for (int i = 0; lbl_8028B1D8[i]; i++)
        lbl_8028B1D8[i]();
    _ExitProcess();
}

// Name from the official library, identified by use; not in the PS2 symbols.
void _ExitProcess() { PPCHalt(); }
}
