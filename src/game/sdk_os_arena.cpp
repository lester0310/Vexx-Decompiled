// Vexx (GJXP51) - Dolphin OS arena bounds
// Range: 0x8003151C - 0x8003153C (32 bytes, 4 functions)
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
extern "C" {
void* lbl_80320508;                     // arena high address
void* lbl_8031FF88 = (void*)-1;         // arena low address

// 0x8003151C
// Name from the official library, identified by use; not in the PS2 symbols.
void* OSGetArenaHi() { return lbl_80320508; }
// 0x80031524
// Name from the official library, identified by use; not in the PS2 symbols.
void* OSGetArenaLo() { return lbl_8031FF88; }
// 0x8003152C
// Name from the official library, identified by use; not in the PS2 symbols.
void OSSetArenaHi(void* address) { lbl_80320508 = address; }
// 0x80031534
// Name from the official library, identified by use; not in the PS2 symbols.
void OSSetArenaLo(void* address) { lbl_8031FF88 = address; }
}
