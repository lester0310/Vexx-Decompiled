// Vexx (GJXP51) - Dolphin SDK: memory hooks of the effects (AXFX)
// Range: 0x80150864 - 0x801508C0
// Built with CodeWarrior GC/1.2.5n. Written from the retail disassembly.

#include "game/platform_dolphin_sdk_types.hpp"

extern "C" {
extern int lbl_8031FF80;                // current heap
void* fn_80150864(u32 size);
void fn_8015088C(void* block);
void* (*lbl_803201B8)(u32 size) = fn_80150864; // allocate
void (*lbl_803201BC)(void*) = fn_8015088C;     // free

void* OSAllocFromHeap(int heap, u32 size);
void OSFreeToHeap(int heap, void* block);

// 0x80150864: default allocator
void* fn_80150864(u32 size) { return OSAllocFromHeap(lbl_8031FF80, size); }

// 0x8015088C: default free
void fn_8015088C(void* block) { OSFreeToHeap(lbl_8031FF80, block); }

// 0x801508B4: set the allocator
void fn_801508B4(void* (*allocate)(u32 size), void (*release)(void*)) {
    lbl_803201B8 = allocate;
    lbl_803201BC = release;
}
}
