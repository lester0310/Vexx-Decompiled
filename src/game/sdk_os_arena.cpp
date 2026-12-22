// Vexx (GJXP51) - Dolphin OS arena bounds
// Range: 0x8003151C - 0x8003153C (32 bytes, 4 functions)
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.
extern "C" {
void* lbl_80320508;                     // arena high address
void* lbl_8031FF88 = (void*)-1;         // arena low address

// 0x8003151C
void* fn_8003151C() { return lbl_80320508; }
// 0x80031524
void* fn_80031524() { return lbl_8031FF88; }
// 0x8003152C
void fn_8003152C(void* address) { lbl_80320508 = address; }
// 0x80031534
void fn_80031534(void* address) { lbl_8031FF88 = address; }
}
