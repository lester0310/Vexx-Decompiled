// Vexx (GJXP51) - BlockPool: memory for a fixed number of objects of one size
// Range: 0x8020860C - 0x80208828 (5 functions). Owns .rodata 0x80289AF8-0x80289B40. INFERRED: the file name, from the class, which only this build has.
// INFERRED: the border to Blending.cpp. Between MemoryBucket.cpp and Backdrop.cpp retail has three copies of the strings of x_debug.hpp, so three
// source files. The code there has three unrelated parts (BlockPool, Blending, TransformBox), one for each copy. Nothing reads the strings.
#include "game/blend_backdrop_hud_types.hpp"

extern "C" {
// Strings of the inline functions in x_debug.hpp, not used in this build. Retail keeps one copy for each source file.
extern const char lbl_80289AF8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80289B24[] = "OS HALTED in DebugHalt()\n";
}

// 0x8020860C
// Name INFERRED (not recovered): describes what the code does.
BlockPool::BlockPool(int size, int count_) : blockSize(RoundUp(size, 4)), count(count_), blocks(0), used(0) { bytes = blockSize * count; }

extern "C" {
// 0x80208640: destructor
// Name INFERRED (not recovered): describes what the code does.
void __dt__9BlockPoolFv(BlockPool* self, int flags) {
    delete[] self->blocks;
    self->blocks = 0;
    delete[] self->used;
    self->used = 0;
    if (flags & 1)
        __builtin_delete(self);
}

// 0x802086A8
// Name INFERRED (not recovered): describes what the code does.
void* Allocate__9BlockPoolFv(BlockPool* self) { return Allocate__9BlockPoolFPCci(self, 0, 0); }

// 0x802086D0: gives a free block, or one from the heap when the pool is full
// Name INFERRED (not recovered): describes what the code does.
void* Allocate__9BlockPoolFPCci(BlockPool* self, const char* tag, int detail) {
    if (!self->blocks && self->count > 0) {
        self->blocks = new char[self->bytes];
        self->used = new char[self->count];
        fill_Pc_i___5x_stdFPcPcRCi(self->used, self->used + self->count, 0);
    }
    void* block = 0;
    if (self->blocks) {
        for (int i = 0; !block && i < self->count; ++i) {
            if (!self->used[i]) {
                self->used[i] = 1;
                block = self->blocks + i * self->blockSize;
            }
        }
    }
    if (!block)
        block = __nwa__FUiPCci(self->blockSize, tag, detail);
    return block;
}

// 0x802087C0: gives a block back
// Name INFERRED (not recovered): describes what the code does.
void Free__9BlockPoolFPv(BlockPool* self, char* block) {
    const char* end = self->blocks + self->bytes;
    if (block >= self->blocks && block < end)
        self->used[(block - self->blocks) / self->blockSize] = 0;
    else
        delete[] block;
}
}
