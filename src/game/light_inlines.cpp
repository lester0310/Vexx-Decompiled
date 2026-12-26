// Vexx (GJXP51) - separate copies of inline functions that were first used by the light manager (light_manager.cpp)
// Range: 0x8024227C - 0x80242AA4 (12 functions)

#include "game/shared_inlines.hpp"

extern "C" {
// 0x8024227C (156 bytes)
void __dt__Q25x_std46vector_P6CLight_Q25x_std19allocator_P6CLight__Fv(PointerVector* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80242318 (156 bytes)
void __dt__Q25x_std32vector_b_Q25x_std12allocator_b__Fv(PointerVector* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

// 0x802423B4 (292 bytes)
template <> void x_std::vector<CLight*, x_std::allocator<CLight*> >::reserve(unsigned int count) { reserveItems(count); }

extern "C" {
// 0x802424D8 (840 bytes)
void insert__Q25x_std32vector_b_Q25x_std12allocator_b__FUiUiRCb(PointerVector* self, unsigned int index, unsigned int count, void* const& value) { self->insertItems(index, count, value); }
}

extern "C" {
// 0x80242820 (164 bytes)
void resize__Q25x_std32vector_i_Q25x_std12allocator_i__FUii(PointerVector* self, unsigned int count, void* value) {
    unsigned int length = self->size();
    if (count == 0)
        self->clearItems();
    else if (count > length)
        insert__Q25x_std32vector_b_Q25x_std12allocator_b__FUiUiRCb(self, length, count - length, value);
    else if (count < length)
        self->eraseItems(count, length - count);
}
}

extern "C" {
// 0x802428C4 (32 bytes)
// Name from the official library, identified by use; not in the PS2 symbols.
void fill_Pb_b___5x_stdFPbPbRCb(int* dst, int* end, const int* src) {
    while (dst != end) {
        *dst = *src;
        ++dst;
    }
}
}

extern "C" {
// 0x802428E4 (40 bytes)
PointerVector* __ct__Q25x_std46vector_P6CLight_Q25x_std19allocator_P6CLight__FRCQ25x_std19allocator_P6CLight_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x8024290C (40 bytes)
PointerVector* __ct__Q25x_std32vector_b_Q25x_std12allocator_b__FRCQ25x_std12allocator_b_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x80242934 (56 bytes)
void clear__Q25x_std32vector_f_Q25x_std12allocator_f__Fv(Vector4* self) { self->clearItems(); }
}

// 0x8024296C (52 bytes)
namespace x_std {
template <> CLight** find<CLight**, CLight*>(CLight** first, CLight** last, CLight* const& value) { return findItem(first, last, value); }
}

// 0x802429A0 (112 bytes)
template <> void x_std::vector<CLight*, x_std::allocator<CLight*> >::push_back(CLight* const& value) { pushItem(value); }

// 0x80242A10 (148 bytes)
template <> CLight** x_std::vector<CLight*, x_std::allocator<CLight*> >::erase(CLight** position) {
    eraseItems(static_cast<unsigned int>(position - first), 1);
    return position;
}
