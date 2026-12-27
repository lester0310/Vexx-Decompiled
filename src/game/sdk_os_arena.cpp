// Vexx (GJXP51) - Dolphin OS arena bounds
// Range: 0x8003151C - 0x8003153C (32 bytes, 4 functions)
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
extern "C" {
void* __OSArenaHi;                     // arena high address
void* __OSArenaLo = (void*)-1;         // arena low address

// 0x8003151C
// Name from the official library, identified by use; not in the PS2 symbols.
void* OSGetArenaHi() { return __OSArenaHi; }
// 0x80031524
// Name from the official library, identified by use; not in the PS2 symbols.
void* OSGetArenaLo() { return __OSArenaLo; }
// 0x8003152C
// Name from the official library, identified by use; not in the PS2 symbols.
void OSSetArenaHi(void* address) { __OSArenaHi = address; }
// 0x80031534
// Name from the official library, identified by use; not in the PS2 symbols.
void OSSetArenaLo(void* address) { __OSArenaLo = address; }
}

// INFERRED: nothing reads them; retail leaves room for them here
int lbl_80320510;
int lbl_80320514;
int lbl_80320518;
int lbl_8032051C;
