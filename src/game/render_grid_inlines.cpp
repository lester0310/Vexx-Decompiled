// Vexx (GJXP51) - separate copies of inline functions that were first used by the render grids (render_grids.cpp)
// Range: 0x80244CB4 - 0x80244F84 (8 functions)

#include "game/shared_inlines.hpp"

extern "C" {
// 0x80244CB4 (156 bytes)
void __dt__Q25x_std70vector_P17CSquareRenderGrid_Q25x_std31allocator_P17CSquareRenderGrid__Fv(PointerVector* self, int flags) {
    self->destroy();
    if (flags & 1)
        __builtin_delete(self);
}
}

extern "C" {
// 0x80244D50 (292 bytes)
void reserve__Q25x_std70vector_P17CSquareRenderGrid_Q25x_std31allocator_P17CSquareRenderGrid__FUi(PointerVector* self, unsigned int count) { self->reserveItems(count); }
}

extern "C" {
// 0x80244E74 (16 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void* CellIndex__17CSquareRenderGridCFii(StrideIndex* self, char* base, int index) { return reinterpret_cast<void*>(index * self->stride + reinterpret_cast<unsigned int>(base)); }
}

extern "C" {
// 0x80244E84 (40 bytes)
PointerVector* __ct__Q25x_std70vector_P17CSquareRenderGrid_Q25x_std31allocator_P17CSquareRenderGrid__FRCQ25x_std31allocator_P17CSquareRenderGrid_(PointerVector* self) { return self->init(); }
}

extern "C" {
// 0x80244EAC (112 bytes)
void push_back__Q25x_std70vector_P17CSquareRenderGrid_Q25x_std31allocator_P17CSquareRenderGrid__FRCP17CSquareRenderGrid(PointerVector* self, void* const& value) {
    if (self->capacity <= self->last)
        reserve__Q25x_std70vector_P17CSquareRenderGrid_Q25x_std31allocator_P17CSquareRenderGrid__FUi(self, self->size() + 1);
    new (reinterpret_cast<x_std_PlacementNewDummy*>(self->last)) Pointer(value);
    ++self->last;
}
}

extern "C" {
// 0x80244F1C (16 bytes)
// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
void pop_back__Q25x_std48vector_P7CPortal_Q25x_std20allocator_P7CPortal__Fv(PointerVector* self) { self->popItem(); }
}

extern "C" {
// 0x80244F2C (48 bytes)
void erase__53CSimpleInlineFrontList_5CProp_20CPropRenderGridLinks_FRP5CPropP5CProp(LinkNode* self, LinkNode* arg) {
    LinkNode* next = arg->next;
    LinkNode* prev = arg->prev;
    if (arg == self->next)
        self->next = next;
    else
        prev->next = next;
    if (next)
        next->prev = prev;
}
}

extern "C" {
// 0x80244F5C (40 bytes)
void push_front__53CSimpleInlineFrontList_5CProp_20CPropRenderGridLinks_FRP5CPropP5CProp(LinkNode* self, LinkNode* arg) {
    if (self->next)
        self->next->prev = arg;
    arg->next = self->next;
    arg->prev = 0;
    self->next = arg;
}
}
