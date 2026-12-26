// Vexx (GJXP51) - Blending
// Range: 0x8020860C - 0x80208A08.
#include "game/blend_backdrop_hud_types.hpp"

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
        fn_80255DF0(self->used, self->used + self->count, 0);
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

// 0x80208828: moves each component towards the target
void ConstantBlend__8BlendingFR7vector3RC7vector3ff(vector3* current, const vector3* target, float rate, float time) {
    current->x = StepTowards(current->x, target->x, rate * time);
    current->y = StepTowards(current->y, target->y, rate * time);
    current->z = StepTowards(current->z, target->z, rate * time);
}

// 0x802088D4: box around a transformed box
// Name INFERRED (not recovered): describes what the code does.
void TransformBox__FRC7matrix4R7vector3R7vector3(const matrix4& matrix, vector3& low, vector3& high) {
    vector3 oldLow, oldHigh;
    oldLow = low;
    oldHigh = high;
    low = matrix.GetTranslation();
    high = matrix.GetTranslation();
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            float a = matrix.m[j][i] * (&oldLow.x)[j];
            float b = matrix.m[j][i] * (&oldHigh.x)[j];
            if (a < b) {
                low[i] += a;
                high[i] += b;
            } else {
                low[i] += b;
                high[i] += a;
            }
        }
    }
}
}
